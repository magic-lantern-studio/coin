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
  \class SoX3DUniversalJoint SoX3DUniversalJoint.h Inventor/X3Dnodes/SoX3DUniversalJoint.h
  \brief The SoX3DUniversalJoint class is the X3D UniversalJoint node.

  \ingroup coin_X3Dnodes

  Two bodies whose axes stay perpendicular, as in a drive shaft. See ISO/IEC 19775-1, 37.4.14.
*/

/*!
  \var SoSFVec3f SoX3DUniversalJoint::anchorPoint
  The place where the bodies are connected, in the coordinate system of the bodies.
*/

/*!
  \var SoSFVec3f SoX3DUniversalJoint::axis1
  The first axis, which moves with the first body.
*/

/*!
  \var SoSFVec3f SoX3DUniversalJoint::axis2
  The second axis, which moves with the second body.
*/

/*!
  \var SoSFVec3f SoX3DUniversalJoint::body1AnchorPoint
  The place of the anchor on the first body, in the coordinate system of the bodies. If it is not the same as
  \a body2AnchorPoint, the joint is broken.
*/

/*!
  \var SoSFVec3f SoX3DUniversalJoint::body1Axis
  The first axis at the moment.
*/

/*!
  \var SoSFVec3f SoX3DUniversalJoint::body2AnchorPoint
  The place of the anchor on the second body, see \a body1AnchorPoint.
*/

/*!
  \var SoSFVec3f SoX3DUniversalJoint::body2Axis
  The second axis at the moment.
*/

/*!
  \var SoSFFloat SoX3DUniversalJoint::stop1Bounce
  Not used, as there are no fields for limits.
*/

/*!
  \var SoSFFloat SoX3DUniversalJoint::stop1ErrorCorrection
  Not used, as there are no fields for limits.
*/

/*!
  \var SoSFFloat SoX3DUniversalJoint::stop2Bounce
  Not used, as there are no fields for limits.
*/

/*!
  \var SoSFFloat SoX3DUniversalJoint::stop2ErrorCorrection
  Not used, as there are no fields for limits.
*/

#include <Inventor/X3Dnodes/SoX3DUniversalJoint.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DUniversalJoint);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DUniversalJoint::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DUniversalJoint);
}

/*!
  Constructor.
*/
SoX3DUniversalJoint::SoX3DUniversalJoint(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DUniversalJoint);
  SO_X3D_ADD_FIELDS_UniversalJoint();
}

/*!
  Destructor.
*/
SoX3DUniversalJoint::~SoX3DUniversalJoint()
{
}

#endif // HAVE_X3D
