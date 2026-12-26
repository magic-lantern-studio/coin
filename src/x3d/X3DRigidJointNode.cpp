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
  \class SoX3DRigidJointNode SoX3DRigidJointNode.h Inventor/X3Dnodes/SoX3DRigidJointNode.h
  \brief The SoX3DRigidJointNode class is the base class for joints.

  \ingroup coin_X3Dnodes

  Base class for connections of two bodies. See ISO/IEC 19775-1, 37.3.3.

  A joint must be in SoX3DRigidBodyCollection::joints, and its bodies in the same collection. The places and axes in its fields
  are for the place of the bodies when it is first used. Bodies which are connected do not collide with each other.
*/

/*!
  \var SoSFNode SoX3DRigidJointNode::metadata
  Information about the node.
*/

/*!
  \var SoSFNode SoX3DRigidJointNode::body1
  The first body, an SoX3DRigidBody node. \c NULL is the world, which does not move.
*/

/*!
  \var SoSFNode SoX3DRigidJointNode::body2
  The second body, see \a body1.
*/

/*!
  \var SoMFString SoX3DRigidJointNode::forceOutput
  The names of the output fields which are sent. "ALL" means all of them, and "NONE", which is the default, means
  none of them.
*/

#include <Inventor/X3Dnodes/SoX3DRigidJointNode.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DRigidJointNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DRigidJointNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DRigidJointNode);
}

/*!
  Constructor.
*/
SoX3DRigidJointNode::SoX3DRigidJointNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DRigidJointNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DRigidJointNode();
}

/*!
  Destructor.
*/
SoX3DRigidJointNode::~SoX3DRigidJointNode()
{
}

#endif // HAVE_X3D
