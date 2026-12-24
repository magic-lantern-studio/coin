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

  The children are stored in the \a children field. The SoGroup methods, like
  addChild(), operate on that field.

  State changes made by the children do not affect nodes outside the group,
  and render caching, bounding box caching and culling work as documented for
  SoSeparator.
*/

/*!
  \var SoSFNode SoX3DGroupingNode::metadata
  Information about the node.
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
  \var SoMFNode SoX3DGroupingNode::children
  The children nodes.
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

#include <vector>

#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/sensors/SoFieldSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DChildListP.h"
#include "x3d/SoX3DMacrosP.h"

std::atomic<unsigned int> so_x3d_structure_version(1);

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

  SoX3DChildList childlist;
  std::vector<SoNode *> lights; // those in childlist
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
  SO_X3D_ADD_FIELDS_X3DNode();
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
SoX3DGroupingNode::addChild(SoNode * child)
{
  this->children.addNode(child);
  PRIVATE(this)->childlist.invalidate();
}

// Doc in parent
void
SoX3DGroupingNode::insertChild(SoNode * child, int newchildindex)
{
  this->children.insertNode(child, newchildindex);
  PRIVATE(this)->childlist.invalidate();
}

// Doc in parent
SoNode *
SoX3DGroupingNode::getChild(int index) const
{
  return this->children.getNode(index);
}

// Doc in parent
int
SoX3DGroupingNode::findChild(const SoNode * child) const
{
  return this->children.findNode(child);
}

// Doc in parent
int
SoX3DGroupingNode::getNumChildren(void) const
{
  return this->children.getNumNodes();
}

// Doc in parent
void
SoX3DGroupingNode::removeChild(int childindex)
{
  this->children.removeNode(childindex);
  PRIVATE(this)->childlist.invalidate();
}

// Doc in parent
void
SoX3DGroupingNode::removeChild(SoNode * child)
{
  this->children.removeNode(child);
  PRIVATE(this)->childlist.invalidate();
}

// Doc in parent
void
SoX3DGroupingNode::removeAllChildren(void)
{
  this->children.removeAllNodes();
  PRIVATE(this)->childlist.invalidate();
}

// Doc in parent
void
SoX3DGroupingNode::replaceChild(int index, SoNode * newchild)
{
  this->children.replaceNode(index, newchild);
  PRIVATE(this)->childlist.invalidate();
}

// Doc in parent
void
SoX3DGroupingNode::replaceChild(SoNode * oldchild, SoNode * newchild)
{
  this->children.replaceNode(oldchild, newchild);
  PRIVATE(this)->childlist.invalidate();
}

// Doc in parent
SoChildList *
SoX3DGroupingNode::getChildren(void) const
{
  // Normally notify() keeps the list up to date, but it is not called if
  // notification is disabled. The assumption is that the children field is not
  // modified while the scene graph is being traversed.
  if (!PRIVATE(this)->childlist.isValid()) {
    std::vector<SoNode *> nodes(this->children.getNum());
    std::vector<SoNode *> lights;
    for (size_t i = 0; i < nodes.size(); i++) {
      nodes[i] = this->children[int(i)];
      if (nodes[i] && SoX3DTypeInfo::conformsTo(nodes[i]->getTypeId(), "X3DLightNode")) lights.push_back(nodes[i]);
    }
    PRIVATE(this)->lights.swap(lights);
    PRIVATE(this)->childlist.update(*SoGroup::children, nodes);
    so_x3d_structure_version++;
  }
  return SoGroup::children;
}

// SoSeparator uses SoGroup::children directly in the next three methods, so
// it must be up to date before they are called.

// Doc in parent
void
SoX3DGroupingNode::GLRenderBelowPath(SoGLRenderAction * action)
{
  (void) this->getChildren();
  if (PRIVATE(this)->lights.empty()) {
    inherited::GLRenderBelowPath(action);
    return;
  }
  // The lights are for all of the children.
  SoState * state = action->getState();
  state->push();
  for (size_t i = 0; i < PRIVATE(this)->lights.size(); i++) PRIVATE(this)->lights[i]->GLRender(action);
  inherited::GLRenderBelowPath(action);
  state->pop();
}

// Doc in parent
void
SoX3DGroupingNode::GLRenderInPath(SoGLRenderAction * action)
{
  (void) this->getChildren();
  if (PRIVATE(this)->lights.empty()) {
    inherited::GLRenderInPath(action);
    return;
  }
  SoState * state = action->getState();
  state->push();
  for (size_t i = 0; i < PRIVATE(this)->lights.size(); i++) PRIVATE(this)->lights[i]->GLRender(action);
  inherited::GLRenderInPath(action);
  state->pop();
}

// Doc in parent
void
SoX3DGroupingNode::callback(SoCallbackAction * action)
{
  (void) this->getChildren();
  if (PRIVATE(this)->lights.empty()) {
    inherited::callback(action);
    return;
  }
  SoState * state = action->getState();
  state->push();
  for (size_t i = 0; i < PRIVATE(this)->lights.size(); i++) PRIVATE(this)->lights[i]->callback(action);
  inherited::callback(action);
  state->pop();
}

// Doc in parent
void
SoX3DGroupingNode::getMatrix(SoGetMatrixAction * action)
{
  (void) this->getChildren();
  inherited::getMatrix(action);
}

// SoGroup reads, writes, counts and copies its child list. Here the children
// are in a field, so use what SoNode does for its fields instead.

// Doc in parent
void
SoX3DGroupingNode::write(SoWriteAction * action)
{
  SoNode::write(action);
}

// Doc in parent
void
SoX3DGroupingNode::addWriteReference(SoOutput * out, SbBool isfromfield)
{
  SoNode::addWriteReference(out, isfromfield);
}

// Doc in parent
SbBool
SoX3DGroupingNode::readInstance(SoInput * in, unsigned short flags)
{
  const SbBool ok = SoNode::readInstance(in, flags);
  PRIVATE(this)->childlist.invalidate();
  return ok;
}

// Doc in parent
void
SoX3DGroupingNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  // Copying the event fields should not trigger the events.
  PRIVATE(this)->detach();
  SoNode::copyContents(from, copyconnections);
  PRIVATE(this)->attach(this);
  PRIVATE(this)->childlist.invalidate();
}

// Doc in parent
void
SoX3DGroupingNode::notify(SoNotList * list)
{
  // Children notify both the child list's parent, which is this node, and the
  // children field. Only the latter is needed.
  if (PRIVATE(this)->childlist.isUpdating() || list->getLastRec()->getType() == SoNotRec::PARENT) return;

  if (list->getLastField() == &this->children) {
    PRIVATE(this)->childlist.invalidate();
    // Update the list right away, so that paths through this node are correct
    // when an action is applied to them. A connected field must not be
    // evaluated during notification.
    if (!this->children.isConnected()) (void) this->getChildren();
  }
  inherited::notify(list);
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
