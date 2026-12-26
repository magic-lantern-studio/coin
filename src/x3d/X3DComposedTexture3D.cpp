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
  \class SoX3DComposedTexture3D SoX3DComposedTexture3D.h Inventor/X3Dnodes/SoX3DComposedTexture3D.h
  \brief The SoX3DComposedTexture3D class is the X3D ComposedTexture3D node.

  \ingroup coin_X3Dnodes

  The images of other textures are put behind each other, with the first one at depth 0.
  They must have the same size. Other properties of these textures are not used. See
  ISO/IEC 19775-1, 33.4.1.
*/

/*!
  \var SoMFNode SoX3DComposedTexture3D::texture
  Nodes with images, such as SoX3DImageTexture or SoX3DPixelTexture.
*/

#include <Inventor/X3Dnodes/SoX3DComposedTexture3D.h>

#include <climits>
#include <vector>

#include <Inventor/SbImage.h>
#include <Inventor/X3Dnodes/SoX3DTexture2DNode.h>
#include <Inventor/errors/SoDebugError.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DPixelsP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DComposedTexture3DP {
public:
  SoX3DComposedTexture3DP(void) : valid(FALSE) { }
  void setImage(const SoMFNode & field);
  SbImage image;
  SbBool valid;
#ifdef COIN_THREADSAFE
  SbMutex mutex;
#endif // COIN_THREADSAFE
};

// Leaves the image empty if there are none, or they can not be put together.
void
SoX3DComposedTexture3DP::setImage(const SoMFNode & field)
{
  this->image.setValue(SbVec3s(0, 0, 0), 0, NULL);
  const int num = field.getNum();
  std::vector<const SbImage *> images;
  SbVec2s size(0, 0);
  int numcomponents = 0;
  for (int i = 0; i < num; i++) {
    SoNode * node = field[i];
    if (!node || !node->isOfType(SoX3DTexture2DNode::getClassTypeId())) continue;
    const SbImage & slice = static_cast<SoX3DTexture2DNode *>(node)->getImage();
    SbVec2s slicesize;
    int components;
    if (!slice.getValue(slicesize, components)) return; // there is a warning for files
    if (images.empty()) size = slicesize;
    if (slicesize != size) {
      SoDebugError::postWarning("SoX3DComposedTexture3D", "The images must have the same size, but one of them has %d x %d "
                                "and another %d x %d.", size[0], size[1], slicesize[0], slicesize[1]);
      return;
    }
    numcomponents = SoX3DPixels::combine(numcomponents, components);
    images.push_back(&slice);
  }
  const double total = double(size[0]) * double(size[1]) * double(images.size()) * numcomponents;
  if (images.empty() || total < 1.0) return;
  if (images.size() > size_t(SHRT_MAX) || total > double(INT_MAX)) {
    SoDebugError::postWarning("SoX3DComposedTexture3D", "There are too many images.");
    return;
  }

  const size_t numpixels = size_t(size[0]) * size_t(size[1]);
  std::vector<unsigned char> bytes(static_cast<size_t>(total));
  unsigned char * to = &bytes[0];
  for (size_t i = 0; i < images.size(); i++) {
    SbVec2s slicesize;
    int components;
    const unsigned char * from = images[i]->getValue(slicesize, components);
    // All of them get as many components as the one with the most.
    SoX3DPixels::convert(from, components, to, numcomponents, numpixels);
    to += numpixels * size_t(numcomponents);
  }
  this->image.setValue(SbVec3s(size[0], size[1], short(images.size())), numcomponents, &bytes[0]);
}

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DComposedTexture3D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DComposedTexture3D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DComposedTexture3D);
}

/*!
  Constructor.
*/
SoX3DComposedTexture3D::SoX3DComposedTexture3D(void)
{
  PRIVATE(this) = new SoX3DComposedTexture3DP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DComposedTexture3D);
  SO_X3D_ADD_FIELDS_ComposedTexture3D();
}

/*!
  Destructor.
*/
SoX3DComposedTexture3D::~SoX3DComposedTexture3D()
{
  delete PRIVATE(this);
}

// Doc in parent
const SbImage &
SoX3DComposedTexture3D::getImage()
{
#ifdef COIN_THREADSAFE
  PRIVATE(this)->mutex.lock();
#endif // COIN_THREADSAFE
  if (!PRIVATE(this)->valid) {
    PRIVATE(this)->valid = TRUE;
    PRIVATE(this)->setImage(this->texture);
  }
#ifdef COIN_THREADSAFE
  PRIVATE(this)->mutex.unlock();
#endif // COIN_THREADSAFE
  return PRIVATE(this)->image;
}

// Doc in parent
void
SoX3DComposedTexture3D::notify(SoNotList * list)
{
  if (list->getLastField() == &this->texture) PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
