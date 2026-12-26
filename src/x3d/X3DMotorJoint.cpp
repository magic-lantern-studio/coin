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
  \class SoX3DMotorJoint SoX3DMotorJoint.h Inventor/X3Dnodes/SoX3DMotorJoint.h
  \brief The SoX3DMotorJoint class is the X3D MotorJoint node.

  \ingroup coin_X3Dnodes

  Turns two bodies in opposite directions, without connecting them. See ISO/IEC 19775-1, 37.4.9.

  It can be used together with an SoX3DBallJoint for the same bodies.
*/

/*!
  \var SoSFBool SoX3DMotorJoint::autoCalc
  Whether the angles are calculated. All axes with a length are then used.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::axis1Angle
  The angle about the first axis if \a autoCalc is \c FALSE. It is only used for \a motor1Angle.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::axis1Torque
  The torque about the first axis. It turns the first body, and the second one in the opposite direction.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::axis2Angle
  The angle about the second axis if \a autoCalc is \c FALSE. It is only used for \a motor2Angle.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::axis2Torque
  The torque about the second axis. It turns the first body, and the second one in the opposite direction.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::axis3Angle
  The angle about the third axis if \a autoCalc is \c FALSE. It is only used for \a motor3Angle.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::axis3Torque
  The torque about the third axis. It turns the first body, and the second one in the opposite direction.
*/

/*!
  \var SoSFInt32 SoX3DMotorJoint::enabledAxes
  The number of axes which are used if \a autoCalc is \c FALSE, from 0 to 3.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::motor1Angle
  The angle about the first axis.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::motor1AngleRate
  The angular speed about the first axis.
*/

/*!
  \var SoSFVec3f SoX3DMotorJoint::motor1Axis
  The first axis, which moves with neither body. The axis is not used if the length is 0.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::motor2Angle
  The angle about the second axis.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::motor2AngleRate
  The angular speed about the second axis.
*/

/*!
  \var SoSFVec3f SoX3DMotorJoint::motor2Axis
  The second axis, which moves with the first body. The axis is not used if the length is 0.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::motor3Angle
  The angle about the third axis.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::motor3AngleRate
  The angular speed about the third axis.
*/

/*!
  \var SoSFVec3f SoX3DMotorJoint::motor3Axis
  The third axis, which moves with the second body. The axis is not used if the length is 0.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::stop1Bounce
  Not used, as there are no fields for limits.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::stop1ErrorCorrection
  Not used, as there are no fields for limits.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::stop2Bounce
  Not used, as there are no fields for limits.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::stop2ErrorCorrection
  Not used, as there are no fields for limits.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::stop3Bounce
  Not used, as there are no fields for limits.
*/

/*!
  \var SoSFFloat SoX3DMotorJoint::stop3ErrorCorrection
  Not used, as there are no fields for limits.
*/

#include <Inventor/X3Dnodes/SoX3DMotorJoint.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DMotorJoint);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DMotorJoint::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DMotorJoint);
}

/*!
  Constructor.
*/
SoX3DMotorJoint::SoX3DMotorJoint(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DMotorJoint);
  SO_X3D_ADD_FIELDS_MotorJoint();
}

/*!
  Destructor.
*/
SoX3DMotorJoint::~SoX3DMotorJoint()
{
}

#endif // HAVE_X3D
