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
  \class SoX3DDirectionalLight SoX3DDirectionalLight.h Inventor/X3Dnodes/SoX3DDirectionalLight.h
  \brief The SoX3DDirectionalLight class is the X3D DirectionalLight node.

  \ingroup coin_X3Dnodes

  A light with parallel rays, which derives from SoDirectionalLight. See ISO/IEC
  19775-1, 17.4.1.

  In a group which is an SoX3DGroupingNode, the light is for all of the children,
  also those before it. In other groups it is only for the nodes after it, like
  other lights in Coin.
*/

/*!
  \var SoSFNode SoX3DDirectionalLight::metadata
  Information about the node.
*/

/*!
  \var SoSFFloat SoX3DDirectionalLight::ambientIntensity
  How much the light adds to the ambient light, from 0 to 1.
*/

/*!
  \var SoSFBool SoX3DDirectionalLight::global
  Whether the light is for all of the scene, and not only for the group it is
  in. This needs an SoX3DScene.
*/

#include <Inventor/X3Dnodes/SoX3DDirectionalLight.h>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>

#include "x3d/SoX3DLightsP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DDirectionalLight);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DDirectionalLight::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DDirectionalLight);
}

/*!
  Constructor.
*/
SoX3DDirectionalLight::SoX3DDirectionalLight(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DDirectionalLight);
  SO_X3DNODE_ADD_EXPOSED_FIELD(ambientIntensity, (0.0f));
  SO_X3DNODE_ADD_EXPOSED_FIELD(global, (FALSE));
  SO_X3D_ADD_FIELDS_X3DNode();

  // These are the same in SoDirectionalLight.
  this->on.setFieldType(SoField::EXPOSED_FIELD);
  this->intensity.setFieldType(SoField::EXPOSED_FIELD);
  this->color.setFieldType(SoField::EXPOSED_FIELD);
  this->direction.setFieldType(SoField::EXPOSED_FIELD);
}

/*!
  Destructor.
*/
SoX3DDirectionalLight::~SoX3DDirectionalLight()
{
}

// Doc in parent
void
SoX3DDirectionalLight::GLRender(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  if (!this->on.getValue() || SoX3DLights::isAdded(state, this)) return;

  inherited::GLRender(action);
  SoX3DLights::setAmbient(state, this->color.getValue(), this->ambientIntensity.getValue());
}

// Doc in parent
void
SoX3DDirectionalLight::callback(SoCallbackAction * action)
{
  if (this->on.getValue() && !SoX3DLights::isAdded(action->getState(), this)) inherited::callback(action);
}

#endif // HAVE_X3D
