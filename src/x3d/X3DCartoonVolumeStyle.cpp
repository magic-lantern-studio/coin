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
  \class SoX3DCartoonVolumeStyle SoX3DCartoonVolumeStyle.h Inventor/X3Dnodes/SoX3DCartoonVolumeStyle.h
  \brief The SoX3DCartoonVolumeStyle class is the X3D CartoonVolumeStyle node.

  \ingroup coin_X3Dnodes

  Has a few flat colors, which depend on the angle between the surface and the viewer.
  Surfaces which do not face the viewer are not drawn. The colors between the two fields are
  interpolated as hue, saturation and value. See ISO/IEC 19775-1, 41.4.3.
*/

/*!
  \var SoSFInt32 SoX3DCartoonVolumeStyle::colorSteps
  The number of colors, from 1 to 64. With 1, only \a orthogonalColor is used.
*/

/*!
  \var SoSFColorRGBA SoX3DCartoonVolumeStyle::orthogonalColor
  The color of surfaces which face the viewer.
*/

/*!
  \var SoSFColorRGBA SoX3DCartoonVolumeStyle::parallelColor
  The color of surfaces which are seen from the side.
*/

/*!
  \var SoSFNode SoX3DCartoonVolumeStyle::surfaceNormals
  A texture with three dimensions which has the normals, with -1 to 1 as 0 to 255. If there
  is none, they are computed from the differences between voxels.
*/

#include <Inventor/X3Dnodes/SoX3DCartoonVolumeStyle.h>

#include <cmath>
#include <vector>

#include <Inventor/SbColor.h>
#include <Inventor/SbColor4f.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DCartoonVolumeStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DCartoonVolumeStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DCartoonVolumeStyle);
}

/*!
  Constructor.
*/
SoX3DCartoonVolumeStyle::SoX3DCartoonVolumeStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DCartoonVolumeStyle);
  SO_X3D_ADD_FIELDS_CartoonVolumeStyle();
}

/*!
  Destructor.
*/
SoX3DCartoonVolumeStyle::~SoX3DCartoonVolumeStyle()
{
}

// Interpolates the hue, saturation and value of the colors.
static SbColor4f
mix(const SbColor4f & from, const SbColor4f & to, const float part)
{
  if (part <= 0.0f) return from;
  if (part >= 1.0f) return to;
  float a[3], b[3];
  SbColor(from[0], from[1], from[2]).getHSVValue(a);
  SbColor(to[0], to[1], to[2]).getHSVValue(b);
  // Gray has no hue, and black no saturation.
  if (a[2] <= 0.0f) a[1] = b[1];
  if (b[2] <= 0.0f) b[1] = a[1];
  if (a[1] <= 0.0f || a[2] <= 0.0f) a[0] = b[0];
  if (b[1] <= 0.0f || b[2] <= 0.0f) b[0] = a[0];
  // The shorter way around the circle.
  if (b[0] - a[0] > 0.5f) a[0] += 1.0f;
  else if (a[0] - b[0] > 0.5f) b[0] += 1.0f;
  float hsv[3];
  for (int i = 0; i < 3; i++) hsv[i] = a[i] + (b[i] - a[i]) * part;
  hsv[0] -= std::floor(hsv[0]);
  SbColor color;
  color.setHSVValue(hsv);
  return SbColor4f(color, from[3] + (to[3] - from[3]) * part);
}

// Doc in parent
void
SoX3DCartoonVolumeStyle::addShaderCode(SoX3DVolumeShader & shader) const
{
  const int num = SbClamp(this->colorSteps.getValue(), int32_t(1), int32_t(64));
  std::vector<SbColor4f> colors;
  for (int i = 0; i < num; i++) {
    // The first and last one are those of the fields, and the others are for the middle.
    const float part = i == 0 ? 0.0f : i == num - 1 ? 1.0f : (float(i) + 0.5f) / float(num);
    colors.push_back(mix(this->orthogonalColor.getValue(), this->parallelColor.getValue(), part));
  }
  const std::string name = shader.addColors(colors), last = std::to_string(num - 1);
  shader.add("  float angle = dot(" + shader.getNormal(this->surfaceNormals.getValue()) + ", v.viewer);\n"
             "  if (angle <= 0.0) return vec4(0.0);\n"
             "  int number = int(acos(min(angle, 1.0)) / 1.5707964 * " + std::to_string(num) + ".0);\n"
             "  vec4 color = " + name + "[number > " + last + " ? " + last + " : number];\n"
             "  c = vec4(color.rgb, color.a * c.a);\n");
}

#endif // HAVE_X3D
