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
  \class SoX3DImageCubeMapTexture SoX3DImageCubeMapTexture.h Inventor/X3Dnodes/SoX3DImageCubeMapTexture.h
  \brief The SoX3DImageCubeMapTexture class is the X3D ImageCubeMapTexture node.

  \ingroup coin_X3Dnodes

  A cube map from a DDS file, without compression or with DXT1, DXT3 or DXT5. Such files
  have a coordinate system where the Z axis is towards the front, so their image for
  the positive Z axis is the front. See ISO/IEC 19775-1, 34.4.3.
*/

/*!
  \var SoSFNode SoX3DImageCubeMapTexture::textureProperties
  An SoX3DTextureProperties node, of which the filters are used.
*/

/*!
  \var SoMFString SoX3DImageCubeMapTexture::url
  Where the file is. The first one which can be read is used.
*/

#include <Inventor/X3Dnodes/SoX3DImageCubeMapTexture.h>

#include <string>

#include <Inventor/SbImage.h>
#include <Inventor/errors/SoDebugError.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DUrlP.h"
#include "x3d/SoX3DVolumeFileP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DImageCubeMapTextureP {
public:
  SoX3DImageCubeMapTextureP(void) : loaded(FALSE) { }
  SbImage images[6];
  SbBool loaded; // or tried to
  SoX3DUrl::Directories directories;
#ifdef COIN_THREADSAFE
  SbMutex mutex;
#endif // COIN_THREADSAFE
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DImageCubeMapTexture);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DImageCubeMapTexture::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DImageCubeMapTexture);
}

/*!
  Constructor.
*/
SoX3DImageCubeMapTexture::SoX3DImageCubeMapTexture(void)
{
  PRIVATE(this) = new SoX3DImageCubeMapTextureP;
  PRIVATE(this)->directories = SoX3DUrl::getReadDirectories();
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DImageCubeMapTexture);
  SO_X3D_ADD_FIELDS_ImageCubeMapTexture();
}

/*!
  Destructor.
*/
SoX3DImageCubeMapTexture::~SoX3DImageCubeMapTexture()
{
  delete PRIVATE(this);
}

// Doc in parent
const SbImage *
SoX3DImageCubeMapTexture::getImages(void)
{
#ifdef COIN_THREADSAFE
  PRIVATE(this)->mutex.lock();
#endif // COIN_THREADSAFE
  if (!PRIVATE(this)->loaded) {
    PRIVATE(this)->loaded = TRUE;
    for (int i = 0; i < 6; i++) PRIVATE(this)->images[i] = SbImage();
    SbBool found = FALSE;
    SbBool given = FALSE;
    std::string problem;
    for (int i = 0; i < this->url.getNum() && !found; i++) {
      if (this->url[i].getLength() == 0) continue;
      given = TRUE;
      const SbString filename = SoX3DUrl::findFile(this->url[i], PRIVATE(this)->directories);
      if (filename.getLength() == 0) continue;
      std::string reason;
      // The order in the file is another one.
      static const Side sides[] = { RIGHT, LEFT, TOP, BOTTOM, FRONT, BACK };
      SbImage read[6];
      found = SoX3DVolumeFile::readCube(filename.getString(), read, reason);
      for (int j = 0; found && j < 6; j++) PRIVATE(this)->images[sides[j]] = read[j];
      if (problem.empty()) problem = reason;
    }
    if (given && !found) {
      SoDebugError::postWarning("SoX3DImageCubeMapTexture", "Could not read the image \"%s\"%s%s.", this->url[0].getString(),
                                problem.empty() ? "" : ": ", problem.c_str());
    }
  }
#ifdef COIN_THREADSAFE
  PRIVATE(this)->mutex.unlock();
#endif // COIN_THREADSAFE
  return PRIVATE(this)->images;
}

// Doc in parent
SbBool
SoX3DImageCubeMapTexture::readInstance(SoInput * in, unsigned short flags)
{
  PRIVATE(this)->directories = SoX3DUrl::getInputDirectories();
  return inherited::readInstance(in, flags);
}

// Doc in parent
void
SoX3DImageCubeMapTexture::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->directories = PRIVATE(static_cast<const SoX3DImageCubeMapTexture *>(from))->directories;
  PRIVATE(this)->loaded = FALSE;
}

// Doc in parent
void
SoX3DImageCubeMapTexture::notify(SoNotList * list)
{
  if (list->getLastField() == &this->url) PRIVATE(this)->loaded = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
