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
  \class SoX3DPixelTexture SoX3DPixelTexture.h Inventor/X3Dnodes/SoX3DPixelTexture.h
  \brief The SoX3DPixelTexture class is the X3D PixelTexture node.

  \ingroup coin_X3Dnodes

  A texture with the image given in the scene. See ISO/IEC 19775-1, 18.4.6.
*/

/*!
  \var SoSFImage SoX3DPixelTexture::image
  The image. The first pixel is the lower left one.
*/

#include <Inventor/X3Dnodes/SoX3DPixelTexture.h>

#include <Inventor/SbImage.h>

#include "x3d/SoX3DMacrosP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DPixelTextureP {
public:
  SoX3DPixelTextureP(void) : valid(FALSE) { }
  SbImage image; // a copy, as SoGLImage keeps a pointer to it
  SbBool valid;
#ifdef COIN_THREADSAFE
  SbMutex mutex;
#endif // COIN_THREADSAFE
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DPixelTexture);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DPixelTexture::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DPixelTexture);
}

/*!
  Constructor.
*/
SoX3DPixelTexture::SoX3DPixelTexture(void)
{
  PRIVATE(this) = new SoX3DPixelTextureP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DPixelTexture);
  SO_X3D_ADD_FIELDS_PixelTexture();
}

/*!
  Destructor.
*/
SoX3DPixelTexture::~SoX3DPixelTexture()
{
  delete PRIVATE(this);
}

// Doc in parent
const SbImage &
SoX3DPixelTexture::getImage()
{
#ifdef COIN_THREADSAFE
  PRIVATE(this)->mutex.lock();
#endif // COIN_THREADSAFE
  if (!PRIVATE(this)->valid) {
    SbVec2s size;
    int numcomponents;
    const unsigned char * bytes = this->image.getValue(size, numcomponents);
    PRIVATE(this)->image.setValue(size, numcomponents, bytes);
    PRIVATE(this)->valid = TRUE;
  }
#ifdef COIN_THREADSAFE
  PRIVATE(this)->mutex.unlock();
#endif // COIN_THREADSAFE
  return PRIVATE(this)->image;
}

// Doc in parent
void
SoX3DPixelTexture::notify(SoNotList * list)
{
  if (list->getLastField() == &this->image) PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
