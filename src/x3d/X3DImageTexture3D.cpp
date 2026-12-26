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
  \class SoX3DImageTexture3D SoX3DImageTexture3D.h Inventor/X3Dnodes/SoX3DImageTexture3D.h
  \brief The SoX3DImageTexture3D class is the X3D ImageTexture3D node.

  \ingroup coin_X3Dnodes

  The image is in a file. These formats are supported:

  \li DDS, without compression or with DXT1, DXT3 or DXT5.
  \li DICOM, with one or several frames. They can be compressed by run lengths, but not
  as JPEG images.
  \li NRRD, with the encodings raw, ascii and gzip.
  \li The .vol format described at http://paulbourke.net/dataformats/volumetric/
  \li The formats SoX3DImageTexture has. The depth is 1 then.

  Images have 8 bits for each component. Other values are scaled, so that the smallest
  is 0 and the largest is 255, unless the file has the range to use. See ISO/IEC 19775-1,
  33.4.2.
*/

/*!
  \var SoMFString SoX3DImageTexture3D::url
  The names of the file. The first one which can be read is used.
*/

#include <Inventor/X3Dnodes/SoX3DImageTexture3D.h>

#include <string>

#include <Inventor/SbImage.h>
#include <Inventor/errors/SoDebugError.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DUrlP.h"
#include "x3d/SoX3DVolumeFileP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DImageTexture3DP {
public:
  SoX3DImageTexture3DP(void) : loaded(FALSE) { }
  SbBool readImage(const SbString & filename);
  SbImage image;
  SbBool loaded; // or tried to
  SoX3DUrl::Directories directories;
#ifdef COIN_THREADSAFE
  SbMutex mutex;
#endif // COIN_THREADSAFE
};

// Reads a file with a two-dimensional image.
SbBool
SoX3DImageTexture3DP::readImage(const SbString & filename)
{
  SbImage flat;
  if (!flat.readFile(filename)) return FALSE;
  SbVec3s size;
  int numcomponents;
  const unsigned char * bytes = flat.getValue(size, numcomponents);
  if (!bytes) return FALSE;
  size[2] = 1;
  this->image.setValue(size, numcomponents, bytes);
  return TRUE;
}

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DImageTexture3D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DImageTexture3D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DImageTexture3D);
}

/*!
  Constructor.
*/
SoX3DImageTexture3D::SoX3DImageTexture3D(void)
{
  PRIVATE(this) = new SoX3DImageTexture3DP;
  PRIVATE(this)->directories = SoX3DUrl::getReadDirectories();
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DImageTexture3D);
  SO_X3D_ADD_FIELDS_ImageTexture3D();
}

/*!
  Destructor.
*/
SoX3DImageTexture3D::~SoX3DImageTexture3D()
{
  delete PRIVATE(this);
}

// Doc in parent
const SbImage &
SoX3DImageTexture3D::getImage()
{
#ifdef COIN_THREADSAFE
  PRIVATE(this)->mutex.lock();
#endif // COIN_THREADSAFE
  if (!PRIVATE(this)->loaded) {
    PRIVATE(this)->loaded = TRUE;
    PRIVATE(this)->image.setValue(SbVec3s(0, 0, 0), 0, NULL);
    SbBool found = FALSE;
    SbBool given = FALSE;
    std::string problem;
    for (int i = 0; i < this->url.getNum() && !found; i++) {
      if (this->url[i].getLength() == 0) continue;
      given = TRUE;
      const SbString filename = SoX3DUrl::findFile(this->url[i], PRIVATE(this)->directories);
      if (filename.getLength() == 0) continue;
      std::string reason;
      found = SoX3DVolumeFile::read(filename.getString(), PRIVATE(this)->image, reason);
      if (!found && reason.empty()) found = PRIVATE(this)->readImage(filename);
      if (problem.empty()) problem = reason;
    }
    if (given && !found) {
      SoDebugError::postWarning("SoX3DImageTexture3D", "Could not read the image \"%s\"%s%s.", this->url[0].getString(),
                                problem.empty() ? "" : ": ", problem.c_str());
    }
  }
#ifdef COIN_THREADSAFE
  PRIVATE(this)->mutex.unlock();
#endif // COIN_THREADSAFE
  return PRIVATE(this)->image;
}

// Doc in parent
SbBool
SoX3DImageTexture3D::readInstance(SoInput * in, unsigned short flags)
{
  PRIVATE(this)->directories = SoX3DUrl::getInputDirectories();
  return inherited::readInstance(in, flags);
}

// Doc in parent
void
SoX3DImageTexture3D::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->directories = PRIVATE(static_cast<const SoX3DImageTexture3D *>(from))->directories;
  PRIVATE(this)->loaded = FALSE;
}

// Doc in parent
void
SoX3DImageTexture3D::notify(SoNotList * list)
{
  if (list->getLastField() == &this->url) PRIVATE(this)->loaded = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
