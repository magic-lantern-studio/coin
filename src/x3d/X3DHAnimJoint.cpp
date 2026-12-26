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
