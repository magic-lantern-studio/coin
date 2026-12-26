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
  \class SoX3DSingleAxisHingeJoint SoX3DSingleAxisHingeJoint.h Inventor/X3Dnodes/SoX3DSingleAxisHingeJoint.h
  \brief The SoX3DSingleAxisHingeJoint class is the X3D SingleAxisHingeJoint node.

  \ingroup coin_X3Dnodes

  Two bodies with a common axis, like a door. See ISO/IEC 19775-1, 37.4.12.
*/

/*!
  \var SoSFVec3f SoX3DSingleAxisHingeJoint::anchorPoint
  The place where the bodies are connected, in the coordinate system of the bodies.
*/

/*!
  \var SoSFFloat SoX3DSingleAxisHingeJoint::angle
  The angle of the first body relative to the second one.
*/

/*!
  \var SoSFFloat SoX3DSingleAxisHingeJoint::angleRate
  The angular speed of the first body relative to the second one.
*/

/*!
  \var SoSFVec3f SoX3DSingleAxisHingeJoint::axis
  The axis, in the coordinate system of the bodies.
*/

/*!
  \var SoSFVec3f SoX3DSingleAxisHingeJoint::body1AnchorPoint
  The place of the anchor on the first body, in the coordinate system of the bodies. If it is not the same as
  \a body2AnchorPoint, the joint is broken.
*/

/*!
  \var SoSFVec3f SoX3DSingleAxisHingeJoint::body2AnchorPoint
  The place of the anchor on the second body, see \a body1AnchorPoint.
*/

/*!
  \var SoSFFloat SoX3DSingleAxisHingeJoint::maxAngle
  The largest angle. There is no limit if it is at least pi.
*/

/*!
  \var SoSFFloat SoX3DSingleAxisHingeJoint::minAngle
  The smallest angle. There is no limit if it is at most -pi.
*/

/*!
  \var SoSFFloat SoX3DSingleAxisHingeJoint::stopBounce
  How much of the speed is kept when the joint reaches a limit, from 0 to 1.
*/

/*!
  \var SoSFFloat SoX3DSingleAxisHingeJoint::stopErrorCorrection
  How much of the error is corrected in one step when the joint is beyond a limit, from 0 to 1.
*/

#include <Inventor/X3Dnodes/SoX3DSingleAxisHingeJoint.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DSingleAxisHingeJoint);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSingleAxisHingeJoint::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSingleAxisHingeJoint);
}

/*!
  Constructor.
*/
SoX3DSingleAxisHingeJoint::SoX3DSingleAxisHingeJoint(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSingleAxisHingeJoint);
  SO_X3D_ADD_FIELDS_SingleAxisHingeJoint();
}

/*!
  Destructor.
*/
SoX3DSingleAxisHingeJoint::~SoX3DSingleAxisHingeJoint()
{
}

#endif // HAVE_X3D
