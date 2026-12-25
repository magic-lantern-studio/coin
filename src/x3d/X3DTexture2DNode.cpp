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
  \class SoX3DTexture2DNode SoX3DTexture2DNode.h Inventor/X3Dnodes/SoX3DTexture2DNode.h
  \brief The SoX3DTexture2DNode class is the base class for X3D 2D textures.

  \ingroup coin_X3Dnodes

  Subclasses supply the image. See ISO/IEC 19775-1, 18.3.2.

  The texture is multiplied with the color of the shape. SoX3DAppearance makes
  sure that textures with colors replace the color of the material.
*/

/*!
  \var SoSFNode SoX3DTexture2DNode::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DTexture2DNode::repeatS
  Whether the texture is repeated in the horizontal direction.
*/

/*!
  \var SoSFBool SoX3DTexture2DNode::repeatT
  Whether the texture is repeated in the vertical direction.
*/

/*!
  \var SoSFNode SoX3DTexture2DNode::textureProperties
  More settings, as an SoX3DTextureProperties node. The \a repeatS and
  \a repeatT fields are not used if it is given.
*/

#include <Inventor/X3Dnodes/SoX3DTexture2DNode.h>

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
#include <Inventor/misc/SoGLBigImage.h>
#include <Inventor/misc/SoGLImage.h>

#include "elements/SoTextureScalePolicyElement.h"
#include "glue/glp.h"
#include "rendering/SoGL.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DTextureSettingsP.h"
#include "x3d/SoX3DTextureUnitsP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DTexture2DNodeP {
public:
  SoX3DTexture2DNodeP(void) : glimage(NULL), valid(FALSE) { }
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

SO_NODE_ABSTRACT_SOURCE(SoX3DTexture2DNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTexture2DNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DTexture2DNode);
}

/*!
  Constructor.
*/
SoX3DTexture2DNode::SoX3DTexture2DNode(void)
{
  PRIVATE(this) = new SoX3DTexture2DNodeP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTexture2DNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DTexture2DNode();
}

/*!
  Destructor.
*/
SoX3DTexture2DNode::~SoX3DTexture2DNode()
{
  if (PRIVATE(this)->glimage) PRIVATE(this)->glimage->unref(NULL);
  delete PRIVATE(this);
}

/*!
  \fn const SbImage & SoX3DTexture2DNode::getImage(void)
  Returns the image, which is empty if there is none.
*/

/*!
  Subclasses must call this when getImage() will return another image.
*/
void
SoX3DTexture2DNode::imageChanged(void)
{
  PRIVATE(this)->lock();
  PRIVATE(this)->valid = FALSE;
  PRIVATE(this)->unlock();
}

// Doc in parent
void
SoX3DTexture2DNode::doAction(SoAction * action)
{
  SoState * state = action->getState();
  if (!state->isElementEnabled(SoMultiTextureImageElement::getClassStackIndex()) ||
      !state->isElementEnabled(SoMultiTextureEnabledElement::getClassStackIndex())) return;

  const int unit = SoX3DTextureUnits::get(state);
  if (unit == 0 && SoTextureOverrideElement::getImageOverride(state)) return;

  SbVec2s size;
  int numcomponents;
  const unsigned char * bytes = this->getImage().getValue(size, numcomponents);
  const SbBool enable = bytes && size[0] > 0 && size[1] > 0;
  SoMultiTextureEnabledElement::set(state, this, unit, enable);
  if (!enable) return;

  const SoX3DTextureSettings settings(this->textureProperties.getValue());
  const SoGLImage::Wrap wraps = settings.getWrap(0, this->repeatS.getValue());
  const SoGLImage::Wrap wrapt = settings.getWrap(1, this->repeatT.getValue());
  SoMultiTextureImageElement::set(state, this, unit, size, numcomponents, bytes,
                                  SoX3DTextureSettings::getElementWrap(wraps),
                                  SoX3DTextureSettings::getElementWrap(wrapt),
                                  SoMultiTextureImageElement::MODULATE,
                                  SbColor(1.0f, 1.0f, 1.0f));
}

// Doc in parent
void
SoX3DTexture2DNode::GLRender(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  const int unit = SoX3DTextureUnits::get(state);
  if (unit == 0 && SoTextureOverrideElement::getImageOverride(state)) return;

  const cc_glglue * glue = cc_glglue_instance(SoGLCacheContextElement::get(state));
  if (unit >= cc_glglue_max_texture_units(glue)) return;

  const float quality = SoTextureQualityElement::get(state);
  const SoTextureScalePolicyElement::Policy policy = SoTextureScalePolicyElement::get(state);
  const SbImage & image = this->getImage();
  const SbBool enable = quality > 0.0f && image.hasData();
  SoGLImage * glimage = NULL;

  if (enable) {
    PRIVATE(this)->lock();
    const SoType type = policy == SoTextureScalePolicyElement::FRACTURE ?
      SoGLBigImage::getClassTypeId() : SoGLImage::getClassTypeId();
    if (!PRIVATE(this)->valid || !PRIVATE(this)->glimage ||
        PRIVATE(this)->glimage->getTypeId() != type) {
      if (PRIVATE(this)->glimage) PRIVATE(this)->glimage->unref(state);
      PRIVATE(this)->glimage = type == SoGLBigImage::getClassTypeId() ?
        new SoGLBigImage : new SoGLImage;

      const SoX3DTextureSettings settings(this->textureProperties.getValue());
      uint32_t flags = settings.getFlags();
      if (policy == SoTextureScalePolicyElement::SCALE_DOWN) flags |= SoGLImage::SCALE_DOWN;
      PRIVATE(this)->glimage->setFlags(flags);

      PRIVATE(this)->glimage->setData(&image, settings.getWrap(0, this->repeatS.getValue()),
                                      settings.getWrap(1, this->repeatT.getValue()), quality);
      PRIVATE(this)->valid = TRUE;

      // Do not cache while creating a texture object.
      SoCacheElement::setInvalid(TRUE);
      if (state->isCacheOpen()) SoCacheElement::invalidate(state);
    }
    glimage = PRIVATE(this)->glimage;
    PRIVATE(this)->unlock();
    if (type == SoGLBigImage::getClassTypeId()) SoCacheElement::invalidate(state);
  }

  SoGLMultiTextureImageElement::set(state, this, unit, glimage,
                                    SoMultiTextureImageElement::MODULATE,
                                    SbColor(1.0f, 1.0f, 1.0f));
  SoGLMultiTextureEnabledElement::set(state, this, unit, enable);
  if (this->isOverride() && unit == 0) SoTextureOverrideElement::setImageOverride(state, TRUE);
}

// Doc in parent
void
SoX3DTexture2DNode::callback(SoCallbackAction * action)
{
  SoX3DTexture2DNode::doAction(action);
}

// Doc in parent
void
SoX3DTexture2DNode::rayPick(SoRayPickAction * action)
{
  SoX3DTexture2DNode::doAction(action);
}

// Doc in parent
void
SoX3DTexture2DNode::notify(SoNotList * list)
{
  // Also called when the properties node changes.
  this->imageChanged();
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
