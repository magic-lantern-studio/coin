/**************************************************************************\
 * Copyright (c) Kongsberg Oil & Gas Technologies AS
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *
 * Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the following disclaimer.
 *
 * Redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the distribution.
 *
 * Neither the name of the copyright holder nor the names of its
 * contributors may be used to endorse or promote products derived from
 * this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
\**************************************************************************/

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif // HAVE_CONFIG_H

#ifdef HAVE_X3D

#include "x3d/SoX3DVolumeShaderP.h"

#include <algorithm>
#include <cmath>

#include <Inventor/C/glue/gl.h>
#include <Inventor/SbColor4f.h>
#include <Inventor/SbDPMatrix.h>
#include <Inventor/SbImage.h>
#include <Inventor/SbPlane.h>
#include <Inventor/X3Dnodes/SoX3DComposableVolumeRenderStyleNode.h>
#include <Inventor/X3Dnodes/SoX3DPointLight.h>
#include <Inventor/X3Dnodes/SoX3DProjectionVolumeStyle.h>
#include <Inventor/X3Dnodes/SoX3DSpotLight.h>
#include <Inventor/X3Dnodes/SoX3DTextureProperties.h>
#include <Inventor/X3Dnodes/SoX3DTexture2DNode.h>
#include <Inventor/X3Dnodes/SoX3DTexture3DNode.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoClipPlaneElement.h>
#include <Inventor/elements/SoComplexityElement.h>
#include <Inventor/elements/SoGLCacheContextElement.h>
#include <Inventor/elements/SoGLLazyElement.h>
#include <Inventor/elements/SoGLShaderProgramElement.h>
#include <Inventor/elements/SoLightElement.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoProjectionMatrixElement.h>
#include <Inventor/elements/SoViewingMatrixElement.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/nodes/SoLight.h>
#include <Inventor/system/gl.h>

#include "glue/glp.h"
#include "shaders/SoGLShaderProgram.h"

namespace {

const char * const vertexsource = R"glsl(#version 120
varying vec3 position;
varying vec4 projected;
void main()
{
  position = gl_Vertex.xyz;
  projected = gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
}
)glsl";

const char * const startsource = R"glsl(#version 120
varying vec3 position;
varying vec4 projected;
uniform vec3 dimensions;
uniform float stepsize;
uniform vec4 viewerposition;
uniform mat4 unproject;

struct Voxel {
  vec3 t;
  vec3 position;
  vec3 viewer;
  vec4 data;
  vec3 normal;
  float slope;
};

vec3 unit(vec3 v)
{
  float size = length(v);
  return size > 1e-6 ? v / size : vec3(0.0);
}

float average(vec4 color) { return (color.r + color.g + color.b) / 3.0; }
)glsl";

const char * const lightsource = R"glsl(
uniform int numlights;
uniform float radius[8];

// The direction to a light in the coordinate system of the viewer, and in w how much of
// its light is there.
vec4 toLight(int i, vec3 p)
{
  vec4 position = gl_LightSource[i].position;
  if (position.w == 0.0) return vec4(normalize(position.xyz), 1.0);
  vec3 direction = position.xyz / position.w - p;
  float distance = length(direction);
  direction /= max(distance, 1e-20);
  if (radius[i] >= 0.0 && distance > radius[i]) return vec4(direction, 0.0);
  float amount = 1.0 / max(gl_LightSource[i].constantAttenuation + (gl_LightSource[i].linearAttenuation +
                                                                    gl_LightSource[i].quadraticAttenuation * distance) * distance, 1.0);
  if (gl_LightSource[i].spotCosCutoff > -1.0) {
    float angle = dot(-direction, normalize(gl_LightSource[i].spotDirection));
    amount *= angle < gl_LightSource[i].spotCosCutoff ? 0.0 : pow(max(angle, 1e-10), gl_LightSource[i].spotExponent);
  }
  return vec4(direction, amount);
}

vec3 eyePosition(vec3 p) { return (gl_ModelViewMatrix * vec4(p, 1.0)).xyz; }
vec3 eyeNormal(vec3 n) { return n == vec3(0.0) ? n : normalize(gl_NormalMatrix * n); }

