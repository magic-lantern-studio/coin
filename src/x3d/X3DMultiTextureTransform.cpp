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
  \class SoX3DMultiTextureTransform SoX3DMultiTextureTransform.h Inventor/X3Dnodes/SoX3DMultiTextureTransform.h
  \brief The SoX3DMultiTextureTransform class is the X3D MultiTextureTransform node.

  \ingroup coin_X3Dnodes

  Texture coordinate transforms for several textures, for the
  \a textureTransform field of SoX3DAppearance. If there are fewer than there are
  textures, the last is used for the rest. See ISO/IEC 19775-1, 18.4.5.
*/

/*!
  \var SoMFNode SoX3DMultiTextureTransform::textureTransform
  The transforms, one for each texture.
*/

#include <Inventor/X3Dnodes/SoX3DMultiTextureTransform.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DMultiTextureTransform);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DMultiTextureTransform::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DMultiTextureTransform);
}

/*!
  Constructor.
*/
SoX3DMultiTextureTransform::SoX3DMultiTextureTransform(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DMultiTextureTransform);
  SO_X3D_ADD_FIELDS_MultiTextureTransform();
}

/*!
  Destructor.
*/
SoX3DMultiTextureTransform::~SoX3DMultiTextureTransform()
{
}

// Doc in parent
const SoMFNode &
SoX3DMultiTextureTransform::getChannels(void) const
{
  return this->textureTransform;
}

// Doc in parent
void
SoX3DMultiTextureTransform::doAction(SoAction * action)
{
  inherited::doAction(action);
  this->repeatLastChannel(action);
}

#endif // HAVE_X3D
