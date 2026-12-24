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
  \class SoX3DSpotLight SoX3DSpotLight.h Inventor/X3Dnodes/SoX3DSpotLight.h
  \brief The SoX3DSpotLight class is the X3D SpotLight node.

  \ingroup coin_X3Dnodes

  A light at a point, in a cone around a direction. See ISO/IEC 19775-1, 17.4.3, and
  SoX3DDirectionalLight for which nodes it is for. It does not derive from
  SoSpotLight, as that has another field for how the light gets weaker.

  The light should get weaker linearly between \a beamWidth and \a cutOffAngle.
  OpenGL uses a power of the cosine of the angle, so it is chosen to have half of
  the light in the middle between them. The light is then also a bit weaker inside
  \a beamWidth, except in the center.
*/

/*!
  \var SoSFNode SoX3DSpotLight::metadata
  Information about the node.
*/

/*!
  \var SoSFFloat SoX3DSpotLight::ambientIntensity
  How much the light adds to the ambient light, from 0 to 1.
*/

/*!
  \var SoSFVec3f SoX3DSpotLight::attenuation
  The constant, linear and quadratic factors for how the light gets weaker with
  the distance.
*/

/*!
  \var SoSFFloat SoX3DSpotLight::beamWidth
  The angle from the direction where the light starts to get weaker, in
  radians.
*/

/*!
  \var SoSFFloat SoX3DSpotLight::cutOffAngle
  The angle from the direction where the light ends, in radians.
*/

/*!
  \var SoSFVec3f SoX3DSpotLight::direction
  The direction of the light.
*/

/*!
  \var SoSFBool SoX3DSpotLight::global
  Whether the light is for all of the scene, and not only for the group it is
  in. This needs an SoX3DScene.
*/

/*!
  \var SoSFVec3f SoX3DSpotLight::location
  The position of the light.
*/

/*!
  \var SoSFFloat SoX3DSpotLight::radius
  The light should end at this distance. This is not used, as OpenGL has no such
  limit.
*/

#include <Inventor/X3Dnodes/SoX3DSpotLight.h>

#include <cmath>

#include <Inventor/SbColor4f.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoGLLightIdElement.h>
#include <Inventor/elements/SoLightElement.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoViewingMatrixElement.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/system/gl.h>

#include "x3d/SoX3DLightsP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DSpotLight);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSpotLight::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSpotLight);
}

/*!
  Constructor.
*/
SoX3DSpotLight::SoX3DSpotLight(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSpotLight);
  SO_X3DNODE_ADD_EXPOSED_FIELD(ambientIntensity, (0.0f));
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_SpotLight();

  // These are in SoLight.
  this->on.setFieldType(SoField::EXPOSED_FIELD);
  this->intensity.setFieldType(SoField::EXPOSED_FIELD);
  this->color.setFieldType(SoField::EXPOSED_FIELD);
}

/*!
  Destructor.
*/
SoX3DSpotLight::~SoX3DSpotLight()
{
}

// Doc in parent
void
SoX3DSpotLight::GLRender(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  if (!this->on.getValue() || SoX3DLights::isAdded(state, this)) return;
  const int index = SoGLLightIdElement::increment(state);
  if (index < 0) return; // too many lights
  SoLightElement::add(state, this, SoModelMatrixElement::get(state) * SoViewingMatrixElement::get(state));

  const GLenum light = GLenum(GL_LIGHT0 + index);
  SbColor4f lightcolor(0.0f, 0.0f, 0.0f, 1.0f);
  lightcolor.setRGB(this->color.getValue() * this->intensity.getValue());
  glLightfv(light, GL_DIFFUSE, lightcolor.getValue());
  glLightfv(light, GL_SPECULAR, lightcolor.getValue());
  SoX3DLights::setAmbient(state, this->color.getValue(), this->ambientIntensity.getValue());
  SoX3DLights::setAttenuation(state, this->attenuation.getValue());

  const SbVec3f & position = this->location.getValue();
  const float values[] = { position[0], position[1], position[2], 1.0f };
  glLightfv(light, GL_POSITION, values);
  glLightfv(light, GL_SPOT_DIRECTION, this->direction.getValue().getValue());

  const float cutoff = SbClamp(this->cutOffAngle.getValue(), 0.0f, float(M_PI) / 2);
  const float beam = SbClamp(this->beamWidth.getValue(), 0.0f, cutoff);
  float exponent = 0.0f;
  if (beam < cutoff) {
    const float middle = std::cos((beam + cutoff) / 2);
    exponent = SbClamp(std::log(0.5f) / std::log(middle), 0.0f, 128.0f);
  }
  glLightf(light, GL_SPOT_EXPONENT, exponent);
  glLightf(light, GL_SPOT_CUTOFF, cutoff * 180.0f / float(M_PI));
}

// Doc in parent
void
SoX3DSpotLight::callback(SoCallbackAction * action)
{
  if (this->on.getValue() && !SoX3DLights::isAdded(action->getState(), this)) inherited::callback(action);
}

#endif // HAVE_X3D
