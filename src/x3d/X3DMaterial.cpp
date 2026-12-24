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
  \class SoX3DMaterial SoX3DMaterial.h Inventor/X3Dnodes/SoX3DMaterial.h
  \brief The SoX3DMaterial class is the X3D Material node.

  \ingroup coin_X3Dnodes

  It specifies surface properties used in the lighting equations. All values
  are in the range [0, 1]. See ISO/IEC 19775-1, 12.4.4.
*/

/*!
  \var SoSFNode SoX3DMaterial::metadata
  Information about the node.
*/

/*!
  \var SoSFFloat SoX3DMaterial::ambientIntensity
  The ambient color is this value times \a diffuseColor. Default value is 0.2.
*/

/*!
  \var SoSFColor SoX3DMaterial::diffuseColor
  Color reflected depending on the angle to the light. Default value is
  (0.8, 0.8, 0.8).
*/

/*!
  \var SoSFColor SoX3DMaterial::emissiveColor
  Color emitted by the surface. Default value is (0, 0, 0).
*/

/*!
  \var SoSFFloat SoX3DMaterial::shininess
  Higher values give smaller, sharper highlights. Default value is 0.2.
*/

/*!
  \var SoSFColor SoX3DMaterial::specularColor
  Color of the highlights. Default value is (0, 0, 0).
*/

/*!
  \var SoSFFloat SoX3DMaterial::transparency
  0, the default value, is opaque and 1 is fully transparent.
*/

#include <Inventor/X3Dnodes/SoX3DMaterial.h>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoLazyElement.h>
#include <Inventor/elements/SoOverrideElement.h>
#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbStorage.h>
#endif // COIN_THREADSAFE

#include "x3d/SoX3DMacrosP.h"

// SoLazyElement keeps pointers to the color packer and the transparency, so
// they must live as long as the node.
class SoX3DMaterialP {
public:
#ifdef COIN_THREADSAFE
  SoX3DMaterialP(void)
    : transparency(0.0f), storage(sizeof(SoColorPacker *), construct, destruct) { }
  SoColorPacker * getColorPacker(void) {
    return *static_cast<SoColorPacker **>(this->storage.get());
  }
#else // !COIN_THREADSAFE
  SoX3DMaterialP(void) : transparency(0.0f) { }
  SoColorPacker * getColorPacker(void) { return &this->colorpacker; }
#endif // !COIN_THREADSAFE

  float transparency;

private:
#ifdef COIN_THREADSAFE
  static void construct(void * data) {
    *static_cast<SoColorPacker **>(data) = new SoColorPacker;
  }
  static void destruct(void * data) {
    delete *static_cast<SoColorPacker **>(data);
  }
  SbStorage storage;
#else // !COIN_THREADSAFE
  SoColorPacker colorpacker;
#endif // !COIN_THREADSAFE
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DMaterial);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DMaterial::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DMaterial);
}

/*!
  Constructor.
*/
SoX3DMaterial::SoX3DMaterial(void)
{
  PRIVATE(this) = new SoX3DMaterialP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DMaterial);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_Material();
}

/*!
  Destructor.
*/
SoX3DMaterial::~SoX3DMaterial()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DMaterial::doAction(SoAction * action)
{
  SoState * state = action->getState();
  const uint32_t overridden = SoOverrideElement::getFlags(state);
  const SbBool override = this->isOverride();
  uint32_t mask = 0;

  // The flags for diffuse color and transparency are the same bit, so test
  // all of them before setting any.
#define USE_MATERIAL_PART(_field_, _flag_, _mask_, _setoverride_) \
  if (!this->_field_.isIgnored() && !(overridden & SoOverrideElement::_flag_)) { \
    mask |= SoLazyElement::_mask_; \
    if (override) SoOverrideElement::_setoverride_(state, this, TRUE); \
  }
  USE_MATERIAL_PART(diffuseColor, AMBIENT_COLOR, AMBIENT_MASK, setAmbientColorOverride)
  USE_MATERIAL_PART(diffuseColor, DIFFUSE_COLOR, DIFFUSE_MASK, setDiffuseColorOverride)
  USE_MATERIAL_PART(emissiveColor, EMISSIVE_COLOR, EMISSIVE_MASK, setEmissiveColorOverride)
  USE_MATERIAL_PART(specularColor, SPECULAR_COLOR, SPECULAR_MASK, setSpecularColorOverride)
  USE_MATERIAL_PART(shininess, SHININESS, SHININESS_MASK, setShininessOverride)
  USE_MATERIAL_PART(transparency, TRANSPARENCY, TRANSPARENCY_MASK, setTransparencyOverride)
#undef USE_MATERIAL_PART

  if (!mask) return;

  PRIVATE(this)->transparency = SbClamp(this->transparency.getValue(), 0.0f, 1.0f);
  SbColor ambient = this->diffuseColor.getValue();
  if (!this->ambientIntensity.isIgnored()) ambient *= this->ambientIntensity.getValue();

  SoLazyElement::setMaterials(state, this, mask,
                              PRIVATE(this)->getColorPacker(),
                              &this->diffuseColor.getValue(), 1,
                              &PRIVATE(this)->transparency, 1,
                              ambient,
                              this->emissiveColor.getValue(),
                              this->specularColor.getValue(),
                              SbClamp(this->shininess.getValue(), 0.0f, 1.0f),
                              PRIVATE(this)->transparency > 0.0f);
}

// Doc in parent
void
SoX3DMaterial::callback(SoCallbackAction * action)
{
  SoX3DMaterial::doAction(action);
}

// Doc in parent
void
SoX3DMaterial::GLRender(SoGLRenderAction * action)
{
  SoX3DMaterial::doAction(action);
}

#undef PRIVATE

#endif // HAVE_X3D
