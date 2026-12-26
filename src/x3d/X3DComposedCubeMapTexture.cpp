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