// How much of the light comes through the volume.
float unshadowed(vec3 p, vec3 light)
{
  vec3 direction = normalize((gl_ModelViewMatrixInverse * vec4(light, 0.0)).xyz);
  vec3 inverse = 1.0 / (direction + vec3(equal(direction, vec3(0.0))) * 1e-20);
  vec3 ends = max((dimensions * 0.5 - p) * inverse, (-dimensions * 0.5 - p) * inverse);
  float start = stepsize * 2.0, end = min(ends.x, min(ends.y, ends.z));
  if (end <= start) return 1.0;
  float distance = max(stepsize, (end - start) / 48.0), amount = 1.0;
  for (int i = 0; i < 48; i++) {
    float t = start + (float(i) + 0.5) * distance;
    if (t > end || amount < 0.02) break;
    amount *= pow(max(1.0 - opacity(p + direction * t), 0.0), distance / stepsize);
  }
  return amount;
}
)glsl";

const int MAXLIGHTS = 8;
const int MAXPLANES = 8;
const int MAXSTEPS = 4096;

} // namespace

SoX3DVolumeShader::SoX3DVolumeShader(const SbVec3f & size)
  : dimensions(size), numsurfaces(-1), current(0), depth(0), numnames(0), lights(FALSE), all(FALSE)
{
}

void
SoX3DVolumeShader::set(const std::string & name, const int width, const float * values, const size_t num)
{
  Uniform uniform;
  uniform.name = name;
  uniform.width = width;
  uniform.values.assign(values, values + num * std::max(width, 1));
  this->uniforms.push_back(uniform);
}

void
SoX3DVolumeShader::setWhole(const std::string & name, const int value)
{
  const float number = float(value);
  this->set(name, 0, &number);
}

std::string
SoX3DVolumeShader::addNumber(const float value)
{
  const std::string name = this->getName("number");
  this->globals += "uniform float " + name + ";\n";
  this->set(name, 1, &value);
  return name;
}

std::string
SoX3DVolumeShader::addColor(const SbColor4f & color)
{
  const std::string name = this->getName("color");
  this->globals += "uniform vec4 " + name + ";\n";
  this->set(name, 4, color.getValue());
  return name;
}

std::string
SoX3DVolumeShader::addColors(const std::vector<SbColor4f> & colors)
{
  const std::string name = this->getName("colors");
  this->globals += "uniform vec4 " + name + "[" + std::to_string(colors.size()) + "];\n";
  this->set(name, 4, colors[0].getValue(), colors.size());
  return name;
}

std::string
SoX3DVolumeShader::addTexture(SoNode * node, int & numcomponents, std::string & size, const SbBool nearest)
{
  const SbImage * image = SoX3DVolumeTextures::getImage(node);
  if (!image) return std::string();
  SbVec3s dimensions;
  (void) image->getValue(dimensions, numcomponents);
  const SbBool is3d = SoX3DVolumeTextures::is3D(node);

  // The filter is the only property which is used.
  SbBool filter = nearest;
  const SoNode * properties = is3d ? static_cast<SoX3DTexture3DNode *>(node)->textureProperties.getValue() :
    static_cast<SoX3DTexture2DNode *>(node)->textureProperties.getValue();
  if (properties && properties->isOfType(SoX3DTextureProperties::getClassTypeId())) {
    const SbString & name = static_cast<const SoX3DTextureProperties *>(properties)->magnificationFilter.getValue();
    if (name == "NEAREST_PIXEL") filter = TRUE;
  }
  size_t index = 0;
  while (index < this->textures.size() && (this->textures[index].node != node || this->textures[index].nearest != filter)) index++;
  const std::string number = std::to_string(index);
  if (index == this->textures.size()) {
    const Texture texture = { "texture" + number, node, filter };
    this->textures.push_back(texture);
    this->globals += std::string("uniform ") + (is3d ? "sampler3D " : "sampler2D ") + texture.name + ";\nuniform vec3 size" + number + ";\n";
    const float numbers[] = { float(dimensions[0]), float(dimensions[1]), float(SbMax(dimensions[2], short(1))) };
    this->set("size" + number, 3, numbers);
  }
  size = "size" + number;
  return this->textures[index].name;
}

int
SoX3DVolumeShader::makeVolume(SoNode * voxels)
{
  if (!SoX3DVolumeTextures::is3D(voxels)) return -1;
  Volume volume;
  std::string size;
  volume.sampler = this->addTexture(voxels, volume.numcomponents, size);
  if (volume.sampler.empty()) return -1;
  int ignored;
  (void) SoX3DVolumeTextures::getImage(voxels)->getValue(volume.size, ignored);
  volume.gradient = FALSE;
  this->volumes.push_back(volume);
  return int(this->volumes.size()) - 1;
}

