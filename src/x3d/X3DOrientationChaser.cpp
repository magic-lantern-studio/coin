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
  \class SoX3DOrientationChaser SoX3DOrientationChaser.h Inventor/X3Dnodes/SoX3DOrientationChaser.h
  \brief The SoX3DOrientationChaser class is the X3D OrientationChaser node.

  \ingroup coin_X3Dnodes

  It moves a rotation smoothly to a new destination. See SoX3DFollowerNode, and
  ISO/IEC 19775-1, 39.4.5.
*/

/*!
  \var SoSFRotation SoX3DOrientationChaser::set_destination
  Event which starts a transition from the current value to this one.
*/

/*!
  \var SoSFRotation SoX3DOrientationChaser::set_value
  Event which sets the current value. The transition to the destination starts again from
  there.
*/

/*!
  \var SoSFRotation SoX3DOrientationChaser::initialDestination
  The destination at the start.
*/

/*!
  \var SoSFRotation SoX3DOrientationChaser::initialValue
  The value at the start.
*/

/*!
  \var SoSFRotation SoX3DOrientationChaser::value_changed
  Event sent with the current value.
*/

#include <Inventor/X3Dnodes/SoX3DOrientationChaser.h>

#include "x3d/SoX3DFollowerP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DOrientationChaser);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DOrientationChaser::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DOrientationChaser);
}

/*!
  Constructor.
*/
SoX3DOrientationChaser::SoX3DOrientationChaser(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DOrientationChaser);
  SO_X3D_ADD_FIELDS_OrientationChaser();
  this->setFollower(new SoX3DChaser<SoSFRotation, SbRotation>(this, this->set_destination, this->set_value, this->value_changed,
                    this->initialDestination, this->initialValue));
}

/*!
  Destructor.
*/
SoX3DOrientationChaser::~SoX3DOrientationChaser()
{
  this->setFollower(NULL);
}

#endif // HAVE_X3D
