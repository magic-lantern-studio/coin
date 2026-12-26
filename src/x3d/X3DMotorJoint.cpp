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
