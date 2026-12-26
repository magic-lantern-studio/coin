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
