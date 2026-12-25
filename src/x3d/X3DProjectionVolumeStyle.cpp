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
  \class SoX3DProjectionVolumeStyle SoX3DProjectionVolumeStyle.h Inventor/X3Dnodes/SoX3DProjectionVolumeStyle.h
  \brief The SoX3DProjectionVolumeStyle class is the X3D ProjectionVolumeStyle node.

  \ingroup coin_X3Dnodes

  Has the largest, the smallest or the average value on the ray of a pixel. The value of a
  voxel with a color is the average of its components, and the result is gray. The opacity is
  that of the voxel, or 1 for data without an alpha component.

  In an SoX3DSegmentedVolumeData, this is drawn behind the segments with other styles. It is
  ignored in an SoX3DIsoSurfaceVolumeData. See ISO/IEC 19775-1, 41.4.8.
*/

/*!
  \var SoSFFloat SoX3DProjectionVolumeStyle::intensityThreshold
  If this is not 0, "MAX" is the first largest value on the ray which is larger than this.
*/

/*!
  \var SoSFString SoX3DProjectionVolumeStyle::type
  "MAX", "MIN" or "AVERAGE".
*/

#include <Inventor/X3Dnodes/SoX3DProjectionVolumeStyle.h>


#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DProjectionVolumeStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DProjectionVolumeStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DProjectionVolumeStyle);
}

/*!
  Constructor.
*/
SoX3DProjectionVolumeStyle::SoX3DProjectionVolumeStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DProjectionVolumeStyle);
  SO_X3D_ADD_FIELDS_ProjectionVolumeStyle();
}

/*!
  Destructor.
*/
SoX3DProjectionVolumeStyle::~SoX3DProjectionVolumeStyle()
{
}

// Doc in parent
void
SoX3DProjectionVolumeStyle::addShaderCode(SoX3DVolumeShader & shader) const
{
  // This is not for a single voxel, so it is in SoX3DVolumeShader.
  (void) shader;
}

#endif // HAVE_X3D
