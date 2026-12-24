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

#include <Inventor/SbImage.h>
#include <Inventor/X3Dnodes/SoX3DImageTexture.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoGLLazyElement.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/system/gl.h>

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

// The direction to a side of the cube, and what is right and up in its image.
struct Side {
  SbVec3f direction, right, up;
};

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
  static const Side sides[] = {
    { SbVec3f(0, 0, -1), SbVec3f(1, 0, 0), SbVec3f(0, 1, 0) },
    { SbVec3f(0, 0, 1), SbVec3f(-1, 0, 0), SbVec3f(0, 1, 0) },
    { SbVec3f(-1, 0, 0), SbVec3f(0, 0, -1), SbVec3f(0, 1, 0) },
    { SbVec3f(1, 0, 0), SbVec3f(0, 0, 1), SbVec3f(0, 1, 0) },
    { SbVec3f(0, 1, 0), SbVec3f(1, 0, 0), SbVec3f(0, 0, 1) },
    { SbVec3f(0, -1, 0), SbVec3f(1, 0, 0), SbVec3f(0, 0, -1) }
  };
  SoState * state = action->getState();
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
    if (texture->url.getNum() == 0) continue;
    SbVec2s size;
    int numcomponents;
    if (!texture->getImage().getValue(size, numcomponents)) continue;

    state->push();
    texture->GLRender(action);
    if (numcomponents == 2 || numcomponents == 4) {
      SoLazyElement::enableBlending(state, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }
    else SoLazyElement::disableBlending(state);
    SoGLLazyElement::getInstance(state)->send(state, SoLazyElement::ALL_MASK);

    const Side & side = sides[i];
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    static const float corners[][2] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };
    for (int j = 0; j < 4; j++) {
      const float s = corners[j][0], t = corners[j][1];
      glTexCoord2f(s, t);
      const SbVec3f v = side.direction + side.right * (s * 2.0f - 1.0f) + side.up * (t * 2.0f - 1.0f);
      glVertex3fv(v.getValue());
    }
    glEnd();
    state->pop();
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
