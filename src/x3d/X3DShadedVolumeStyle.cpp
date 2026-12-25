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
