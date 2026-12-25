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
  \class SoX3DPixelTexture3D SoX3DPixelTexture3D.h Inventor/X3Dnodes/SoX3DPixelTexture3D.h
  \brief The SoX3DPixelTexture3D class is the X3D PixelTexture3D node.

  \ingroup coin_X3Dnodes

  The pixels are in the file. The first four numbers of the image are the number of
  components, the width, the height and the depth, and the rest are the pixels, as in an
  SFImage. The first row is at the bottom, and the first image at depth 0. See ISO/IEC
  19775-1, 33.4.3.
*/

/*!
  \var SoMFInt32 SoX3DPixelTexture3D::image
  The image, see above. It is not used if there are not enough pixels.
*/

#include <Inventor/X3Dnodes/SoX3DPixelTexture3D.h>

#include <climits>
#include <vector>

#include <Inventor/SbImage.h>
#include <Inventor/errors/SoDebugError.h>

#include "x3d/SoX3DMacrosP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DPixelTexture3DP {
public:
  SoX3DPixelTexture3DP(void) : valid(FALSE) { }
  void setImage(const SoMFInt32 & field);
  SbImage image;
  SbBool valid;
#ifdef COIN_THREADSAFE
  SbMutex mutex;
#endif // COIN_THREADSAFE
};

// Leaves the image empty if the field has no valid one.
void
SoX3DPixelTexture3DP::setImage(const SoMFInt32 & field)
{
  this->image.setValue(SbVec3s(0, 0, 0), 0, NULL);
  const int32_t * values = field.getValues(0);
  const int num = field.getNum();
  if (num < 4 || values[0] == 0 || values[1] == 0 || values[2] == 0 || values[3] == 0) return;
  double size = 1.0;
  SbBool valid = values[0] >= 1 && values[0] <= 4;
  for (int i = 1; i < 4; i++) {
    if (values[i] < 0 || values[i] > SHRT_MAX) valid = FALSE;
    size *= values[i];
  }
  if (!valid || size > double(num - 4) || size * values[0] > double(INT_MAX)) {
    SoDebugError::postWarning("SoX3DPixelTexture3D", "The image has %d values, which is not right for %d components and "
                              "the size %d x %d x %d.", num, values[0], values[1], values[2], values[3]);
    return;
  }
  const int components = values[0];
  std::vector<unsigned char> bytes(size_t(size) * size_t(components));
  for (size_t i = 0; i < size_t(size); i++) {
    const uint32_t pixel = uint32_t(values[4 + i]);
    for (int c = 0; c < components; c++) {
      bytes[i * size_t(components) + size_t(c)] = static_cast<unsigned char>((pixel >> (8 * (components - 1 - c))) & 255);
    }
  }
  this->image.setValue(SbVec3s(short(values[1]), short(values[2]), short(values[3])), components, &bytes[0]);
}

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DPixelTexture3D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DPixelTexture3D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DPixelTexture3D);
}

/*!
  Constructor.
*/
SoX3DPixelTexture3D::SoX3DPixelTexture3D(void)
{
  PRIVATE(this) = new SoX3DPixelTexture3DP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DPixelTexture3D);
  SO_X3D_ADD_FIELDS_PixelTexture3D();
}

/*!
  Destructor.
*/
SoX3DPixelTexture3D::~SoX3DPixelTexture3D()
{
  delete PRIVATE(this);
}

// Doc in parent
const SbImage &
SoX3DPixelTexture3D::getImage()
{
#ifdef COIN_THREADSAFE
  PRIVATE(this)->mutex.lock();
#endif // COIN_THREADSAFE
  if (!PRIVATE(this)->valid) {
    PRIVATE(this)->valid = TRUE;
    PRIVATE(this)->setImage(this->image);
  }
#ifdef COIN_THREADSAFE
  PRIVATE(this)->mutex.unlock();
#endif // COIN_THREADSAFE
  return PRIVATE(this)->image;
}

// Doc in parent
void
SoX3DPixelTexture3D::notify(SoNotList * list)
{
  if (list->getLastField() == &this->image) PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
