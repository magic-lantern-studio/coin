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
  \class SoX3DChildrenNode SoX3DChildrenNode.h Inventor/X3Dnodes/SoX3DChildrenNode.h
  \brief The SoX3DChildrenNode class is the base class for X3D nodes with a field for children.

  \ingroup coin_X3Dnodes

  The children are stored in the \a children field. The SoGroup methods, like
  addChild(), operate on that field.

  State changes made by the children do not affect nodes outside the group,
  and render caching, bounding box caching and culling work as documented for
  SoSeparator. Lights and clip planes affect all of the children, and not only those
  after them.
*/

/*!
  \var SoSFNode SoX3DChildrenNode::metadata
  Information about the node.
*/

/*!
  \var SoMFNode SoX3DChildrenNode::children
  The children nodes. Subclasses must add the field.
*/

#include <Inventor/X3Dnodes/SoX3DChildrenNode.h>

#include <vector>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/misc/SoState.h>

#include "x3d/SoX3DChildListP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DScopedP.h"
#include "x3d/SoX3DTraversalP.h"

std::atomic<unsigned int> so_x3d_structure_version(1);

unsigned int &
SoX3DTraversal::Frame::current(void)
{
  static thread_local unsigned int frame = 0;
  return frame;
}

class SoX3DChildrenNodeP {
public:
  SoX3DChildrenNodeP(void) : independent(FALSE) { }

  SoX3DChildList childlist;
  std::vector<SoNode *> scoped; // the lights and clip planes in childlist
  SoX3DTraversal::Sharing sharing;
  SbBool independent;           // see SoX3DTraversal::isIndependent()
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_ABSTRACT_SOURCE(SoX3DChildrenNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DChildrenNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DChildrenNode);
}

/*!
  Constructor.
*/
SoX3DChildrenNode::SoX3DChildrenNode(void)
{
  PRIVATE(this) = new SoX3DChildrenNodeP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DChildrenNode);
  SO_X3D_ADD_FIELDS_X3DNode();
}

/*!
  Destructor.
*/
SoX3DChildrenNode::~SoX3DChildrenNode()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DChildrenNode::addChild(SoNode * child)
{
  this->children.addNode(child);
  PRIVATE(this)->childlist.invalidate();
}

// Doc in parent
void
SoX3DChildrenNode::insertChild(SoNode * child, int newchildindex)
{
  this->children.insertNode(child, newchildindex);
  PRIVATE(this)->childlist.invalidate();
}

// Doc in parent
SoNode *
SoX3DChildrenNode::getChild(int index) const
{
  return this->children.getNode(index);
}

// Doc in parent
int
SoX3DChildrenNode::findChild(const SoNode * child) const
{
  return this->children.findNode(child);
}

// Doc in parent
int
SoX3DChildrenNode::getNumChildren(void) const
{
  return this->children.getNumNodes();
}

// Doc in parent
void
SoX3DChildrenNode::removeChild(int childindex)
{
  this->children.removeNode(childindex);
  PRIVATE(this)->childlist.invalidate();
}

// Doc in parent
void
SoX3DChildrenNode::removeChild(SoNode * child)
{
  this->children.removeNode(child);
  PRIVATE(this)->childlist.invalidate();
}

// Doc in parent
void
SoX3DChildrenNode::removeAllChildren(void)
{
  this->children.removeAllNodes();
  PRIVATE(this)->childlist.invalidate();
}

// Doc in parent
void
SoX3DChildrenNode::replaceChild(int index, SoNode * newchild)
{
  this->children.replaceNode(index, newchild);
  PRIVATE(this)->childlist.invalidate();
}

// Doc in parent
void
SoX3DChildrenNode::replaceChild(SoNode * oldchild, SoNode * newchild)
{
  this->children.replaceNode(oldchild, newchild);
  PRIVATE(this)->childlist.invalidate();
}

// Doc in parent
SoChildList *
SoX3DChildrenNode::getChildren(void) const
{
  // Normally notify() keeps the list up to date, but it is not called if
  // notification is disabled. The assumption is that the children field is not
  // modified while the scene graph is being traversed.
  if (!PRIVATE(this)->childlist.isValid()) {
    std::vector<SoNode *> nodes(this->children.getNum());
    std::vector<SoNode *> scoped;
    for (size_t i = 0; i < nodes.size(); i++) {
      nodes[i] = this->children[int(i)];
      if (nodes[i] && SoX3DScoped::isScoped(nodes[i])) scoped.push_back(nodes[i]);
    }
    PRIVATE(this)->scoped.swap(scoped);
    PRIVATE(this)->childlist.update(*SoGroup::children, nodes);
    PRIVATE(this)->independent = SoX3DTraversal::isIndependent(*SoGroup::children);
    so_x3d_structure_version++;
  }
  return SoGroup::children;
}

