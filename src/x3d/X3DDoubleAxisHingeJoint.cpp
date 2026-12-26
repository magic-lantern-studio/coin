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
  \class SoX3DDoubleAxisHingeJoint SoX3DDoubleAxisHingeJoint.h Inventor/X3Dnodes/SoX3DDoubleAxisHingeJoint.h
  \brief The SoX3DDoubleAxisHingeJoint class is the X3D DoubleAxisHingeJoint node.

  \ingroup coin_X3Dnodes

  Two bodies with a hinge each, like a wheel which can be steered. See ISO/IEC 19775-1, 37.4.8.

  The axes must not be parallel.
*/

/*!
  \var SoSFVec3f SoX3DDoubleAxisHingeJoint::anchorPoint
  The place where the bodies are connected, in the coordinate system of the bodies.
*/

/*!
  \var SoSFVec3f SoX3DDoubleAxisHingeJoint::axis1
  The first axis, which moves with the first body.
*/

/*!
  \var SoSFVec3f SoX3DDoubleAxisHingeJoint::axis2
  The second axis, which moves with the second body.
*/

/*!
  \var SoSFVec3f SoX3DDoubleAxisHingeJoint::body1AnchorPoint
  The place of the anchor on the first body, in the coordinate system of the bodies. If it is not the same as
  \a body2AnchorPoint, the joint is broken.
*/

/*!
  \var SoSFVec3f SoX3DDoubleAxisHingeJoint::body1Axis
  The first axis at the moment.
*/

/*!
  \var SoSFVec3f SoX3DDoubleAxisHingeJoint::body2AnchorPoint
  The place of the anchor on the second body, see \a body1AnchorPoint.
*/

/*!
  \var SoSFVec3f SoX3DDoubleAxisHingeJoint::body2Axis
  The second axis at the moment.
*/

/*!
  \var SoSFFloat SoX3DDoubleAxisHingeJoint::desiredAngularVelocity1
  The speed of a motor for the first axis.
*/

/*!
  \var SoSFFloat SoX3DDoubleAxisHingeJoint::desiredAngularVelocity2
  The speed of a motor for the second axis.
*/

/*!
  \var SoSFFloat SoX3DDoubleAxisHingeJoint::hinge1Angle
  The angle about the first axis.
*/

/*!
  \var SoSFFloat SoX3DDoubleAxisHingeJoint::hinge1AngleRate
  The angular speed about the first axis.
*/

/*!
  \var SoSFFloat SoX3DDoubleAxisHingeJoint::hinge2Angle
  The angle about the second axis.
*/

/*!
  \var SoSFFloat SoX3DDoubleAxisHingeJoint::hinge2AngleRate
  The angular speed about the second axis.
*/

/*!
  \var SoSFFloat SoX3DDoubleAxisHingeJoint::maxAngle1
  The largest angle about the first axis. There is no limit if it is at least pi.
*/

/*!
  \var SoSFFloat SoX3DDoubleAxisHingeJoint::maxTorque1
  The strength of the motor for the first axis.
*/

/*!
  \var SoSFFloat SoX3DDoubleAxisHingeJoint::maxTorque2
  The strength of the motor for the second axis.
*/

/*!
  \var SoSFFloat SoX3DDoubleAxisHingeJoint::minAngle1
  The smallest angle about the first axis. There is no limit if it is at most -pi.
*/

/*!
  \var SoSFFloat SoX3DDoubleAxisHingeJoint::stopBounce1
  How much of the speed is kept when the first axis reaches a limit, from 0 to 1.
*/

/*!
  \var SoSFFloat SoX3DDoubleAxisHingeJoint::stopConstantForceMix1
  How soft the limits of the first axis are.
*/

/*!
  \var SoSFFloat SoX3DDoubleAxisHingeJoint::stopErrorCorrection1
  How much of the error is corrected in one step when the first axis is beyond a limit, from 0 to 1.
*/

/*!
  \var SoSFFloat SoX3DDoubleAxisHingeJoint::suspensionErrorCorrection
  How much of the error of the suspension is corrected in one step, from 0 to 1.
*/

/*!
  \var SoSFFloat SoX3DDoubleAxisHingeJoint::suspensionForce
  How soft the suspension along the first axis is.
*/

#include <Inventor/X3Dnodes/SoX3DDoubleAxisHingeJoint.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DDoubleAxisHingeJoint);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DDoubleAxisHingeJoint::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DDoubleAxisHingeJoint);
}

/*!
  Constructor.
*/
SoX3DDoubleAxisHingeJoint::SoX3DDoubleAxisHingeJoint(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DDoubleAxisHingeJoint);
  SO_X3D_ADD_FIELDS_DoubleAxisHingeJoint();
}

/*!
  Destructor.
*/
SoX3DDoubleAxisHingeJoint::~SoX3DDoubleAxisHingeJoint()
{
}

#endif // HAVE_X3D
