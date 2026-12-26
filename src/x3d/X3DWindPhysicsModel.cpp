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
  \class SoX3DWindPhysicsModel SoX3DWindPhysicsModel.h Inventor/X3Dnodes/SoX3DWindPhysicsModel.h
  \brief The SoX3DWindPhysicsModel class is the X3D WindPhysicsModel node.

  \ingroup coin_X3Dnodes

  Wind which moves particles. See ISO/IEC 19775-1, 40.4.10.

  The force is 0.64615 times the square of the speed, times the \a surfaceArea of a particle. This is the formula
  in the standard, with a logarithm to the base 10. There is no effect if the \a mass or the area of the particles is 0.
*/

/*!
  \var SoSFVec3f SoX3DWindPhysicsModel::direction
  Where the wind goes. There is none if the length is 0.
*/

/*!
  \var SoSFFloat SoX3DWindPhysicsModel::gustiness
  How much the speed varies, as a proportion of it. It changes with each frame, for all particles.
*/

/*!
  \var SoSFFloat SoX3DWindPhysicsModel::speed
  The speed of the wind.
*/

/*!
  \var SoSFFloat SoX3DWindPhysicsModel::turbulence
  How much the direction varies for each particle, from 0 to 1. With 1, it can be any direction.
*/

#include <Inventor/X3Dnodes/SoX3DWindPhysicsModel.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DParticlesP.h"

SO_NODE_SOURCE(SoX3DWindPhysicsModel);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DWindPhysicsModel::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DWindPhysicsModel);
}

/*!
  Constructor.
*/
SoX3DWindPhysicsModel::SoX3DWindPhysicsModel(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DWindPhysicsModel);
  SO_X3D_ADD_FIELDS_WindPhysicsModel();
}

/*!
  Destructor.
*/
SoX3DWindPhysicsModel::~SoX3DWindPhysicsModel()
{
}

// Doc in parent
void
SoX3DWindPhysicsModel::addForces(SoX3DParticleForces & forces, const float area, SoX3DRandom & random)
{
  const float now = random.vary(SbMax(this->speed.getValue(), 0.0f), SbMax(this->gustiness.getValue(), 0.0f));
  const float strength = 0.64615f * now * now * area;
  if (strength > 0.0f) forces.addWind(this->direction.getValue(), strength, this->turbulence.getValue());
}

#endif // HAVE_X3D
