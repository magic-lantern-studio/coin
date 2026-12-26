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
