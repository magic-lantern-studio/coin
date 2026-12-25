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
  \class SoX3DBoundaryEnhancementVolumeStyle SoX3DBoundaryEnhancementVolumeStyle.h Inventor/X3Dnodes/SoX3DBoundaryEnhancementVolumeStyle.h
  \brief The SoX3DBoundaryEnhancementVolumeStyle class is the X3D BoundaryEnhancementVolumeStyle node.

  \ingroup coin_X3Dnodes

  Makes voxels more opaque where the data changes, and less where it does not. The opacity is
  multiplied with retainedOpacity + boundaryOpacity * difference ^ opacityFactor. The
  difference is that to the next voxel, from 0 to 1. See ISO/IEC 19775-1, 41.4.2.
*/

/*!
  \var SoSFFloat SoX3DBoundaryEnhancementVolumeStyle::boundaryOpacity
  How much of the opacity depends on the difference between voxels.
*/

/*!
  \var SoSFFloat SoX3DBoundaryEnhancementVolumeStyle::opacityFactor
  The power of the difference.
*/

/*!
  \var SoSFFloat SoX3DBoundaryEnhancementVolumeStyle::retainedOpacity
  How much of the opacity stays.
*/

#include <Inventor/X3Dnodes/SoX3DBoundaryEnhancementVolumeStyle.h>


#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DBoundaryEnhancementVolumeStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DBoundaryEnhancementVolumeStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DBoundaryEnhancementVolumeStyle);
}

/*!
  Constructor.
*/
SoX3DBoundaryEnhancementVolumeStyle::SoX3DBoundaryEnhancementVolumeStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DBoundaryEnhancementVolumeStyle);
  SO_X3D_ADD_FIELDS_BoundaryEnhancementVolumeStyle();
}

/*!
  Destructor.
*/
SoX3DBoundaryEnhancementVolumeStyle::~SoX3DBoundaryEnhancementVolumeStyle()
{
}

// Doc in parent
void
SoX3DBoundaryEnhancementVolumeStyle::addShaderCode(SoX3DVolumeShader & shader) const
{
  shader.needGradient();
  shader.add("  c.a *= " + shader.addNumber(this->retainedOpacity.getValue()) + " + " + shader.addNumber(this->boundaryOpacity.getValue()) +
             " * pow(max(v.slope, 1e-10), " + shader.addNumber(this->opacityFactor.getValue()) + ");\n");
}

#endif // HAVE_X3D
