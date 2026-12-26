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
  \class SoX3DContact SoX3DContact.h Inventor/X3Dnodes/SoX3DContact.h
  \brief The SoX3DContact class is the X3D Contact node.

  \ingroup coin_X3Dnodes

  A place where two objects touch. See ISO/IEC 19775-1, 37.4.7.

  These nodes are made by an SoX3DCollisionSensor, and used by SoX3DRigidBodyCollection::set_contacts.
*/

/*!
  \var SoSFNode SoX3DContact::metadata
  Information about the node.
*/

/*!
  \var SoMFString SoX3DContact::appliedParameters
  The parameters which are used: "BOUNCE", "USER_FRICTION", "FRICTION_COEFFICIENT-2", "ERROR_REDUCTION", "CONSTANT_FORCE",
  "SPEED-1", "SPEED-2", "SLIP-1" and "SLIP-2".
*/

/*!
  \var SoSFNode SoX3DContact::body1
  The first body, or \c NULL if the object does not move.
*/

/*!
  \var SoSFNode SoX3DContact::body2
  The second body, see \a body1.
*/

/*!
  \var SoSFFloat SoX3DContact::bounce
  How much of the speed is kept by a bounce, from 0 to 1. Used with "BOUNCE".
*/

/*!
  \var SoSFVec3f SoX3DContact::contactNormal
  The direction from the first body to the second one.
*/

/*!
  \var SoSFFloat SoX3DContact::depth
  How far the objects are inside of each other.
*/

/*!
  \var SoSFVec2f SoX3DContact::frictionCoefficients
  The coefficients for the two directions of friction. Used with "FRICTION_COEFFICIENT-2". Without it, there is no friction.
*/

/*!
  \var SoSFVec3f SoX3DContact::frictionDirection
  The first direction of friction. Used with "USER_FRICTION". The second one is perpendicular to it and to \a contactNormal.
*/

/*!
  \var SoSFNode SoX3DContact::geometry1
  The SoX3DNBodyCollidableNode of the first body.
*/

/*!
  \var SoSFNode SoX3DContact::geometry2
  The SoX3DNBodyCollidableNode of the second body.
*/

/*!
  \var SoSFFloat SoX3DContact::minBounceSpeed
  There is no bounce if the speed is less than this.
*/

/*!
  \var SoSFVec3f SoX3DContact::position
  The place, in the coordinate system of the bodies.
*/

/*!
  \var SoSFVec2f SoX3DContact::slipCoefficients
  How much the surfaces slip in the two directions of friction. Used with "SLIP-1" and "SLIP-2".
*/

/*!
  \var SoSFFloat SoX3DContact::softnessConstantForceMix
  How soft the surfaces are. Used with "CONSTANT_FORCE".
*/

/*!
  \var SoSFFloat SoX3DContact::softnessErrorCorrection
  How much of the depth is corrected in one step, from 0 to 1. Used with "ERROR_REDUCTION".
*/

/*!
  \var SoSFVec2f SoX3DContact::surfaceSpeed
  The speed of the surface in the two directions of friction, like that of a conveyor belt. Used with "SPEED-1" and "SPEED-2".
*/

#include <Inventor/X3Dnodes/SoX3DContact.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DContact);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DContact::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DContact);
}

/*!
  Constructor.
*/
SoX3DContact::SoX3DContact(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DContact);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_Contact();
}

/*!
  Destructor.
*/
SoX3DContact::~SoX3DContact()
{
}

#endif // HAVE_X3D
