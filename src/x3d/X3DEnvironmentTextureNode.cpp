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
  \class SoX3DEnvironmentTextureNode SoX3DEnvironmentTextureNode.h Inventor/X3Dnodes/SoX3DEnvironmentTextureNode.h
  \brief The SoX3DEnvironmentTextureNode class is the base class for X3D nodes with a cube map.

  \ingroup coin_X3Dnodes

  The texture has six images, for the sides of a cube. They are upright as seen from its
  center, with the Y axis up. The front is at the negative Z axis, and the right side at the
  positive X axis. The top and the bottom are as in SoX3DBackground.

  The texture coordinates are a direction from the center, and what can be seen there is used.
  They are usually from an SoX3DTextureCoordinateGenerator with the mode
  "CAMERASPACEREFLECTIONVECTOR" or "CAMERASPACENORMAL", which are for the coordinate system
  of the viewer. Shapes without texture coordinates for three dimensions use the position of
  the points in the coordinate system of the shape.

  All of the images must be square and have the same size. If not, there is no texture.

  See ISO/IEC 19775-1, 34.3.1.
*/

/*!
  \var SoSFNode SoX3DEnvironmentTextureNode::metadata
  Information about the node.
*/

#include <Inventor/X3Dnodes/SoX3DEnvironmentTextureNode.h>

#include <Inventor/C/glue/gl.h>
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
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/misc/SoGLImage.h>
#include <Inventor/system/gl.h>

#include "glue/glp.h"
#include "x3d/SoX3DCubeMapImageP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DTextureSettingsP.h"
#include "x3d/SoX3DTextureUnitsP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DEnvironmentTextureNodeP {
public:
  SoX3DEnvironmentTextureNodeP(void) : glimage(NULL), valid(FALSE), warned(FALSE) { }
  SoGLImage * glimage;
  SbBool valid;
  SbBool warned;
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

SO_NODE_ABSTRACT_SOURCE(SoX3DEnvironmentTextureNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DEnvironmentTextureNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DEnvironmentTextureNode);
}

/*!
  Constructor.
*/
SoX3DEnvironmentTextureNode::SoX3DEnvironmentTextureNode(void)
{
  PRIVATE(this) = new SoX3DEnvironmentTextureNodeP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DEnvironmentTextureNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DEnvironmentTextureNode();
}

/*!
  Destructor.
*/
SoX3DEnvironmentTextureNode::~SoX3DEnvironmentTextureNode()
{
  if (PRIVATE(this)->glimage) PRIVATE(this)->glimage->unref(NULL);
  delete PRIVATE(this);
}

/*!
  \fn const SbImage * SoX3DEnvironmentTextureNode::getImages(void)
  Returns the six images, in the order of the enum Side. Some of them can be empty.
*/

/*!
  Returns whether the images can be used. There is a warning if there are images, but they do
  not fit together.
*/
SbBool
SoX3DEnvironmentTextureNode::hasImages(void)
{
  const SbImage * images = this->getImages();
  SbVec2s first(0, 0);
  int num = 0;
  SbBool fits = TRUE;
  for (int i = 0; i < 6; i++) {
    SbVec2s size;
    int numcomponents;
    if (!images[i].getValue(size, numcomponents) || size[0] < 1 || size[1] < 1) continue;
    if (num++ == 0) first = size;
    if (size != first || size[0] != size[1]) fits = FALSE;
  }
  if (num == 6 && fits) return TRUE;
  if (num > 0) {
    PRIVATE(this)->lock();
    const SbBool warned = PRIVATE(this)->warned;
    PRIVATE(this)->warned = TRUE;
    PRIVATE(this)->unlock();
    if (!warned) {
      SoDebugError::postWarning("SoX3DEnvironmentTextureNode", "The texture is not used, as a cube map needs six images. "
                                "They must be square and have the same size.");
    }
  }
  return FALSE;
}

/*!
  Subclasses must call this when getImages() will return other images.
*/
void
SoX3DEnvironmentTextureNode::imagesChanged(void)
{
  PRIVATE(this)->lock();
  PRIVATE(this)->valid = FALSE;
  PRIVATE(this)->warned = FALSE;
  PRIVATE(this)->unlock();
}

