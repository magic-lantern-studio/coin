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
  SbBool hasalpha = FALSE;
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
    numcomponents = SbMax(numcomponents, components);
    if (components % 2 == 0) hasalpha = TRUE;
    images.push_back(&slice);
  }
  if (numcomponents == 3 && hasalpha) numcomponents = 4;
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
    for (size_t j = 0; j < numpixels; j++, from += components, to += numcomponents) {
      // All of them get as many components as the one with the most.
      const SbBool gray = components < 3, alpha = components % 2 == 0;
      const int numcolors = numcomponents < 3 ? 1 : 3;
      for (int c = 0; c < numcolors; c++) to[c] = from[gray ? 0 : c];
      if (numcomponents % 2 == 0) to[numcomponents - 1] = alpha ? from[components - 1] : 255;
    }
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
