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
  \class SoX3DForcePhysicsModel SoX3DForcePhysicsModel.h Inventor/X3Dnodes/SoX3DForcePhysicsModel.h
  \brief The SoX3DForcePhysicsModel class is the X3D ForcePhysicsModel node.

  \ingroup coin_X3Dnodes

  A force on each particle, for example gravity. The acceleration is the force divided by the mass of a particle, and there is
  none if that is 0. See ISO/IEC 19775-1, 40.4.4.
*/

/*!
  \var SoSFVec3f SoX3DForcePhysicsModel::force
  The force and its direction.
*/

#include <Inventor/X3Dnodes/SoX3DForcePhysicsModel.h>

#include "coindefs.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DParticlesP.h"

SO_NODE_SOURCE(SoX3DForcePhysicsModel);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DForcePhysicsModel::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DForcePhysicsModel);
}

/*!
  Constructor.
*/
SoX3DForcePhysicsModel::SoX3DForcePhysicsModel(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DForcePhysicsModel);
  SO_X3D_ADD_FIELDS_ForcePhysicsModel();
}

/*!
  Destructor.
*/
SoX3DForcePhysicsModel::~SoX3DForcePhysicsModel()
{
}

// Doc in parent
void
SoX3DForcePhysicsModel::addForces(SoX3DParticleForces & forces, const float COIN_UNUSED_ARG(area), SoX3DRandom & COIN_UNUSED_ARG(random))
{
  forces.addForce(this->force.getValue());
}

#endif // HAVE_X3D
