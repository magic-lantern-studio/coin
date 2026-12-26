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
  \class SoX3DBackground SoX3DBackground.h Inventor/X3Dnodes/SoX3DBackground.h
  \brief The SoX3DBackground class is the X3D Background node.

  \ingroup coin_X3Dnodes

  Sky and ground colors, with six images in front of them which are the sides of a
  cube around the viewer. See ISO/IEC 19775-1, 24.4.1. The files are found and read
  as for SoX3DImageTexture.
*/

/*!
  \var SoMFString SoX3DBackground::backUrl
  Image file for the back side.
*/

/*!
  \var SoMFString SoX3DBackground::bottomUrl
  Image file for the bottom side.
*/

/*!
  \var SoMFString SoX3DBackground::frontUrl
  Image file for the front side.
*/

/*!
  \var SoMFString SoX3DBackground::leftUrl
  Image file for the left side.
*/

/*!
  \var SoMFString SoX3DBackground::rightUrl
  Image file for the right side.
*/

/*!
  \var SoMFString SoX3DBackground::topUrl
  Image file for the top side.
*/

#include <Inventor/X3Dnodes/SoX3DBackground.h>

#include <Inventor/X3Dnodes/SoX3DImageTexture.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/errors/SoDebugError.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DUrlP.h"

class SoX3DBackgroundP {
public:
  SoX3DBackgroundP(void) {
    for (int i = 0; i < 6; i++) {
      this->textures[i] = new SoX3DImageTexture;
      this->textures[i]->ref();
      this->textures[i]->repeatS = FALSE;
      this->textures[i]->repeatT = FALSE;
      this->valid[i] = FALSE;
    }
  }
  ~SoX3DBackgroundP() {
    for (int i = 0; i < 6; i++) this->textures[i]->unref();
  }
  void invalidate(void) {
    for (int i = 0; i < 6; i++) this->valid[i] = FALSE;
  }

  SoX3DImageTexture * textures[6];
  SbBool valid[6]; // whether the textures have the right url
  SoX3DUrl::Directories directories;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DBackground);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DBackground::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DBackground);
}

/*!
  Constructor.
*/
SoX3DBackground::SoX3DBackground(void)
{
  PRIVATE(this) = new SoX3DBackgroundP;
  PRIVATE(this)->directories = SoX3DUrl::getReadDirectories();
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DBackground);
  SO_X3D_ADD_FIELDS_Background();
}

/*!
  Destructor.
*/
SoX3DBackground::~SoX3DBackground()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DBackground::renderImages(SoGLRenderAction * action)
{
  const SoMFString * urls[] = {
    &this->frontUrl, &this->backUrl, &this->leftUrl, &this->rightUrl, &this->topUrl, &this->bottomUrl
  };
  for (int i = 0; i < 6; i++) {
    SoX3DImageTexture * texture = PRIVATE(this)->textures[i];
    if (!PRIVATE(this)->valid[i]) {
      PRIVATE(this)->valid[i] = TRUE;
      // The texture would look for relative names in other directories.
      std::vector<SbString> files;
      for (int j = 0; j < urls[i]->getNum(); j++) {
        const SbString file = SoX3DUrl::findFile((*urls[i])[j], PRIVATE(this)->directories);
        if (file.getLength()) files.push_back(file);
      }
      if (files.empty() && urls[i]->getNum() && (*urls[i])[0].getLength()) {
        SoDebugError::postWarning("SoX3DBackground", "Could not find the image \"%s\".",
                                  (*urls[i])[0].getString());
      }
      texture->url.setNum(int(files.size()));
      if (!files.empty()) texture->url.setValues(0, int(files.size()), &files[0]);
    }
    if (texture->url.getNum() > 0) this->renderSide(action, Side(i), texture);
  }
}

// Doc in parent
SbBool
SoX3DBackground::readInstance(SoInput * in, unsigned short flags)
{
  PRIVATE(this)->directories = SoX3DUrl::getInputDirectories();
  return inherited::readInstance(in, flags);
}

// Doc in parent
void
SoX3DBackground::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->directories = PRIVATE(static_cast<const SoX3DBackground *>(from))->directories;
  PRIVATE(this)->invalidate();
}

// Doc in parent
void
SoX3DBackground::notify(SoNotList * list)
{
  const SoField * field = list->getLastField();
  if (field == &this->frontUrl || field == &this->backUrl || field == &this->leftUrl ||
      field == &this->rightUrl || field == &this->topUrl || field == &this->bottomUrl) {
    PRIVATE(this)->invalidate();
  }
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
