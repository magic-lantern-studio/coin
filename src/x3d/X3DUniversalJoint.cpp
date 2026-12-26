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
