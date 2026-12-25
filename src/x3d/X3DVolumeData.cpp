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
  \class SoX3DVolumeData SoX3DVolumeData.h Inventor/X3Dnodes/SoX3DVolumeData.h
  \brief The SoX3DVolumeData class is the X3D VolumeData node.

  \ingroup coin_X3Dnodes

  Draws a volume with one style. See ISO/IEC 19775-1, 41.4.13.
*/

/*!
  \var SoSFNode SoX3DVolumeData::renderStyle
  How the data is drawn. Without a style, the color of a voxel is that of the texture. Its
  opacity is the alpha component. For textures without one it is the brightness.
*/

/*!
  \var SoSFNode SoX3DVolumeData::voxels
  The data, as a texture with three dimensions.
*/

#include <Inventor/X3Dnodes/SoX3DVolumeData.h>


#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DVolumeData);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DVolumeData::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DVolumeData);
}

/*!
  Constructor.
*/
SoX3DVolumeData::SoX3DVolumeData(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DVolumeData);
  SO_X3D_ADD_FIELDS_VolumeData();
}

/*!
  Destructor.
*/
SoX3DVolumeData::~SoX3DVolumeData()
{
}

// Doc in parent
void
SoX3DVolumeData::setupShader(SoX3DVolumeShader & shader) const
{
  if (!shader.setVoxels(this->voxels.getValue())) return;
  shader.addCode("  " + shader.getStyle(this->renderStyle.getValue()) + "\n");
}

#endif // HAVE_X3D
