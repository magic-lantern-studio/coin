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
  \class SoX3DTexture3DNode SoX3DTexture3DNode.h Inventor/X3Dnodes/SoX3DTexture3DNode.h
  \brief The SoX3DTexture3DNode class is the base class for X3D nodes with a three-dimensional texture.

  \ingroup coin_X3Dnodes

  The texture is three-dimensional, and what the texture coordinates of a surface are
  in it is what can be seen. Primitives, and other shapes without texture coordinates
  for all three dimensions, get them from their bounding box: the first one is from the
  left to the right, the second from the bottom to the top, and the third from the front
  to the back.

  OpenGL needs sizes which are powers of two here, so images with others are scaled.

  See ISO/IEC 19775-1, 33.2.
*/

/*!
  \var SoSFNode SoX3DTexture3DNode::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DTexture3DNode::repeatR
  Whether the texture is repeated along the third axis.
*/

/*!
  \var SoSFBool SoX3DTexture3DNode::repeatS
  Whether the texture is repeated along the first axis.
*/

/*!
  \var SoSFBool SoX3DTexture3DNode::repeatT
  Whether the texture is repeated along the second axis.
*/

/*!
  \var SoSFNode SoX3DTexture3DNode::textureProperties
  An SoX3DTextureProperties node, which is used instead of the \a repeatS, \a repeatT
  and \a repeatR fields.
*/

#include <Inventor/X3Dnodes/SoX3DTexture3DNode.h>

#include <Inventor/SbImage.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/elements/SoCacheElement.h>
#include <Inventor/elements/SoGLCacheContextElement.h>
#include <Inventor/elements/SoGLMultiTextureEnabledElement.h>
#include <Inventor/elements/SoGLMultiTextureImageElement.h>
#include <Inventor/elements/SoTextureOverrideElement.h>
#include <Inventor/elements/SoTextureQualityElement.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/misc/SoGLDriverDatabase.h>
#include <Inventor/misc/SoGLImage.h>

#include "glue/glp.h"
#include "rendering/SoGL.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DTextureSettingsP.h"
#include "x3d/SoX3DTextureUnitsP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DTexture3DNodeP {
public:
  SoX3DTexture3DNodeP(void) : glimage(NULL), valid(FALSE) { }
  SoGLImage * glimage;
  SbBool valid;
#ifdef COIN_THREADSAFE
  SbMutex mutex;
  void lock(void) { this->mutex.lock(); }
  void unlock(void) { this->mutex.unlock(); }
#else // !COIN_THREADSAFE
  void lock(void) { }
  void unlock(void) { }
#endif // !COIN_THREADSAFE
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_ABSTRACT_SOURCE(SoX3DTexture3DNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTexture3DNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DTexture3DNode);
}

/*!
  Constructor.
*/
SoX3DTexture3DNode::SoX3DTexture3DNode(void)
{
  PRIVATE(this) = new SoX3DTexture3DNodeP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTexture3DNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DTexture3DNode();
}

/*!
  Destructor.
*/
SoX3DTexture3DNode::~SoX3DTexture3DNode()
{
  if (PRIVATE(this)->glimage) PRIVATE(this)->glimage->unref(NULL);
  delete PRIVATE(this);
}

/*!
  \fn const SbImage & SoX3DTexture3DNode::getImage(void)
  Returns the image, which is empty if there is none. Otherwise it has three
  dimensions, also if the depth is 1.
*/

/*!
  Subclasses must call this when getImage() will return another image.
*/
void
SoX3DTexture3DNode::imageChanged(void)
{
  PRIVATE(this)->lock();
  PRIVATE(this)->valid = FALSE;
  PRIVATE(this)->unlock();
}