SbBool
SoX3DVolumeShader::setVoxels(SoNode * voxels)
{
  return this->makeVolume(voxels) >= 0;
}

std::string
SoX3DVolumeShader::getNormal(SoNode * surfacenormals)
{
  int num;
  std::string size;
  if (SoX3DVolumeTextures::is3D(surfacenormals)) {
    const SbImage * image = SoX3DVolumeTextures::getImage(surfacenormals);
    SbVec3s dimensions;
    // What has less than three components can not have normals.
    if (image && image->getValue(dimensions, num) && num >= 3) {
      return "unit(texture3D(" + this->addTexture(surfacenormals, num, size) + ", v.t).rgb * 2.0 - 1.0)";
    }
  }
  this->needGradient();
  return "v.normal";
}

// Returns the name of a function for the style. It is empty if the style changes nothing.
std::string
SoX3DVolumeShader::makeFunction(SoNode * node)
{
  if (!node || !node->isOfType(SoX3DComposableVolumeRenderStyleNode::getClassTypeId())) return std::string();
  const SoX3DVolumeRenderStyleNode * style = static_cast<SoX3DVolumeRenderStyleNode *>(node);
  if (!style->enabled.getValue() || this->depth >= 16) return std::string();

  std::string previous;
  previous.swap(this->code);
  this->depth++;
  style->addShaderCode(*this);
  this->depth--;
  previous.swap(this->code); // has that of this style now
  const std::string name = this->getName("style");
  this->functions += "\nvec4 " + name + "(vec4 c, Voxel v)\n{\n" + previous + "  return c;\n}\n";
  return name;
}

void
SoX3DVolumeShader::addStyle(SoNode * style)
{
  const std::string name = this->makeFunction(style);
  if (!name.empty()) this->add("  c = " + name + "(c, v);\n");
}

std::string
SoX3DVolumeShader::addVolume(SoNode * voxels, SoNode * node)
{
  const int index = this->makeVolume(voxels);
  if (index < 0) return std::string();
  const SbBool disabled = node && node->isOfType(SoX3DVolumeRenderStyleNode::getClassTypeId()) &&
    !static_cast<SoX3DVolumeRenderStyleNode *>(node)->enabled.getValue();
  if (disabled) return std::string();

  const int previous = this->current;
  this->current = index;
  const std::string style = this->makeFunction(node);
  this->current = previous;
  const std::string number = std::to_string(index), name = this->getName("other");
  this->functions += "\nvec4 " + name + "(Voxel v)\n{\n  v = load" + number + "(v);\n  vec4 c = first" + number + "(v);\n" +
    (style.empty() ? std::string() : "  c = " + style + "(c, v);\n") + "  return c;\n}\n";
  return name;
}

std::string
SoX3DVolumeShader::getStyle(SoNode * node)
{
  if (node && node->isOfType(SoX3DVolumeRenderStyleNode::getClassTypeId()) &&
      !static_cast<SoX3DVolumeRenderStyleNode *>(node)->enabled.getValue()) return "return vec4(0.0);";
  if (node && node->isOfType(SoX3DProjectionVolumeStyle::getClassTypeId()) && this->numsurfaces < 0) return this->getProjection(node);
  const std::string name = this->makeFunction(node);
  return name.empty() ? "return first0(v);" : "return " + name + "(first0(v), v);";
}

// These need all of a ray, so they are drawn behind what the other styles draw.
std::string
SoX3DVolumeShader::getProjection(SoNode * node)
{
  const SoX3DProjectionVolumeStyle * style = static_cast<SoX3DProjectionVolumeStyle *>(node);
  this->needAll();
  const std::string name = this->getName("projection"), found = name + "found", done = name + "done";
  const std::string threshold = this->addNumber(style->intensityThreshold.getValue());
  this->globals += "vec2 " + name + " = vec2(0.0);\nfloat " + found + " = 0.0;\nbool " + done + " = false;\n";
  std::string body = "  vec2 value = vec2(average(v.data), v.data.a);\n";
  const SbString & type = style->type.getValue();
  if (type == "MIN") body += "  if (" + found + " == 0.0 || value.x < " + name + ".x) " + name + " = value;\n";
  else if (type == "AVERAGE") body += "  " + name + " += value;\n";
  else {
    body += "  if (" + done + ") return;\n  if (" + found + " == 0.0 || value.x > " + name + ".x) " + name + " = value;\n"
      "  else if (" + threshold + " > 0.0 && " + name + ".x > " + threshold + " && value.x < " + name + ".x) " + done + " = true;\n";
  }
  this->functions += "\nvoid add" + name + "(Voxel v)\n{\n" + body + "  " + found + " += 1.0;\n}\n";
  this->last += "  if (" + found + " > 0.0) {\n    vec2 value = " + name + (type == "AVERAGE" ? " / " + found : std::string()) + ";\n"
    "    result += (1.0 - result.a) * value.y * vec4(vec3(value.x), 1.0);\n  }\n";
  return "{ add" + name + "(v); return vec4(0.0); }";
}

