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
