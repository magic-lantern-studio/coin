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
  \class SoX3DImageTexture SoX3DImageTexture.h Inventor/X3Dnodes/SoX3DImageTexture.h
  \brief The SoX3DImageTexture class is the X3D ImageTexture node.

  \ingroup coin_X3Dnodes

  A texture with the image in a file. See ISO/IEC 19775-1, 18.4.1.

  The file is read when it is first needed. Relative names are looked for in the
  directories which SoInput used when the node was read, or else those it uses
  now. Only local files can be read. The image formats are those of SbImage.
*/

/*!
  \var SoMFString SoX3DImageTexture::url
  The image file. If there are several, the first which can be read is used.
*/

#include <Inventor/X3Dnodes/SoX3DImageTexture.h>

#include <Inventor/SbImage.h>
#include <Inventor/errors/SoDebugError.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DUrlP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DImageTextureP {
public:
  SoX3DImageTextureP(void) : loaded(FALSE) { }
  SbImage image;
  SbBool loaded; // or tried to
  SoX3DUrl::Directories directories;
#ifdef COIN_THREADSAFE
  SbMutex mutex;
#endif // COIN_THREADSAFE
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DImageTexture);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DImageTexture::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DImageTexture);
}

/*!
  Constructor.
*/
SoX3DImageTexture::SoX3DImageTexture(void)
{
  PRIVATE(this) = new SoX3DImageTextureP;
  PRIVATE(this)->directories = SoX3DUrl::getReadDirectories();
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DImageTexture);
  SO_X3D_ADD_FIELDS_ImageTexture();
}

/*!
  Destructor.
*/
SoX3DImageTexture::~SoX3DImageTexture()
{
  delete PRIVATE(this);
}

// Doc in parent
const SbImage &
SoX3DImageTexture::getImage()
{
#ifdef COIN_THREADSAFE
  PRIVATE(this)->mutex.lock();
#endif // COIN_THREADSAFE
  if (!PRIVATE(this)->loaded) {
    PRIVATE(this)->loaded = TRUE;
    PRIVATE(this)->image.setValue(SbVec2s(0, 0), 0, NULL);
    SbBool found = FALSE;
    SbBool given = FALSE;
    for (int i = 0; i < this->url.getNum() && !found; i++) {
      if (this->url[i].getLength() == 0) continue;
      given = TRUE;
      const SbString filename = SoX3DUrl::findFile(this->url[i], PRIVATE(this)->directories);
      found = filename.getLength() > 0 && PRIVATE(this)->image.readFile(filename);
    }
    if (given && !found) {
      SoDebugError::postWarning("SoX3DImageTexture", "Could not read the image \"%s\".",
                                this->url[0].getString());
    }
  }
#ifdef COIN_THREADSAFE
  PRIVATE(this)->mutex.unlock();
#endif // COIN_THREADSAFE
  return PRIVATE(this)->image;
}

// Doc in parent
SbBool
SoX3DImageTexture::readInstance(SoInput * in, unsigned short flags)
{
  PRIVATE(this)->directories = SoX3DUrl::getInputDirectories();
  return inherited::readInstance(in, flags);
}

// Doc in parent
void
SoX3DImageTexture::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->directories = PRIVATE(static_cast<const SoX3DImageTexture *>(from))->directories;
  PRIVATE(this)->loaded = FALSE;
}

// Doc in parent
void
SoX3DImageTexture::notify(SoNotList * list)
{
  if (list->getLastField() == &this->url) PRIVATE(this)->loaded = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
