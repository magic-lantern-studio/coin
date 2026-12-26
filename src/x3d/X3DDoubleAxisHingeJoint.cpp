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
