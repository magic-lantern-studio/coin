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
  \class SoX3DPointLight SoX3DPointLight.h Inventor/X3Dnodes/SoX3DPointLight.h
  \brief The SoX3DPointLight class is the X3D PointLight node.

  \ingroup coin_X3Dnodes

  A light at a point, which derives from SoPointLight. See ISO/IEC 19775-1, 17.4.2,
  and SoX3DDirectionalLight for which nodes it is for.
*/

/*!
  \var SoSFNode SoX3DPointLight::metadata
  Information about the node.
*/

/*!
  \var SoSFFloat SoX3DPointLight::ambientIntensity
  How much the light adds to the ambient light, from 0 to 1.
*/

/*!
  \var SoSFVec3f SoX3DPointLight::attenuation
  The constant, linear and quadratic factors for how the light gets weaker with
  the distance.
*/

/*!
  \var SoSFBool SoX3DPointLight::global
  Whether the light is for all of the scene, and not only for the group it is
  in. This needs an SoX3DScene.
*/

/*!
  \var SoSFFloat SoX3DPointLight::radius
  The light should end at this distance. This is not used, as OpenGL has no such
  limit.
*/

#include <Inventor/X3Dnodes/SoX3DPointLight.h>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>

#include "x3d/SoX3DLightsP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DPointLight);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DPointLight::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DPointLight);
}

/*!
  Constructor.
*/
SoX3DPointLight::SoX3DPointLight(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DPointLight);
  SO_X3DNODE_ADD_EXPOSED_FIELD(ambientIntensity, (0.0f));
  SO_X3DNODE_ADD_EXPOSED_FIELD(attenuation, (SbVec3f(1.0f, 0.0f, 0.0f)));
  SO_X3DNODE_ADD_EXPOSED_FIELD(global, (TRUE));
  SO_X3DNODE_ADD_EXPOSED_FIELD(radius, (100.0f));
  SO_X3D_ADD_FIELDS_X3DNode();

  // These are in SoPointLight.
  this->on.setFieldType(SoField::EXPOSED_FIELD);
  this->intensity.setFieldType(SoField::EXPOSED_FIELD);
  this->color.setFieldType(SoField::EXPOSED_FIELD);
  this->location.setFieldType(SoField::EXPOSED_FIELD);
  this->location.setValue(0.0f, 0.0f, 0.0f);
  this->location.setDefault(TRUE);
}

/*!
  Destructor.
*/
SoX3DPointLight::~SoX3DPointLight()
{
}

// Doc in parent
void
SoX3DPointLight::GLRender(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  if (!this->on.getValue() || SoX3DLights::isAdded(state, this)) return;
  inherited::GLRender(action);
  SoX3DLights::setAmbient(state, this->color.getValue(), this->ambientIntensity.getValue());
  SoX3DLights::setAttenuation(state, this->attenuation.getValue());
}

// Doc in parent
void
SoX3DPointLight::callback(SoCallbackAction * action)
{
  if (this->on.getValue() && !SoX3DLights::isAdded(action->getState(), this)) inherited::callback(action);
}

#endif // HAVE_X3D