// Doc in parent
void
SoX3DTexture3DNode::doAction(SoAction * action)
{
  SoState * state = action->getState();
  if (!state->isElementEnabled(SoMultiTextureImageElement::getClassStackIndex()) ||
      !state->isElementEnabled(SoMultiTextureEnabledElement::getClassStackIndex())) return;

  const int unit = SoX3DTextureUnits::get(state);
  if (unit == 0 && SoTextureOverrideElement::getImageOverride(state)) return;

  SbVec3s size;
  int numcomponents;
  const unsigned char * bytes = this->getImage().getValue(size, numcomponents);
  if (!bytes || size[0] < 1 || size[1] < 1 || size[2] < 1) {
    SoMultiTextureEnabledElement::set(state, this, unit, FALSE);
    return;
  }
  SoMultiTextureEnabledElement::enableTexture3(state, this, unit);

  const SoX3DTextureSettings settings(this->textureProperties.getValue());
  const SoGLImage::Wrap wraps = settings.getWrap(0, this->repeatS.getValue());
  const SoGLImage::Wrap wrapt = settings.getWrap(1, this->repeatT.getValue());
  const SoGLImage::Wrap wrapr = settings.getWrap(2, this->repeatR.getValue());
  SoMultiTextureImageElement::set(state, this, unit, size, numcomponents, bytes,
                                  SoX3DTextureSettings::getElementWrap(wraps),
                                  SoX3DTextureSettings::getElementWrap(wrapt),
                                  SoX3DTextureSettings::getElementWrap(wrapr),
                                  SoMultiTextureImageElement::MODULATE,
                                  SbColor(1.0f, 1.0f, 1.0f));
}

// Doc in parent
void
SoX3DTexture3DNode::GLRender(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  const int unit = SoX3DTextureUnits::get(state);
  if (unit == 0 && SoTextureOverrideElement::getImageOverride(state)) return;

  const cc_glglue * glue = cc_glglue_instance(SoGLCacheContextElement::get(state));
  if (unit >= cc_glglue_max_texture_units(glue)) return;

  const float quality = SoTextureQualityElement::get(state);
  const SbImage & image = this->getImage();
  if (!SoGLDriverDatabase::isSupported(glue, SO_GL_3D_TEXTURES)) {
    static SbBool first = TRUE;
    if (first) {
      first = FALSE;
      SoDebugError::postWarning("SoX3DTexture3DNode", "This version of OpenGL has no 3D textures.");
    }
    return;
  }
  const SbBool enable = quality > 0.0f && image.hasData();
  SoGLImage * glimage = NULL;

  if (enable) {
    PRIVATE(this)->lock();
    if (!PRIVATE(this)->valid || !PRIVATE(this)->glimage) {
      if (PRIVATE(this)->glimage) PRIVATE(this)->glimage->unref(state);
      PRIVATE(this)->glimage = new SoGLImage;

      const SoX3DTextureSettings settings(this->textureProperties.getValue());
      PRIVATE(this)->glimage->setFlags(settings.getFlags());
      PRIVATE(this)->glimage->setData(&image, settings.getWrap(0, this->repeatS.getValue()),
                                      settings.getWrap(1, this->repeatT.getValue()),
                                      settings.getWrap(2, this->repeatR.getValue()), quality);
      PRIVATE(this)->valid = TRUE;

      // Do not cache while creating a texture object.
      SoCacheElement::setInvalid(TRUE);
      if (state->isCacheOpen()) SoCacheElement::invalidate(state);
    }
    glimage = PRIVATE(this)->glimage;
    PRIVATE(this)->unlock();
  }

  SoGLMultiTextureImageElement::set(state, this, unit, glimage,
                                    SoMultiTextureImageElement::MODULATE,
                                    SbColor(1.0f, 1.0f, 1.0f));
  if (enable) SoGLMultiTextureEnabledElement::enableTexture3(state, this, unit);
  else SoGLMultiTextureEnabledElement::set(state, this, unit, FALSE);
  if (this->isOverride() && unit == 0) SoTextureOverrideElement::setImageOverride(state, TRUE);
}

// Doc in parent
void
SoX3DTexture3DNode::callback(SoCallbackAction * action)
{
  SoX3DTexture3DNode::doAction(action);
}

// Doc in parent
void
SoX3DTexture3DNode::rayPick(SoRayPickAction * action)
{
  SoX3DTexture3DNode::doAction(action);
}

// Doc in parent
void
SoX3DTexture3DNode::notify(SoNotList * list)
{
  // Also called when the properties node changes.
  this->imageChanged();
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
