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
  \class SoX3DEdgeEnhancementVolumeStyle SoX3DEdgeEnhancementVolumeStyle.h Inventor/X3Dnodes/SoX3DEdgeEnhancementVolumeStyle.h
  \brief The SoX3DEdgeEnhancementVolumeStyle class is the X3D EdgeEnhancementVolumeStyle node.

  \ingroup coin_X3Dnodes

  Colors voxels where the surface is seen from the side. See ISO/IEC 19775-1, 41.4.5.
*/

/*!
  \var SoSFColorRGBA SoX3DEdgeEnhancementVolumeStyle::edgeColor
  The color of edges.
*/

/*!
  \var SoSFFloat SoX3DEdgeEnhancementVolumeStyle::gradientThreshold
  The angle between the normal and the direction to the viewer from which the color is
  changed.
*/

/*!
  \var SoSFNode SoX3DEdgeEnhancementVolumeStyle::surfaceNormals
  A texture with three dimensions which has the normals, with -1 to 1 as 0 to 255. If there
  is none, they are computed from the differences between voxels.
*/

#include <Inventor/X3Dnodes/SoX3DEdgeEnhancementVolumeStyle.h>

#include <Inventor/SbColor4f.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DEdgeEnhancementVolumeStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DEdgeEnhancementVolumeStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DEdgeEnhancementVolumeStyle);
}

/*!
  Constructor.
*/
SoX3DEdgeEnhancementVolumeStyle::SoX3DEdgeEnhancementVolumeStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DEdgeEnhancementVolumeStyle);
  SO_X3D_ADD_FIELDS_EdgeEnhancementVolumeStyle();
}

/*!
  Destructor.
*/
SoX3DEdgeEnhancementVolumeStyle::~SoX3DEdgeEnhancementVolumeStyle()
{
}

// Doc in parent
void
SoX3DEdgeEnhancementVolumeStyle::addShaderCode(SoX3DVolumeShader & shader) const
{
  const std::string normal = shader.getNormal(this->surfaceNormals.getValue());
  shader.add("  vec3 n = " + normal + ";\n  float angle = abs(dot(n, v.viewer));\n"
             "  if (n != vec3(0.0) && angle < cos(" + shader.addNumber(this->gradientThreshold.getValue()) + ")) c.rgb = mix(" +
             shader.addColor(this->edgeColor.getValue()) + ".rgb, c.rgb, angle);\n");
}

#endif // HAVE_X3D
