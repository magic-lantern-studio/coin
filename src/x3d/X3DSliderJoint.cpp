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
