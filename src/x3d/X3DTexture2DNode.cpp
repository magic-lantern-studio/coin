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

#include <cstring>

#include <Inventor/SbImage.h>
#include <Inventor/X3Dnodes/SoX3DTextureProperties.h>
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
#include <Inventor/misc/SoGLBigImage.h>
#include <Inventor/misc/SoGLImage.h>

#include "elements/SoTextureScalePolicyElement.h"
#include "glue/glp.h"
#include "rendering/SoGL.h"
#include "x3d/SoX3DMacrosP.h"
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

static SoGLImage::Wrap
get_wrap(const SbString & mode)
{
  if (mode == "CLAMP") return SoGLImage::CLAMP;
  if (mode == "CLAMP_TO_EDGE") return SoGLImage::CLAMP_TO_EDGE;
  if (mode == "CLAMP_TO_BOUNDARY") return SoGLImage::CLAMP_TO_BORDER;
  if (mode != "REPEAT") {
    static SbBool first = TRUE;
    if (first) {
      first = FALSE;
      SoDebugError::postWarning("SoX3DTexture2DNode",
                                "Texture boundary mode \"%s\" is not supported, "
                                "using \"REPEAT\".", mode.getString());
    }
  }
  return SoGLImage::REPEAT;
}

static void
get_wraps(const SoX3DTexture2DNode * node, SoGLImage::Wrap & s, SoGLImage::Wrap & t)
{
  SoNode * properties = node->textureProperties.getValue();
  if (properties && properties->isOfType(SoX3DTextureProperties::getClassTypeId())) {
    s = get_wrap(static_cast<SoX3DTextureProperties *>(properties)->boundaryModeS.getValue());
    t = get_wrap(static_cast<SoX3DTextureProperties *>(properties)->boundaryModeT.getValue());
  }
  else {
    s = node->repeatS.getValue() ? SoGLImage::REPEAT : SoGLImage::CLAMP_TO_EDGE;
    t = node->repeatT.getValue() ? SoGLImage::REPEAT : SoGLImage::CLAMP_TO_EDGE;
  }
}

// Without a properties node, the texture quality in the state decides.
static uint32_t
get_flags(const SoX3DTexture2DNode * node)
{
  SoNode * properties = node->textureProperties.getValue();
  if (!properties || !properties->isOfType(SoX3DTextureProperties::getClassTypeId())) {
    return SoGLImage::USE_QUALITY_VALUE;
  }
  const SoX3DTextureProperties * p = static_cast<SoX3DTextureProperties *>(properties);
  uint32_t flags = 0;

  const SbString & mag = p->magnificationFilter.getValue();
  if (mag != "FASTEST" && mag != "NEAREST_PIXEL") flags |= SoGLImage::LINEAR_MAG_FILTER;

  // SoGLImage uses LINEAR_MIPMAP_FILTER for the filter within a mipmap level
  // and LINEAR_MIN_FILTER for the one between them. Without mipmaps, the latter
  // is for the texture itself.
  const SbString & min = p->minificationFilter.getValue();
  const SbBool nearest =
    min == "FASTEST" || strncmp(min.getString(), "NEAREST_PIXEL", 13) == 0;
  if (!p->generateMipMaps.getValue() || min == "AVG_PIXEL" || min == "NEAREST_PIXEL") {
    flags |= SoGLImage::NO_MIPMAP;
    if (!nearest) flags |= SoGLImage::LINEAR_MIN_FILTER;
  }
  else {
    if (!nearest) flags |= SoGLImage::LINEAR_MIPMAP_FILTER;
    if (min != "FASTEST" && !strstr(min.getString(), "NEAREST_MIPMAP")) {
      flags |= SoGLImage::LINEAR_MIN_FILTER;
    }
  }

  const SbString & compression = p->textureCompression.getValue();
  if (compression == "LOW" || compression == "MEDIUM" || compression == "HIGH") {
    flags |= SoGLImage::COMPRESSED;
  }
  return flags;
}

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

  SoGLImage::Wrap wrap[2];
  SoMultiTextureImageElement::Wrap elementwrap[2];
  get_wraps(this, wrap[0], wrap[1]);
  for (int i = 0; i < 2; i++) {
    elementwrap[i] =
      wrap[i] == SoGLImage::REPEAT ? SoMultiTextureImageElement::REPEAT :
      wrap[i] == SoGLImage::CLAMP_TO_BORDER ? SoMultiTextureImageElement::CLAMP_TO_BORDER :
      SoMultiTextureImageElement::CLAMP;
  }
  SoMultiTextureImageElement::set(state, this, unit, size, numcomponents, bytes,
                                  elementwrap[0], elementwrap[1],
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

      uint32_t flags = get_flags(this);
      if (policy == SoTextureScalePolicyElement::SCALE_DOWN) flags |= SoGLImage::SCALE_DOWN;
      PRIVATE(this)->glimage->setFlags(flags);

      SoGLImage::Wrap wraps, wrapt;
      get_wraps(this, wraps, wrapt);
      PRIVATE(this)->glimage->setData(&image, wraps, wrapt, quality);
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
