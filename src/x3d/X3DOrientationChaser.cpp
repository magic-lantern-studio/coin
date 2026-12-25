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