// Lights and clip planes are for all of the children.
template <class Action> void
SoX3DChildrenNode::addScoped(Action * action, void (SoNode::*method)(Action *))
{
  for (size_t i = 0; i < PRIVATE(this)->scoped.size(); i++) (PRIVATE(this)->scoped[i]->*method)(action);
}

// SoSeparator uses SoGroup::children directly in the next methods, so
// it must be up to date before they are called.

// Doc in parent
void
SoX3DChildrenNode::GLRenderBelowPath(SoGLRenderAction * action)
{
  (void) this->getChildren();
  SoState * state = action->getState();
  const SbBool scoped = !PRIVATE(this)->scoped.empty();
  if (scoped) {
    state->push();
    this->addScoped(action, &SoNode::GLRender);
  }
  if (PRIVATE(this)->sharing.isWaiting() && this->renderCaching.getValue() == AUTO) {
    state->push();
    if (state->isCacheOpen() || !this->cullTest(state)) SoGroup::GLRender(action);
    state->pop();
  }
  else inherited::GLRenderBelowPath(action);
  if (scoped) state->pop();
}

// Doc in parent
void
SoX3DChildrenNode::GLRenderInPath(SoGLRenderAction * action)
{
  (void) this->getChildren();
  if (PRIVATE(this)->scoped.empty()) {
    inherited::GLRenderInPath(action);
    return;
  }
  SoState * state = action->getState();
  state->push();
  this->addScoped(action, &SoNode::GLRender);
  inherited::GLRenderInPath(action);
  state->pop();
}

// Doc in parent
void
SoX3DChildrenNode::callback(SoCallbackAction * action)
{
  (void) this->getChildren();
  if (PRIVATE(this)->scoped.empty()) {
    inherited::callback(action);
    return;
  }
  SoState * state = action->getState();
  state->push();
  this->addScoped(action, &SoNode::callback);
  inherited::callback(action);
  state->pop();
}

// Doc in parent
void
SoX3DChildrenNode::getMatrix(SoGetMatrixAction * action)
{
  (void) this->getChildren();
  if (PRIVATE(this)->independent && SoX3DTraversal::getMatrix(action, *SoGroup::children)) return;
  inherited::getMatrix(action);
}

// Doc in parent
void
SoX3DChildrenNode::rayPick(SoRayPickAction * action)
{
  (void) this->getChildren();
  if (PRIVATE(this)->scoped.empty()) {
    inherited::rayPick(action);
    return;
  }
  SoState * state = action->getState();
  state->push();
  this->addScoped(action, &SoNode::rayPick);
  inherited::rayPick(action);
  state->pop();
}

// SoGroup reads, writes, counts and copies its child list. Here the children
// are in a field, so use what SoNode does for its fields instead.

// Doc in parent
void
SoX3DChildrenNode::write(SoWriteAction * action)
{
  SoNode::write(action);
}

// Doc in parent
void
SoX3DChildrenNode::addWriteReference(SoOutput * out, SbBool isfromfield)
{
  SoNode::addWriteReference(out, isfromfield);
}

// Doc in parent
SbBool
SoX3DChildrenNode::readInstance(SoInput * in, unsigned short flags)
{
  const SbBool ok = SoNode::readInstance(in, flags);
  PRIVATE(this)->childlist.invalidate();
  return ok;
}

// Doc in parent
void
SoX3DChildrenNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  SoNode::copyContents(from, copyconnections);
  PRIVATE(this)->childlist.invalidate();
}

// Doc in parent
void
SoX3DChildrenNode::notify(SoNotList * list)
{
  // Children notify both the child list's parent, which is this node, and the
  // children field. Only the latter is needed.
  if (PRIVATE(this)->childlist.isUpdating() || list->getLastRec()->getType() == SoNotRec::PARENT) return;

  // If a node in the field has changed, the list is the same. This is frequent if there are animations.
  const SbBool contents = !this->children.isConnected() && list->getLastRec()->getPrevious() != NULL;
  if (list->getLastField() == &this->children && !contents) {
    PRIVATE(this)->childlist.invalidate();
    // Update the list right away, so that paths through this node are correct
    // when an action is applied to them. A connected field must not be
    // evaluated during notification.
    if (!this->children.isConnected()) (void) this->getChildren();
  }
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
