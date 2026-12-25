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
  \class SoX3DTwoSidedMaterial SoX3DTwoSidedMaterial.h Inventor/X3Dnodes/SoX3DTwoSidedMaterial.h
  \brief The SoX3DTwoSidedMaterial class is the X3D TwoSidedMaterial node.

  \ingroup coin_X3Dnodes

  A material with other values for the back of a surface. The back is only visible if the
  \a solid field of the shape is \c FALSE. Such shapes are drawn twice. SoCallbackAction
  only gets the values for the front. See ISO/IEC 19775-1, 12.4.6.
*/

/*!
  \var SoSFNode SoX3DTwoSidedMaterial::metadata
  Information about the node.
*/

/*!
  \var SoSFFloat SoX3DTwoSidedMaterial::ambientIntensity
  Intensity of the ambient light, times the diffuse color.
*/

/*!
  \var SoSFFloat SoX3DTwoSidedMaterial::backAmbientIntensity
  The same for the back, if \a separateBackColor is \c TRUE.
*/

/*!
  \var SoSFColor SoX3DTwoSidedMaterial::diffuseColor
  Color reflected depending on the angle to the light.
*/

/*!
  \var SoSFColor SoX3DTwoSidedMaterial::backDiffuseColor
  The same for the back, if \a separateBackColor is \c TRUE.
*/

/*!
  \var SoSFColor SoX3DTwoSidedMaterial::emissiveColor
  Color emitted by the surface.
*/

/*!
  \var SoSFColor SoX3DTwoSidedMaterial::backEmissiveColor
  The same for the back, if \a separateBackColor is \c TRUE.
*/

/*!
  \var SoSFFloat SoX3DTwoSidedMaterial::shininess
  Higher values give smaller, sharper highlights.
*/

/*!
  \var SoSFFloat SoX3DTwoSidedMaterial::backShininess
  The same for the back, if \a separateBackColor is \c TRUE.
*/

/*!
  \var SoSFColor SoX3DTwoSidedMaterial::specularColor
  Color of the highlights.
*/

/*!
  \var SoSFColor SoX3DTwoSidedMaterial::backSpecularColor
  The same for the back, if \a separateBackColor is \c TRUE.
*/

/*!
  \var SoSFFloat SoX3DTwoSidedMaterial::transparency
  0 is opaque and 1 is fully transparent.
*/

/*!
  \var SoSFFloat SoX3DTwoSidedMaterial::backTransparency
  The same for the back, if \a separateBackColor is \c TRUE.
*/

/*!
  \var SoSFBool SoX3DTwoSidedMaterial::separateBackColor
  Whether the back has other values than the front.
*/

#include <Inventor/X3Dnodes/SoX3DTwoSidedMaterial.h>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMaterialStateP.h"
#include "x3d/SoX3DSidesP.h"

class SoX3DTwoSidedMaterialP {
public:
  SoX3DMaterialState states[2];
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DTwoSidedMaterial);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTwoSidedMaterial::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTwoSidedMaterial);
}

/*!
  Constructor.
*/
SoX3DTwoSidedMaterial::SoX3DTwoSidedMaterial(void)
{
  PRIVATE(this) = new SoX3DTwoSidedMaterialP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTwoSidedMaterial);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_TwoSidedMaterial();
}

/*!
  Destructor.
*/
SoX3DTwoSidedMaterial::~SoX3DTwoSidedMaterial()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DTwoSidedMaterial::doAction(SoAction * action)
{
  const SoX3DMaterialState::Fields front = {
    this->ambientIntensity, this->diffuseColor, this->emissiveColor, this->shininess, this->specularColor, this->transparency
  };
  const SoX3DMaterialState::Fields back = {
    this->backAmbientIntensity, this->backDiffuseColor, this->backEmissiveColor, this->backShininess, this->backSpecularColor, this->backTransparency
  };
  const SbBool transparent = this->separateBackColor.getValue() &&
    (this->transparency.getValue() > 0.0f || this->backTransparency.getValue() > 0.0f);
  // SoX3DShape only asks for the back if it has other values.
  const int side = SoX3DSides::get() == SoX3DSides::BACK ? 1 : 0;
  PRIVATE(this)->states[side].set(action->getState(), this, side ? back : front, transparent);
}

// Doc in parent
void
SoX3DTwoSidedMaterial::callback(SoCallbackAction * action)
{
  SoX3DTwoSidedMaterial::doAction(action);
}

// Doc in parent
void
SoX3DTwoSidedMaterial::GLRender(SoGLRenderAction * action)
{
  SoX3DTwoSidedMaterial::doAction(action);
}

#undef PRIVATE

#endif // HAVE_X3D
