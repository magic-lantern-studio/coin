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
  \class SoX3DComposedCubeMapTexture SoX3DComposedCubeMapTexture.h Inventor/X3Dnodes/SoX3DComposedCubeMapTexture.h
  \brief The SoX3DComposedCubeMapTexture class is the X3D ComposedCubeMapTexture node.

  \ingroup coin_X3Dnodes

  A cube map with images from other textures. Only the images of these are used. See
  ISO/IEC 19775-1, 34.4.1.
*/

/*!
  \var SoSFNode SoX3DComposedCubeMapTexture::front
  A node with the image for this side, such as SoX3DImageTexture or SoX3DPixelTexture.
*/

/*!
  \var SoSFNode SoX3DComposedCubeMapTexture::back
  A node with the image for this side, such as SoX3DImageTexture or SoX3DPixelTexture.
*/

/*!
  \var SoSFNode SoX3DComposedCubeMapTexture::left
  A node with the image for this side, such as SoX3DImageTexture or SoX3DPixelTexture.
*/

/*!
  \var SoSFNode SoX3DComposedCubeMapTexture::right
  A node with the image for this side, such as SoX3DImageTexture or SoX3DPixelTexture.
*/

/*!
  \var SoSFNode SoX3DComposedCubeMapTexture::top
  A node with the image for this side, such as SoX3DImageTexture or SoX3DPixelTexture.
*/

/*!
  \var SoSFNode SoX3DComposedCubeMapTexture::bottom
  A node with the image for this side, such as SoX3DImageTexture or SoX3DPixelTexture.
*/

#include <Inventor/X3Dnodes/SoX3DComposedCubeMapTexture.h>

#include <Inventor/SbImage.h>
#include <Inventor/X3Dnodes/SoX3DTexture2DNode.h>

#include "x3d/SoX3DMacrosP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DComposedCubeMapTextureP {
public:
  SoX3DComposedCubeMapTextureP(void) : valid(FALSE) { }
  SbImage images[6];
  SbBool valid;
#ifdef COIN_THREADSAFE
  SbMutex mutex;
#endif // COIN_THREADSAFE
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DComposedCubeMapTexture);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DComposedCubeMapTexture::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DComposedCubeMapTexture);
}

/*!
  Constructor.
*/
SoX3DComposedCubeMapTexture::SoX3DComposedCubeMapTexture(void)
{
  PRIVATE(this) = new SoX3DComposedCubeMapTextureP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DComposedCubeMapTexture);
  SO_X3D_ADD_FIELDS_ComposedCubeMapTexture();
}

/*!
  Destructor.
*/
SoX3DComposedCubeMapTexture::~SoX3DComposedCubeMapTexture()
{
  delete PRIVATE(this);
}

// Doc in parent
const SbImage *
SoX3DComposedCubeMapTexture::getImages(void)
{
#ifdef COIN_THREADSAFE
  PRIVATE(this)->mutex.lock();
#endif // COIN_THREADSAFE
  if (!PRIVATE(this)->valid) {
    PRIVATE(this)->valid = TRUE;
    const SoSFNode * fields[] = { &this->front, &this->back, &this->left, &this->right, &this->top, &this->bottom };
    for (int i = 0; i < 6; i++) {
      SoNode * node = fields[i]->getValue();
      PRIVATE(this)->images[i] = node && node->isOfType(SoX3DTexture2DNode::getClassTypeId()) ?
        static_cast<SoX3DTexture2DNode *>(node)->getImage() : SbImage();
    }
  }
#ifdef COIN_THREADSAFE
  PRIVATE(this)->mutex.unlock();
#endif // COIN_THREADSAFE
  return PRIVATE(this)->images;
}

// Doc in parent
void
SoX3DComposedCubeMapTexture::notify(SoNotList * list)
{
  // Also called when one of the textures changes.
  if (list->getLastField() != &this->metadata) PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
