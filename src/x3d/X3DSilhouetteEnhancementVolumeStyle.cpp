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
  \class SoX3DSilhouetteEnhancementVolumeStyle SoX3DSilhouetteEnhancementVolumeStyle.h Inventor/X3Dnodes/SoX3DSilhouetteEnhancementVolumeStyle.h
  \brief The SoX3DSilhouetteEnhancementVolumeStyle class is the X3D SilhouetteEnhancementVolumeStyle node.

  \ingroup coin_X3Dnodes

  Makes voxels more opaque where the surface is seen from the side. The opacity is multiplied
  with silhouetteRetainedOpacity + silhouetteBoundaryOpacity * (1 - |n * v|) ^
  silhouetteSharpness, where n is the normal and v the direction to the viewer. Voxels without
  a normal only have the first part. See ISO/IEC 19775-1, 41.4.11.
*/

/*!
  \var SoSFFloat SoX3DSilhouetteEnhancementVolumeStyle::silhouetteBoundaryOpacity
  How much of the opacity depends on the angle.
*/

/*!
  \var SoSFFloat SoX3DSilhouetteEnhancementVolumeStyle::silhouetteRetainedOpacity
  How much of the opacity stays.
*/

/*!
  \var SoSFFloat SoX3DSilhouetteEnhancementVolumeStyle::silhouetteSharpness
  The power for the angle.
*/

/*!
  \var SoSFNode SoX3DSilhouetteEnhancementVolumeStyle::surfaceNormals
  A texture with three dimensions which has the normals, with -1 to 1 as 0 to 255. If there
  is none, they are computed from the differences between voxels.
*/

#include <Inventor/X3Dnodes/SoX3DSilhouetteEnhancementVolumeStyle.h>


#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DSilhouetteEnhancementVolumeStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSilhouetteEnhancementVolumeStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSilhouetteEnhancementVolumeStyle);
}

/*!
  Constructor.
*/
SoX3DSilhouetteEnhancementVolumeStyle::SoX3DSilhouetteEnhancementVolumeStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSilhouetteEnhancementVolumeStyle);
  SO_X3D_ADD_FIELDS_SilhouetteEnhancementVolumeStyle();
}

/*!
  Destructor.
*/
SoX3DSilhouetteEnhancementVolumeStyle::~SoX3DSilhouetteEnhancementVolumeStyle()
{
}

// Doc in parent
void
SoX3DSilhouetteEnhancementVolumeStyle::addShaderCode(SoX3DVolumeShader & shader) const
{
  const std::string normal = shader.getNormal(this->surfaceNormals.getValue());
  shader.add("  vec3 n = " + normal + ";\n  float side = n == vec3(0.0) ? 0.0 : pow(max(1.0 - abs(dot(n, v.viewer)), 1e-10), " +
             shader.addNumber(this->silhouetteSharpness.getValue()) + ");\n  c.a *= " + shader.addNumber(this->silhouetteRetainedOpacity.getValue()) +
             " + " + shader.addNumber(this->silhouetteBoundaryOpacity.getValue()) + " * side;\n");
}

#endif // HAVE_X3D
