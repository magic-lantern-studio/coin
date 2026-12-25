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
  \class SoX3DToneMappedVolumeStyle SoX3DToneMappedVolumeStyle.h Inventor/X3Dnodes/SoX3DToneMappedVolumeStyle.h
  \brief The SoX3DToneMappedVolumeStyle class is the X3D ToneMappedVolumeStyle node.

  \ingroup coin_X3Dnodes

  Has a color between a warm and a cool one, which depends on the direction of the lights. The
  colors of all lights are added. If there is no light, one at the viewer is used. The opacity
  does not change. See ISO/IEC 19775-1, 41.4.12.
*/

/*!
  \var SoSFColorRGBA SoX3DToneMappedVolumeStyle::coolColor
  The color of surfaces which do not face a light. The fourth component is ignored.
*/

/*!
  \var SoSFNode SoX3DToneMappedVolumeStyle::surfaceNormals
  A texture with three dimensions which has the normals, with -1 to 1 as 0 to 255. If there
  is none, they are computed from the differences between voxels.
*/

/*!
  \var SoSFColorRGBA SoX3DToneMappedVolumeStyle::warmColor
  The color of surfaces which face a light. The fourth component is ignored.
*/

#include <Inventor/X3Dnodes/SoX3DToneMappedVolumeStyle.h>

#include <Inventor/SbColor4f.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DToneMappedVolumeStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DToneMappedVolumeStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DToneMappedVolumeStyle);
}

/*!
  Constructor.
*/
SoX3DToneMappedVolumeStyle::SoX3DToneMappedVolumeStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DToneMappedVolumeStyle);
  SO_X3D_ADD_FIELDS_ToneMappedVolumeStyle();
}

/*!
  Destructor.
*/
SoX3DToneMappedVolumeStyle::~SoX3DToneMappedVolumeStyle()
{
}

// Doc in parent
void
SoX3DToneMappedVolumeStyle::addShaderCode(SoX3DVolumeShader & shader) const
{
  shader.needLights();
  const std::string warm = shader.addColor(this->warmColor.getValue()), cool = shader.addColor(this->coolColor.getValue());
  shader.add("  vec3 p = eyePosition(v.position), normal = " + shader.getNormal(this->surfaceNormals.getValue()) + ", n = eyeNormal(normal);\n"
             "  c.rgb = numlights > 0 ? vec3(0.0) : mix(" + cool + ".rgb, " + warm + ".rgb, 0.5 + 0.5 * dot(normal, v.viewer));\n"
             "  for (int i = 0; i < 8; i++) {\n    if (i >= numlights) break;\n"
             "    c.rgb += mix(" + cool + ".rgb, " + warm + ".rgb, 0.5 + 0.5 * dot(toLight(i, p).xyz, n));\n  }\n");
}

#endif // HAVE_X3D
