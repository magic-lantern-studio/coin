// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2026 Wizzer Works
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  For information concerning this source file, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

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
