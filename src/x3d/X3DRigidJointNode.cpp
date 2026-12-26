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
