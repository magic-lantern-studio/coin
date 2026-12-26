// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2026 Wizzer Works
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  For information concerning this source file, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif // HAVE_CONFIG_H

#ifdef HAVE_X3D

/*!
  \class SoX3DShadedVolumeStyle SoX3DShadedVolumeStyle.h Inventor/X3Dnodes/SoX3DShadedVolumeStyle.h
  \brief The SoX3DShadedVolumeStyle class is the X3D ShadedVolumeStyle node.

  \ingroup coin_X3Dnodes

  Uses the lights of the scene, as for other shapes with a material. The light of all lights is
  reduced on its way through the volume if \a shadows is \c TRUE. Other shapes do not have
  a shadow on the volume. See ISO/IEC 19775-1, 41.4.10.
*/

/*!
  \var SoSFBool SoX3DShadedVolumeStyle::lighting
  Whether lights are used. If not, the color is the diffuse color.
*/

/*!
  \var SoSFNode SoX3DShadedVolumeStyle::material
  The material. Without one, the diffuse color is that of the voxel, and there is no ambient
  or specular light.
*/

/*!
  \var SoSFString SoX3DShadedVolumeStyle::phaseFunction
  How light is scattered in the volume. This is not used: only light which comes directly
  from the lights is computed.
*/

/*!
  \var SoSFBool SoX3DShadedVolumeStyle::shadows
  Whether the volume keeps light from what is behind it. This needs much more time.
*/

/*!
  \var SoSFNode SoX3DShadedVolumeStyle::surfaceNormals
  A texture with three dimensions which has the normals, with -1 to 1 as 0 to 255. If there
  is none, they are computed from the differences between voxels.
*/

#include <Inventor/X3Dnodes/SoX3DShadedVolumeStyle.h>

#include <Inventor/SbColor4f.h>
#include <Inventor/X3Dnodes/SoX3DMaterial.h>
#include <Inventor/X3Dnodes/SoX3DTwoSidedMaterial.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DShadedVolumeStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DShadedVolumeStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DShadedVolumeStyle);
}

/*!
  Constructor.
*/
SoX3DShadedVolumeStyle::SoX3DShadedVolumeStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DShadedVolumeStyle);
  SO_X3D_ADD_FIELDS_ShadedVolumeStyle();
}

/*!
  Destructor.
*/
SoX3DShadedVolumeStyle::~SoX3DShadedVolumeStyle()
{
}

// Doc in parent
void
SoX3DShadedVolumeStyle::addShaderCode(SoX3DVolumeShader & shader) const
{
  SbColor4f diffuse(1.0f, 1.0f, 1.0f, 1.0f), specular(0.0f, 0.0f, 0.0f, 1.0f), emissive(0.0f, 0.0f, 0.0f, 1.0f);
  float ambient = 0.0f, shininess = 0.0f;
  SoNode * node = this->material.getValue();
  const SbBool simple = node && node->isOfType(SoX3DMaterial::getClassTypeId());
  const SbBool hasmaterial = simple || (node && node->isOfType(SoX3DTwoSidedMaterial::getClassTypeId()));
  if (hasmaterial) {
    // A volume has no back, so only the values for the front are used.
    const SoX3DMaterial * one = simple ? static_cast<SoX3DMaterial *>(node) : NULL;
    const SoX3DTwoSidedMaterial * two = simple ? NULL : static_cast<SoX3DTwoSidedMaterial *>(node);
    diffuse = SbColor4f((one ? one->diffuseColor : two->diffuseColor).getValue(), 1.0f - (one ? one->transparency : two->transparency).getValue());
    specular = SbColor4f((one ? one->specularColor : two->specularColor).getValue(), 1.0f);
    emissive = SbColor4f((one ? one->emissiveColor : two->emissiveColor).getValue(), 1.0f);
    ambient = (one ? one->ambientIntensity : two->ambientIntensity).getValue();
    shininess = (one ? one->shininess : two->shininess).getValue();
    shader.add("  c = vec4(" + shader.addColor(diffuse) + ".rgb, c.a * " + shader.addNumber(diffuse[3]) + ");\n");
  }
  if (!this->lighting.getValue()) return;

  shader.needLights();
  shader.add("  vec3 p = eyePosition(v.position), n = eyeNormal(" + shader.getNormal(this->surfaceNormals.getValue()) + ");\n"
             "  vec3 viewer = normalize(mat3(gl_ModelViewMatrix[0].xyz, gl_ModelViewMatrix[1].xyz, gl_ModelViewMatrix[2].xyz) * v.viewer);\n"
             "  vec3 color = " + shader.addColor(emissive) + ".rgb;\n"
             "  for (int i = 0; i < 8; i++) {\n    if (i >= numlights) break;\n"
             "    vec4 light = toLight(i, p);\n"
             "    if (light.w <= 0.0) continue;\n"
             "    color += light.w * " + shader.addNumber(ambient) + " * gl_LightSource[i].ambient.rgb * c.rgb;\n"
             "    float facing = dot(n, light.xyz);\n"
             "    if (facing <= 0.0) continue;\n" +
             (this->shadows.getValue() ? "    if (c.a > 0.004) light.w *= unshadowed(v.position, light.xyz);\n" : "") +
             "    color += light.w * facing * gl_LightSource[i].diffuse.rgb * c.rgb;\n" +
             (hasmaterial ? "    color += light.w * gl_LightSource[i].specular.rgb * " + shader.addColor(specular) +
              ".rgb * pow(max(dot(n, unit(light.xyz + viewer)), 1e-10), " + shader.addNumber(shininess * 128.0f) + ");\n" : std::string()) +
             "  }\n  c.rgb = color;\n");
}

#endif // HAVE_X3D