void
SoX3DVolumeShader::setSurfaces(const std::vector<float> & values, const std::vector<int> & styles, const float tolerance, SoNode * gradients)
{
  this->numsurfaces = int(values.size());
  if (values.empty()) return;
  const std::string num = std::to_string(this->numsurfaces);
  this->globals += "uniform float surfaces[" + num + "];\nuniform float surfacestyles[" + num + "];\nuniform float tolerance;\n";
  this->set("surfaces", 1, &values[0], values.size());
  const std::vector<float> numbers(styles.begin(), styles.end());
  this->set("surfacestyles", 1, &numbers[0], numbers.size());
  this->set("tolerance", 1, &tolerance);
  this->needGradient();
  const std::string normal = this->getNormal(gradients);
  if (normal != "v.normal") this->surfacegradients = normal;
}

// The functions for one of the volumes.
std::string
SoX3DVolumeShader::getVolumeCode(const int index) const
{
  const Volume & volume = this->volumes[index];
  const std::string n = std::to_string(index), size = "size" + volume.sampler.substr(7);
  std::string text = "\nfloat value" + n + "(vec3 t) { return " + (volume.numcomponents < 3 ? "texture3D(" + volume.sampler + ", t).r" :
                                                                  "average(texture3D(" + volume.sampler + ", t))") + "; }\n";
  text += "\nVoxel load" + n + "(Voxel v)\n{\n  v.data = texture3D(" + volume.sampler + ", v.t);\n";
  if (volume.gradient) {
    text += "  vec3 d = 1.0 / " + size + ";\n"
      "  vec3 g = 0.5 * vec3(value" + n + "(v.t + vec3(d.x, 0.0, 0.0)) - value" + n + "(v.t - vec3(d.x, 0.0, 0.0)),\n"
      "                      value" + n + "(v.t + vec3(0.0, d.y, 0.0)) - value" + n + "(v.t - vec3(0.0, d.y, 0.0)),\n"
      "                      value" + n + "(v.t + vec3(0.0, 0.0, d.z)) - value" + n + "(v.t - vec3(0.0, 0.0, d.z)));\n"
      "  v.slope = length(g);\n"
      "  v.normal = v.slope > 0.0005 ? normalize(-g * " + size + " / dimensions) : vec3(0.0);\n";
  }
  text += "  return v;\n}\n\nvec4 first" + n + "(Voxel v) { return ";
  if (this->numsurfaces >= 0) text += "vec4(v.data.rgb, 1.0)";
  else if (volume.numcomponents == 1) text += "vec4(v.data.rgb, v.data.r)";
  else if (volume.numcomponents == 3) text += "vec4(v.data.rgb, dot(v.data.rgb, vec3(0.299, 0.587, 0.114)))";
  else text += "v.data";
  return text + "; }\n";
}

// How many dimensions are 0.
int
SoX3DVolumeShader::getNumFlat(void) const
{
  int num = 0;
  for (int i = 0; i < 3; i++) if (!(this->dimensions[i] > 0.0f)) num++;
  return num;
}

