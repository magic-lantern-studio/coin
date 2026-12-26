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
  \class SoX3DSliderJoint SoX3DSliderJoint.h Inventor/X3Dnodes/SoX3DSliderJoint.h
  \brief The SoX3DSliderJoint class is the X3D SliderJoint node.

  \ingroup coin_X3Dnodes

  Two bodies which can only move along an axis, relative to each other. See ISO/IEC 19775-1, 37.4.13.
*/

/*!
  \var SoSFVec3f SoX3DSliderJoint::axis
  The axis, in the coordinate system of the bodies.
*/

/*!
  \var SoSFFloat SoX3DSliderJoint::maxSeparation
  The largest \a separation. There are no limits if this is less than \a minSeparation.
*/

/*!
  \var SoSFFloat SoX3DSliderJoint::minSeparation
  The smallest \a separation.
*/

/*!
  \var SoSFFloat SoX3DSliderJoint::separation
  How much farther the bodies are from each other than at the start. It is negative if they are closer.
*/

/*!
  \var SoSFFloat SoX3DSliderJoint::separationRate
  The speed at which the bodies move away from each other.
*/

/*!
  \var SoSFFloat SoX3DSliderJoint::sliderForce
  A force which pushes the bodies away from each other. If it is negative, it pulls them together.
*/

/*!
  \var SoSFFloat SoX3DSliderJoint::stopBounce
  How much of the speed is kept when the joint reaches a limit, from 0 to 1.
*/

/*!
  \var SoSFFloat SoX3DSliderJoint::stopErrorCorrection
  How much of the error is corrected in one step when the joint is beyond a limit, from 0 to 1.
*/

#include <Inventor/X3Dnodes/SoX3DSliderJoint.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DSliderJoint);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSliderJoint::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSliderJoint);
}

/*!
  Constructor.
*/
SoX3DSliderJoint::SoX3DSliderJoint(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSliderJoint);
  SO_X3D_ADD_FIELDS_SliderJoint();
}

/*!
  Destructor.
*/
SoX3DSliderJoint::~SoX3DSliderJoint()
{
}

#endif // HAVE_X3D
