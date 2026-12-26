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
  \class SoX3DHAnimJoint SoX3DHAnimJoint.h Inventor/X3Dnodes/SoX3DHAnimJoint.h
  \brief The SoX3DHAnimJoint class is the X3D HAnimJoint node.

  \ingroup coin_X3Dnodes

  A joint of an SoX3DHAnimHumanoid. It moves the segments and joints in it, and the points of the skin.
  See ISO/IEC 19775-1, 26.3.3, and ISO/IEC 19774, 6.3.
*/

/*!
  \var SoSFVec3f SoX3DHAnimJoint::center
  The place of the joint. It is in the same coordinate system as those of all other joints of the humanoid.
*/

/*!
  \var SoMFNode SoX3DHAnimJoint::displacers
  SoX3DHAnimDisplacer nodes for the skin.
*/

/*!
  \var SoSFRotation SoX3DHAnimJoint::limitOrientation
  The coordinate system for the limits.
*/

/*!
  \var SoMFFloat SoX3DHAnimJoint::llimit
  The lowest angles around the x, y and z axes. Coin does not use the limits.
*/

/*!
  \var SoSFString SoX3DHAnimJoint::name
  The name of the joint, for example "l_knee".
*/

/*!
  \var SoSFRotation SoX3DHAnimJoint::rotation
  The rotation, done after scaling.
*/

/*!
  \var SoSFVec3f SoX3DHAnimJoint::scale
  The scale factors. They should be larger than 0.
*/

/*!
  \var SoSFRotation SoX3DHAnimJoint::scaleOrientation
  A rotation of the coordinate system in which scaling is done.
*/

/*!
  \var SoMFInt32 SoX3DHAnimJoint::skinCoordIndex
  The points of the skin which move with this joint.
*/

/*!
  \var SoMFFloat SoX3DHAnimJoint::skinCoordWeight
  How much each of them does, normally from 0 to 1.
*/

/*!
  \var SoMFFloat SoX3DHAnimJoint::stiffness
  For inverse kinematics, which Coin does not have.
*/

/*!
  \var SoSFVec3f SoX3DHAnimJoint::translation
  The distance to move, done after rotation.
*/

/*!
  \var SoMFFloat SoX3DHAnimJoint::ulimit
  The highest angles, see \a llimit.
*/

#include <Inventor/X3Dnodes/SoX3DHAnimJoint.h>

#include <Inventor/SbMatrix.h>

#include "coindefs.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DHAnimJoint);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DHAnimJoint::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DHAnimJoint);
}

/*!
  Constructor.
*/
SoX3DHAnimJoint::SoX3DHAnimJoint(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DHAnimJoint);
  SO_X3D_ADD_FIELDS_HAnimJoint();
}

/*!
  Destructor.
*/
SoX3DHAnimJoint::~SoX3DHAnimJoint()
{
}

// Doc in parent
SbMatrix
SoX3DHAnimJoint::makeMatrix(SoState * COIN_UNUSED_ARG(state)) const
{
  SbMatrix matrix;
  matrix.setTransform(this->translation.getValue(), this->rotation.getValue(),
                      this->scale.getValue(), this->scaleOrientation.getValue(),
                      this->center.getValue());
  return matrix;
}

#endif // HAVE_X3D
