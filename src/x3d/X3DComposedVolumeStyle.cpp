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
  \class SoX3DComposedVolumeStyle SoX3DComposedVolumeStyle.h Inventor/X3Dnodes/SoX3DComposedVolumeStyle.h
  \brief The SoX3DComposedVolumeStyle class is the X3D ComposedVolumeStyle node.

  \ingroup coin_X3Dnodes

  Uses several styles. Each one changes the color and opacity which the one before it has
  made. Styles which are not enabled are left out. See ISO/IEC 19775-1, 41.4.4.
*/

/*!
  \var SoMFNode SoX3DComposedVolumeStyle::renderStyle
  The styles, in the order in which they are used.
*/

#include <Inventor/X3Dnodes/SoX3DComposedVolumeStyle.h>


#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DComposedVolumeStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DComposedVolumeStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DComposedVolumeStyle);
}

/*!
  Constructor.
*/
SoX3DComposedVolumeStyle::SoX3DComposedVolumeStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DComposedVolumeStyle);
  SO_X3D_ADD_FIELDS_ComposedVolumeStyle();
}

/*!
  Destructor.
*/
SoX3DComposedVolumeStyle::~SoX3DComposedVolumeStyle()
{
}

// Doc in parent
void
SoX3DComposedVolumeStyle::addShaderCode(SoX3DVolumeShader & shader) const
{
  for (int i = 0; i < this->renderStyle.getNum(); i++) shader.addStyle(this->renderStyle[i]);
}

#endif // HAVE_X3D