std::string
SoX3DVolumeShader::getSource(const int fog, const SbBool usedepth) const
{
  std::string text = startsource + this->globals;
  for (int i = 0; i < int(this->volumes.size()); i++) text += this->getVolumeCode(i);
  const SbBool surfaces = this->numsurfaces >= 0;
  if (this->lights) {
    if (surfaces) text += "\nfloat opacity(vec3 p) { return value0(p / dimensions + 0.5) > surfaces[0] ? 1.0 : 0.0; }\n";
    else text += "\nfloat opacity(vec3 p) { Voxel v; v.t = p / dimensions + 0.5; v.data = texture3D(" + this->volumes[0].sampler +
           ", v.t); return first0(v).a; }\n";
    text += lightsource;
  }
  text += this->functions + "\nvec4 shade(Voxel v" + (surfaces ? ", int surface" : "") + ")\n{\n" + this->shade + "}\n";
  // The color with the fog between the viewer and the voxel, multiplied with the opacity.
  text += "\nvec4 finish(vec4 c, vec3 p)\n{\n  c = clamp(c, 0.0, 1.0);\n";
  if (fog) {
    text += "  float z = abs((gl_ModelViewMatrix * vec4(p, 1.0)).z);\n  float clear = clamp(";
    text += fog == 1 ? "(gl_Fog.end - z) * gl_Fog.scale" : fog == 2 ? "exp(-gl_Fog.density * z)" : "exp(-gl_Fog.density * gl_Fog.density * z * z)";
    text += ", 0.0, 1.0);\n  c.rgb = mix(gl_Fog.color.rgb, c.rgb, clear);\n";
  }
  text += "  return vec4(c.rgb * c.a, c.a);\n}\n";

  const std::string empty = "  Voxel v;\n  v.normal = vec3(0.0);\n  v.slope = 0.0;\n  v.viewer = viewer;\n";
  const std::string viewer = "  vec3 direction = viewerposition.w > 0.0 ? normalize(position - viewerposition.xyz) : viewerposition.xyz;\n"
    "  vec3 viewer = -direction;\n";
  if (this->getNumFlat() > 0) {
    // There is one voxel for each pixel.
    text += "\nvoid main()\n{\n" + viewer + empty + "  vec4 result = vec4(0.0);\n  v.position = position;\n"
      "  v.t = position / max(dimensions, vec3(1e-20)) + 0.5;\n  v = load0(v);\n" +
      (surfaces ? "" : "  result = finish(shade(v), position);\n") + this->last + "  gl_FragColor = result;\n}\n";
    return text;
  }

  text += "\nuniform vec4 viewport;\nuniform vec2 depthrange;\nuniform int numplanes;\nuniform vec4 planes[8];\n";
  if (usedepth) text += "uniform sampler2D depthtexture;\n";
  text += "\n// The distance on the ray to what is at a depth.\n"
    "float distanceTo(float depth, vec3 origin, vec3 direction)\n{\n"
    "  vec4 p = unproject * vec4(projected.xy / projected.w, depth, 1.0);\n  return dot(p.xyz / p.w - origin, direction);\n}\n";

  text += "\nvoid main()\n{\n" + viewer +
    "  vec3 origin = viewerposition.w > 0.0 ? viewerposition.xyz : position;\n"
    "  vec3 inverse = 1.0 / (direction + vec3(equal(direction, vec3(0.0))) * 1e-20);\n"
    "  vec3 a = (-0.5 * dimensions - origin) * inverse, b = (0.5 * dimensions - origin) * inverse;\n"
    "  vec3 near = min(a, b), far = max(a, b);\n"
    "  float start = max(near.x, max(near.y, near.z)), end = min(far.x, min(far.y, far.z));\n"
    "  start = max(start, distanceTo(-1.0, origin, direction));\n";
  if (usedepth) {
    text += "  float depth = texture2D(depthtexture, (gl_FragCoord.xy - viewport.xy) / viewport.zw).r;\n"
      "  depth = (depth - depthrange.x) / (depthrange.y - depthrange.x);\n"
      "  if (depth < 1.0) end = min(end, distanceTo(depth * 2.0 - 1.0, origin, direction));\n";
  }
  text += "  for (int i = 0; i < 8; i++) {\n    if (i >= numplanes) break;\n"
    "    float height = dot(planes[i].xyz, origin) + planes[i].w, slope = dot(planes[i].xyz, direction);\n"
    "    if (abs(slope) < 1e-12) { if (height < 0.0) discard; }\n"
    "    else if (slope > 0.0) start = max(start, -height / slope);\n    else end = min(end, -height / slope);\n  }\n"
    "  if (end <= start) discard;\n"
    "  vec4 result = vec4(0.0);\n" + empty;
  const std::string steps = "  for (int i = 0; i < " + std::to_string(MAXSTEPS) + "; i++) {\n";
  if (surfaces) {
    text += "  float before = start, valuebefore = value0((origin + direction * start) / dimensions + 0.5);\n" + steps +
      "    if (before >= end || result.a > 0.995) break;\n"
      "    float t = min(before + stepsize, end), value = value0((origin + direction * t) / dimensions + 0.5);\n"
      "    if (value != valuebefore) {\n"
      "      bool up = value > valuebefore;\n"
      "      float low = min(value, valuebefore), high = max(value, valuebefore);\n"
      "      for (int j = 0; j < " + std::to_string(this->numsurfaces) + "; j++) {\n"
      "        int surface = up ? j : " + std::to_string(this->numsurfaces - 1) + " - j;\n"
      "        float wanted = surfaces[surface];\n"
      "        if (wanted <= low || wanted > high) continue;\n"
      "        float from = before, to = t;\n"
      "        for (int k = 0; k < 6; k++) {\n"
      "          float middle = 0.5 * (from + to);\n"
      "          if ((value0((origin + direction * middle) / dimensions + 0.5) >= wanted) == up) to = middle; else from = middle;\n"
      "        }\n"
      "        v.position = origin + direction * (0.5 * (from + to));\n"
      "        v.t = v.position / dimensions + 0.5;\n"
      "        v = load0(v);\n"
      "        if (v.slope <= tolerance) continue;\n" +
      (this->surfacegradients.empty() ? std::string() : "        v.normal = " + this->surfacegradients + ";\n") +
      "        result += (1.0 - result.a) * finish(shade(v, int(surfacestyles[surface] + 0.5)), v.position);\n"
      "      }\n    }\n    before = t;\n    valuebefore = value;\n  }\n";
  }
  else {
    text += "  start += 0.5 * stepsize;\n" + steps +
      "    float t = start + float(i) * stepsize, amount = min((end - t) / stepsize + 0.5, 1.0);\n"
      "    if (amount <= 0.0" + std::string(this->last.empty() ? " || result.a > 0.995" : "") + ") break;\n"
      "    v.position = origin + direction * t;\n"
      "    v.t = v.position / dimensions + 0.5;\n" +
      (this->all ? "" : "    if (texture3D(" + this->volumes[0].sampler + ", v.t) == vec4(vec3(0.0), " +
       (this->volumes[0].numcomponents % 2 ? "1.0" : "0.0") + ")) continue;\n") +
      "    v = load0(v);\n"
      "    vec4 c = finish(shade(v), v.position);\n"
      "    if (c.a <= 0.0) continue;\n"
      "    float a = 1.0 - pow(max(1.0 - c.a, 0.0), amount * opacityscale);\n"
      "    result += (1.0 - result.a) * a / c.a * c;\n"
      "  }\n";
  }
  text += this->last + "  gl_FragColor = result;\n}\n";
  return text;
}

