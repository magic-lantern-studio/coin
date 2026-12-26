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

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMaterialStateP.h"

class SoX3DMaterialP {
public:
  SoX3DMaterialState state;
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
  const SoX3DMaterialState::Fields fields = {
    this->ambientIntensity, this->diffuseColor, this->emissiveColor, this->shininess, this->specularColor, this->transparency
  };
  PRIVATE(this)->state.set(action->getState(), this, fields);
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
