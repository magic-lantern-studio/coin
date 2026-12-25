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