namespace {

void
draw_box(const SbVec3f & dimensions, const int numflat)
{
  const SbVec3f h = dimensions * 0.5f;
  if (numflat == 3) {
    glBegin(GL_POINTS);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glEnd();
    return;
  }
  if (numflat == 2) {
    glBegin(GL_LINES);
    glVertex3fv((-h).getValue());
    glVertex3fv(h.getValue());
    glEnd();
    return;
  }
  glBegin(GL_QUADS);
  for (int axis = 0; axis < 3; axis++) {
    if (numflat == 1 && dimensions[axis] > 0.0f) continue;
    const int u = (axis + 1) % 3, w = (axis + 2) % 3;
    for (int side = numflat == 1 ? 1 : 0; side < 2; side++) {
      for (int i = 0; i < 4; i++) {
        const int corner = side ? i : 3 - i; // counterclockwise from outside
        SbVec3f p;
        p[axis] = side ? h[axis] : -h[axis];
        p[u] = corner == 1 || corner == 2 ? h[u] : -h[u];
        p[w] = corner >= 2 ? h[w] : -h[w];
        glVertex3fv(p.getValue());
      }
    }
  }
  glEnd();
}

void
convert(const SbMatrix & from, SbDPMatrix & to)
{
  for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) to[i][j] = from[i][j];
}

} // namespace

