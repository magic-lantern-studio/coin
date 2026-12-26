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
  \class SoX3DCollisionCollection SoX3DCollisionCollection.h Inventor/X3Dnodes/SoX3DCollisionCollection.h
  \brief The SoX3DCollisionCollection class is the X3D CollisionCollection node.

  \ingroup coin_X3Dnodes

  The objects which can collide with each other. See ISO/IEC 19775-1, 37.4.4.

  It is used by an SoX3DRigidBodyCollection or an SoX3DCollisionSensor.
*/

/*!
  \var SoSFNode SoX3DCollisionCollection::metadata
  Information about the node.
*/

/*!
  \var SoMFString SoX3DCollisionCollection::appliedParameters
  The parameters which are used: "BOUNCE", "USER_FRICTION", "FRICTION_COEFFICIENT-2", "ERROR_REDUCTION", "CONSTANT_FORCE",
  "SPEED-1", "SPEED-2", "SLIP-1" and "SLIP-2".
*/

/*!
  \var SoSFFloat SoX3DCollisionCollection::bounce
  How much of the speed is kept by a bounce, from 0 to 1. Used with "BOUNCE".
*/

/*!
  \var SoMFNode SoX3DCollisionCollection::collidables
  The objects, which are SoX3DNBodyCollidableNode and SoX3DNBodyCollisionSpaceNode nodes.
*/

/*!
  \var SoSFBool SoX3DCollisionCollection::enabled
  Whether there are collisions.
*/

/*!
  \var SoSFVec2f SoX3DCollisionCollection::frictionCoefficients
  The coefficients for the two directions of friction. Used with "FRICTION_COEFFICIENT-2". Without it, there is no friction.
*/

/*!
  \var SoSFFloat SoX3DCollisionCollection::minBounceSpeed
  There is no bounce if the speed is less than this.
*/

/*!
  \var SoSFVec2f SoX3DCollisionCollection::slipFactors
  How much the surfaces slip in the two directions of friction. Used with "SLIP-1" and "SLIP-2".
*/

/*!
  \var SoSFFloat SoX3DCollisionCollection::softnessConstantForceMix
  How soft the surfaces are. Used with "CONSTANT_FORCE".
*/

/*!
  \var SoSFFloat SoX3DCollisionCollection::softnessErrorCorrection
  How much of the depth is corrected in one step, from 0 to 1. Used with "ERROR_REDUCTION".
*/

/*!
  \var SoSFVec2f SoX3DCollisionCollection::surfaceSpeed
  The speed of the surface in the two directions of friction, like that of a conveyor belt. Used with "SPEED-1" and "SPEED-2".
*/

#include <Inventor/X3Dnodes/SoX3DCollisionCollection.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DCollisionCollection);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DCollisionCollection::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DCollisionCollection);
}

/*!
  Constructor.
*/
SoX3DCollisionCollection::SoX3DCollisionCollection(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DCollisionCollection);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_CollisionCollection();
}

/*!
  Destructor.
*/
SoX3DCollisionCollection::~SoX3DCollisionCollection()
{
}

#endif // HAVE_X3D
