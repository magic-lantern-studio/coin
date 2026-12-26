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
