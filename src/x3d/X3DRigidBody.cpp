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
  \class SoX3DRigidBody SoX3DRigidBody.h Inventor/X3Dnodes/SoX3DRigidBody.h
  \brief The SoX3DRigidBody class is the X3D RigidBody node.

  \ingroup coin_X3Dnodes

  A body which is moved by an SoX3DRigidBodyCollection. See ISO/IEC 19775-1, 37.4.10.
*/

/*!
  \var SoSFNode SoX3DRigidBody::metadata
  Information about the node.
*/

/*!
  \var SoSFFloat SoX3DRigidBody::angularDampingFactor
  The torque against the rotation, for an angular speed of 1. Used if \a autoDamp is \c TRUE.
*/

/*!
  \var SoSFVec3f SoX3DRigidBody::angularVelocity
  The angular velocity. It is updated in each frame, and can be set.
*/

/*!
  \var SoSFBool SoX3DRigidBody::autoDamp
  Whether the damping factors are used.
*/

/*!
  \var SoSFBool SoX3DRigidBody::autoDisable
  Whether the body rests when it is slower than the limits. See \a disableTime.
*/

/*!
  \var SoSFVec3f SoX3DRigidBody::centerOfMass
  The center of mass, relative to \a position.
*/

/*!
  \var SoSFFloat SoX3DRigidBody::disableAngularSpeed
  The limit for the angular speed, or 0 if there is none.
*/

/*!
  \var SoSFFloat SoX3DRigidBody::disableLinearSpeed
  The limit for the speed, or 0 if there is none.
*/

/*!
  \var SoSFFloat SoX3DRigidBody::disableTime
  How long the body must be slower than the limits. A body which rests moves again when another one hits it.
*/

/*!
  \var SoSFBool SoX3DRigidBody::enabled
  Whether this body is part of the simulation. If not, others can still collide with its geometry.
*/

/*!
  \var SoSFVec3f SoX3DRigidBody::finiteRotationAxis
  The axis for \a useFiniteRotation.
*/

/*!
  \var SoSFBool SoX3DRigidBody::fixed
  Whether the body never moves.
*/

/*!
  \var SoMFVec3f SoX3DRigidBody::forces
  Forces on the center of mass, in the coordinate system of the bodies. They are used until they are changed.
*/

/*!
  \var SoMFNode SoX3DRigidBody::geometry
  SoX3DNBodyCollidableNode nodes, which get the place of this body. To put geometry somewhere else on the body, use an
  SoX3DCollidableOffset.
*/

/*!
  \var SoSFMatrix3f SoX3DRigidBody::inertia
  The inertia tensor, for the center of mass. Only used without a \a massDensityModel.
*/

/*!
  \var SoSFFloat SoX3DRigidBody::linearDampingFactor
  The force against the motion, for a speed of 1. Used if \a autoDamp is \c TRUE.
*/

/*!
  \var SoSFVec3f SoX3DRigidBody::linearVelocity
  The velocity of the center of mass. It is updated in each frame, and can be set.
*/

/*!
  \var SoSFFloat SoX3DRigidBody::mass
  The mass, which must be larger than 0.
*/

/*!
  \var SoSFNode SoX3DRigidBody::massDensityModel
  An SoX3DSphere, SoX3DBox or SoX3DCone, from which the inertia tensor is calculated. It is not drawn.
*/

/*!
  \var SoSFRotation SoX3DRigidBody::orientation
  The orientation. It is updated in each frame, and can be set.
*/

/*!
  \var SoSFVec3f SoX3DRigidBody::position
  The place. It is updated in each frame, and can be set.
*/

/*!
  \var SoMFVec3f SoX3DRigidBody::torques
  Torques, in the coordinate system of the bodies. They are used until they are changed.
*/

/*!
  \var SoSFBool SoX3DRigidBody::useFiniteRotation
  Whether a slower but more exact calculation is used for bodies which turn very fast.
*/

/*!
  \var SoSFBool SoX3DRigidBody::useGlobalGravity
  Whether SoX3DRigidBodyCollection::gravity is used.
*/

#include <Inventor/X3Dnodes/SoX3DRigidBody.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DRigidBody);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DRigidBody::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DRigidBody);
}

/*!
  Constructor.
*/
SoX3DRigidBody::SoX3DRigidBody(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DRigidBody);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_RigidBody();
}

/*!
  Destructor.
*/
SoX3DRigidBody::~SoX3DRigidBody()
{
}

#endif // HAVE_X3D
