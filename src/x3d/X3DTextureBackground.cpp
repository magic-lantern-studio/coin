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
  \class SoX3DTextureBackground SoX3DTextureBackground.h Inventor/X3Dnodes/SoX3DTextureBackground.h
  \brief The SoX3DTextureBackground class is the X3D TextureBackground node.

  \ingroup coin_X3Dnodes

  A background like SoX3DBackground, but its images are texture nodes. These can also be
  movies, or several textures. The \a transparency is not used for them. See ISO/IEC
  19775-1, 24.2.1 and 24.4.5.
*/

/*!
  \var SoSFNode SoX3DTextureBackground::frontTexture
  The texture on this side of the cube around the viewer, or \c NULL.
*/

/*!
  \var SoSFNode SoX3DTextureBackground::backTexture
  The texture on this side of the cube around the viewer, or \c NULL.
*/

/*!
  \var SoSFNode SoX3DTextureBackground::leftTexture
  The texture on this side of the cube around the viewer, or \c NULL.
*/

/*!
  \var SoSFNode SoX3DTextureBackground::rightTexture
  The texture on this side of the cube around the viewer, or \c NULL.
*/

/*!
  \var SoSFNode SoX3DTextureBackground::topTexture
  The texture on this side of the cube around the viewer, or \c NULL.
*/

/*!
  \var SoSFNode SoX3DTextureBackground::bottomTexture
  The texture on this side of the cube around the viewer, or \c NULL.
*/

#include <Inventor/X3Dnodes/SoX3DTextureBackground.h>

#include <Inventor/X3Dnodes/SoX3DMultiTexture.h>
#include <Inventor/X3Dnodes/SoX3DTexture2DNode.h>
#include <Inventor/actions/SoGLRenderAction.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DTextureBackground);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTextureBackground::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTextureBackground);
}

/*!
  Constructor.
*/
SoX3DTextureBackground::SoX3DTextureBackground(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTextureBackground);
  SO_X3D_ADD_FIELDS_TextureBackground();
}

/*!
  Destructor.
*/
SoX3DTextureBackground::~SoX3DTextureBackground()
{
}

// Doc in parent
void
SoX3DTextureBackground::renderImages(SoGLRenderAction * action)
{
  const SoSFNode * textures[] = {
    &this->frontTexture, &this->backTexture, &this->leftTexture, &this->rightTexture, &this->topTexture, &this->bottomTexture
  };
  for (int i = 0; i < 6; i++) {
    SoNode * node = textures[i]->getValue();
    if (node && (node->isOfType(SoX3DTexture2DNode::getClassTypeId()) || node->isOfType(SoX3DMultiTexture::getClassTypeId()))) {
      this->renderSide(action, Side(i), node);
    }
  }
}

#endif // HAVE_X3D