// Doc in parent
void
SoX3DEnvironmentTextureNode::doAction(SoAction * action)
{
  SoState * state = action->getState();
  if (!state->isElementEnabled(SoMultiTextureImageElement::getClassStackIndex()) ||
      !state->isElementEnabled(SoMultiTextureEnabledElement::getClassStackIndex())) return;

  const int unit = SoX3DTextureUnits::get(state);
  if (unit == 0 && SoTextureOverrideElement::getImageOverride(state)) return;
  if (!this->hasImages()) {
    SoMultiTextureEnabledElement::set(state, this, unit, FALSE);
    return;
  }
  // The element can only have one of the images.
  SbVec2s size;
  int numcomponents;
  const unsigned char * bytes = this->getImages()[FRONT].getValue(size, numcomponents);
  SoMultiTextureEnabledElement::enableCubeMap(state, this, unit);
  SoMultiTextureImageElement::set(state, this, unit, size, numcomponents, bytes,
                                  SoMultiTextureImageElement::CLAMP, SoMultiTextureImageElement::CLAMP,
                                  SoMultiTextureImageElement::MODULATE, SbColor(1.0f, 1.0f, 1.0f));
}

// Doc in parent
void
SoX3DEnvironmentTextureNode::GLRender(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  const int unit = SoX3DTextureUnits::get(state);
  if (unit == 0 && SoTextureOverrideElement::getImageOverride(state)) return;

  const cc_glglue * glue = cc_glglue_instance(SoGLCacheContextElement::get(state));
  if (unit >= cc_glglue_max_texture_units(glue)) return;

  const float quality = SoTextureQualityElement::get(state);
  SbBool enable = quality > 0.0f && this->hasImages();
  if (enable && !this->canUse(glue)) enable = FALSE;
  SoGLImage * glimage = NULL;

  if (enable) {
    const SbImage * images = this->getImages();
    PRIVATE(this)->lock();
    if (!PRIVATE(this)->valid || !PRIVATE(this)->glimage) {
      if (PRIVATE(this)->glimage) PRIVATE(this)->glimage->unref(state);
      const SoField * properties = this->getField("textureProperties");
      const SoX3DTextureSettings settings(properties ? static_cast<const SoSFNode *>(properties)->getValue() : NULL);
      PRIVATE(this)->glimage = new SoX3DCubeMapImage(images, settings.getFlags());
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
  if (enable) SoGLMultiTextureEnabledElement::enableCubeMap(state, this, unit);
  else SoGLMultiTextureEnabledElement::set(state, this, unit, FALSE);
  if (this->isOverride() && unit == 0) SoTextureOverrideElement::setImageOverride(state, TRUE);
}

// Whether OpenGL can have such a texture with the size of the images.
SbBool
SoX3DEnvironmentTextureNode::canUse(const cc_glglue * glue)
{
  SbVec2s size;
  int numcomponents;
  (void) this->getImages()[FRONT].getValue(size, numcomponents);
  GLint largest = 0;
  if (cc_glglue_glversion_matches_at_least(glue, 1, 3, 0)) glGetIntegerv(GL_MAX_CUBE_MAP_TEXTURE_SIZE, &largest);
  const SbBool power = (size[0] & (size[0] - 1)) == 0;
  if (size[0] <= largest && (power || cc_glglue_glversion_matches_at_least(glue, 2, 0, 0))) return TRUE;
  static SbBool first = TRUE;
  if (first) {
    first = FALSE;
    SoDebugError::postWarning("SoX3DEnvironmentTextureNode", "This version of OpenGL has no cube maps with %d x %d pixels.", size[0], size[1]);
  }
  return FALSE;
}

// Doc in parent
void
SoX3DEnvironmentTextureNode::callback(SoCallbackAction * action)
{
  SoX3DEnvironmentTextureNode::doAction(action);
}

// Doc in parent
void
SoX3DEnvironmentTextureNode::rayPick(SoRayPickAction * action)
{
  SoX3DEnvironmentTextureNode::doAction(action);
}

// Doc in parent
void
SoX3DEnvironmentTextureNode::notify(SoNotList * list)
{
  // Also called when the properties node changes.
  this->imagesChanged();
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
