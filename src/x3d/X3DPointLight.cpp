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