void
SoX3DVolumeShader::render(SoGLRenderAction * action, SoNode * node, Renderer & renderer)
{
  SoState * state = action->getState();
  const cc_glglue * glue = cc_glglue_instance(SoGLCacheContextElement::get(state));
  const SbMatrix & model = SoModelMatrixElement::get(state);
  const SbMatrix modelview = model * SoViewingMatrixElement::get(state);
  const SbMatrix & projection = SoProjectionMatrixElement::get(state);
  if (std::fabs(modelview.det4()) < 1e-30f) return;
  const int numflat = this->getNumFlat();

  // What is in front of the volume, or inside it, hides what is behind. A framebuffer object
  // with several samples for each pixel can not be read, so there is only the depth test for it.
  GLint buffers = 0, framebuffer = 0;
  glGetIntegerv(GL_SAMPLE_BUFFERS, &buffers);
  if (cc_glglue_glversion_matches_at_least(glue, 3, 0, 0)) glGetIntegerv(GL_FRAMEBUFFER_BINDING_EXT, &framebuffer);
  const SbBool usedepth = numflat == 0 && !(buffers > 0 && framebuffer != 0);
  int fog = 0;
  if (glIsEnabled(GL_FOG)) {
    GLint mode = 0;
    glGetIntegerv(GL_FOG_MODE, &mode);
    fog = mode == GL_LINEAR ? 1 : mode == GL_EXP ? 2 : 3;
  }
  if (numflat == 0) {
    this->globals += "uniform float opacityscale;\n";
  }

  const std::string source = this->getSource(fog, usedepth);
  GLint maxunits = 0;
  glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS_ARB, &maxunits);
  if (source != renderer.source) {
    renderer.source = source;
    renderer.numerrors = 0;
    SoX3DShaderSources sources;
    const SoX3DShaderSources::Part vertex = { FALSE, vertexsource }, fragment = { TRUE, source.c_str() };
    sources.parts.push_back(vertex);
    sources.parts.push_back(fragment);
    renderer.program.setSources(sources);
    if (int(this->textures.size()) + 1 > maxunits) {
      renderer.numerrors = 1;
      SoDebugError::postWarning("SoX3DVolumeDataNode", "OpenGL can not use %d textures for a volume here.", int(this->textures.size()) + 1);
    }
  }
  if (renderer.numerrors > 0) return;

  state->push();
  if (!renderer.program.enable(action, node)) {
    renderer.numerrors++;
    state->pop();
    return;
  }
  // The state must be known before it is changed.
  SoGLLazyElement::getInstance(state)->send(state, SoLazyElement::ALL_MASK);
  glPushAttrib(GL_ALL_ATTRIB_BITS);

  // The viewer and what is needed for the ray of a pixel.
  SbDPMatrix a, b;
  convert(modelview, a);
  convert(projection, b);
  const SbDPMatrix unproject = (a * b).inverse();
  float numbers[16];
  for (int i = 0; i < 16; i++) numbers[i] = float(unproject[i / 4][i % 4]);
  this->set("unproject", 16, numbers);
  const SbMatrix inverse = modelview.inverse();
  SbVec3f viewer;
  const SbBool perspective = projection[3][3] == 0.0f;
  if (perspective) inverse.multVecMatrix(SbVec3f(0.0f, 0.0f, 0.0f), viewer);
  else {
    inverse.multDirMatrix(SbVec3f(0.0f, 0.0f, -1.0f), viewer);
    (void) viewer.normalize();
  }
  const float viewernumbers[] = { viewer[0], viewer[1], viewer[2], perspective ? 1.0f : 0.0f };
  this->set("viewerposition", 4, viewernumbers);
  this->set("dimensions", 3, this->dimensions.getValue());

  // One step for each voxel, unless the application has another complexity than 0.5.
  float voxel = 0.0f;
  for (int i = 0; i < 3; i++) {
    const float size = this->dimensions[i] / float(SbMax(this->volumes[0].size[i], short(1)));
    if (size > 0.0f && (voxel == 0.0f || size < voxel)) voxel = size;
  }
  const float complexity = SbClamp(SoComplexityElement::get(state), 0.0f, 1.0f);
  const float stepsize = SbMax(voxel * std::pow(4.0f, 0.5f - complexity), this->dimensions.length() / float(MAXSTEPS - 1));
  this->set("stepsize", 1, &stepsize);
  const float opacityscale = voxel > 0.0f ? stepsize / voxel : 1.0f;
  this->set("opacityscale", 1, &opacityscale);

  // Vertex shaders do not have clip planes, so they are for the rays.
  const SoClipPlaneElement * clip = SoClipPlaneElement::getInstance(state);
  const int numplanes = SbMin(clip->getNum(), MAXPLANES);
  if (numflat == 0) {
    std::vector<float> planes(MAXPLANES * 4, 0.0f);
    const SbMatrix toobject = model.inverse();
    for (int i = 0; i < numplanes; i++) {
      SbPlane plane = clip->get(i);
      plane.transform(toobject);
      for (int j = 0; j < 3; j++) planes[i * 4 + j] = plane.getNormal()[j];
      planes[i * 4 + 3] = -plane.getDistanceFromOrigin();
    }
    this->set("planes", 4, &planes[0], MAXPLANES);
    this->setWhole("numplanes", numplanes);
    for (int i = 0; i < clip->getNum(); i++) glDisable(GLenum(GL_CLIP_PLANE0 + i));
  }

  if (this->lights) {
    const SoNodeList & nodes = SoLightElement::getLights(state);
    int numlights = 0;
    while (numlights < MAXLIGHTS && glIsEnabled(GLenum(GL_LIGHT0 + numlights))) numlights++;
    std::vector<float> radius(MAXLIGHTS, -1.0f);
    if (numlights == nodes.getLength()) {
      for (int i = 0; i < numlights; i++) {
        if (nodes[i]->isOfType(SoX3DPointLight::getClassTypeId())) radius[i] = static_cast<SoX3DPointLight *>(nodes[i])->radius.getValue();
        else if (nodes[i]->isOfType(SoX3DSpotLight::getClassTypeId())) radius[i] = static_cast<SoX3DSpotLight *>(nodes[i])->radius.getValue();
        else continue;
        SbVec3f direction;
        SoLightElement::getMatrix(state, i).multDirMatrix(SbVec3f(1.0f, 0.0f, 0.0f), direction);
        radius[i] *= direction.length();
      }
    }
    this->setWhole("numlights", numlights);
    this->set("radius", 1, &radius[0], radius.size());
  }

  renderer.textures.begin(state);
  for (size_t i = 0; i < this->textures.size(); i++) {
    cc_glglue_glActiveTexture(glue, GLenum(GL_TEXTURE0 + i));
    renderer.textures.bind(state, this->textures[i].node, this->textures[i].nearest);
    this->setWhole(this->textures[i].name, int(i));
  }
  renderer.textures.end(state);
  GLuint depthtexture = 0;
  if (usedepth) {
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    cc_glglue_glActiveTexture(glue, GLenum(GL_TEXTURE0 + this->textures.size()));
    glGenTextures(1, &depthtexture);
    glBindTexture(GL_TEXTURE_2D, depthtexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glCopyTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, viewport[0], viewport[1], viewport[2], viewport[3], 0);
    this->setWhole("depthtexture", int(this->textures.size()));
    const float port[] = { float(viewport[0]), float(viewport[1]), float(viewport[2]), float(viewport[3]) };
    this->set("viewport", 4, port);
    GLfloat range[2];
    glGetFloatv(GL_DEPTH_RANGE, range);
    this->set("depthrange", 2, range);
  }

  const COIN_GLhandle handle = COIN_GLhandle(SoGLShaderProgramElement::get(state)->getGLSLShaderProgramHandle(state));
  for (size_t i = 0; i < this->uniforms.size(); i++) {
    const Uniform & uniform = this->uniforms[i];
    const GLint location = glue->glGetUniformLocationARB(handle, uniform.name.c_str());
    if (location < 0) continue; // not used by the code
    const GLfloat * values = &uniform.values[0];
    const GLsizei num = GLsizei(uniform.values.size() / std::max(uniform.width, 1));
    switch (uniform.width) {
    case 0: glue->glUniform1iARB(location, GLint(values[0])); break;
    case 1: glue->glUniform1fvARB(location, num, values); break;
    case 2: glue->glUniform2fvARB(location, num, values); break;
    case 3: glue->glUniform3fvARB(location, num, values); break;
    case 4: glue->glUniform4fvARB(location, num, values); break;
    default: glue->glUniformMatrix4fvARB(location, num, GL_FALSE, values); break;
    }
  }

  // The colors are already multiplied with their opacity.
  glEnable(GL_BLEND);
  glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
  glDisable(GL_ALPHA_TEST);
  glDisable(GL_POLYGON_STIPPLE);
  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  glDepthMask(GL_FALSE);
  if (numflat == 0) {
    // The back is there also if the viewer is in the volume.
    glEnable(GL_CULL_FACE);
    glFrontFace(modelview.det3() < 0.0f ? GL_CW : GL_CCW);
    glCullFace(usedepth ? GL_FRONT : GL_BACK);
    if (usedepth) glDisable(GL_DEPTH_TEST);
  }
  else glDisable(GL_CULL_FACE);
  draw_box(this->dimensions, numflat);

  glPopAttrib();
  if (depthtexture) glDeleteTextures(1, &depthtexture);
  state->pop();
}

#endif // HAVE_X3D
