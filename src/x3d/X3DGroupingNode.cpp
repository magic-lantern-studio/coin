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
  \class SoX3DGroupingNode SoX3DGroupingNode.h Inventor/X3Dnodes/SoX3DGroupingNode.h
  \brief The SoX3DGroupingNode class is the base class for X3D grouping nodes.

  \ingroup coin_X3Dnodes

  See SoX3DChildrenNode for how the children are used. These nodes also have events
  which add and remove children.
*/

/*!
  \var SoMFNode SoX3DGroupingNode::addChildren
  Event which adds nodes to \a children. Nodes already there are ignored.
*/

/*!
  \var SoMFNode SoX3DGroupingNode::removeChildren
  Event which removes nodes from \a children. Nodes not there are ignored.
*/

/*!
  \var SoSFVec3f SoX3DGroupingNode::bboxCenter
  Center of the bounding box given by the author of the scene. This is only a
  hint, which Coin does not use: it computes the actual bounding box.
*/

/*!
  \var SoSFVec3f SoX3DGroupingNode::bboxSize
  Size of the bounding box given by the author of the scene, see \a bboxCenter.
  The default value, (-1, -1, -1), means it is not specified.
*/

#include <Inventor/X3Dnodes/SoX3DGroupingNode.h>

#include <Inventor/sensors/SoFieldSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DGroupingNodeP {
public:
  SoX3DGroupingNodeP(SoSensorCB * addcb, SoSensorCB * removecb, void * closure)
    : addsensor(addcb, closure), removesensor(removecb, closure)
  {
    // Priority 0 means the events are processed immediately.
    this->addsensor.setPriority(0);
    this->removesensor.setPriority(0);
  }

  void attach(SoX3DGroupingNode * node) {
    this->addsensor.attach(&node->addChildren);
    this->removesensor.attach(&node->removeChildren);
  }
  void detach(void) {
    this->addsensor.detach();
    this->removesensor.detach();
  }

  SoFieldSensor addsensor;
  SoFieldSensor removesensor;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_ABSTRACT_SOURCE(SoX3DGroupingNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGroupingNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DGroupingNode);
}

/*!
  Constructor.
*/
SoX3DGroupingNode::SoX3DGroupingNode(void)
{
  PRIVATE(this) = new SoX3DGroupingNodeP(SoX3DGroupingNode::addChildrenCB,
                                         SoX3DGroupingNode::removeChildrenCB, this);

  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGroupingNode);
  SO_X3D_ADD_FIELDS_X3DGroupingNode();

  PRIVATE(this)->attach(this);
}

/*!
  Destructor.
*/
SoX3DGroupingNode::~SoX3DGroupingNode()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DGroupingNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  // Copying the event fields should not trigger the events.
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach(this);
}

void
SoX3DGroupingNode::addChildrenCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DGroupingNode * thisp = static_cast<SoX3DGroupingNode *>(closure);
  for (int i = 0; i < thisp->addChildren.getNum(); i++) {
    SoNode * node = thisp->addChildren[i];
    if (node && thisp->findChild(node) < 0) thisp->addChild(node);
  }
}

void
SoX3DGroupingNode::removeChildrenCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DGroupingNode * thisp = static_cast<SoX3DGroupingNode *>(closure);
  for (int i = 0; i < thisp->removeChildren.getNum(); i++) {
    SoNode * node = thisp->removeChildren[i];
    const int index = node ? thisp->findChild(node) : -1;
    if (index >= 0) thisp->removeChild(index);
  }
}

#undef PRIVATE

#endif // HAVE_X3D
