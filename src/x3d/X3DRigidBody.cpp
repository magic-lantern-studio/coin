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
