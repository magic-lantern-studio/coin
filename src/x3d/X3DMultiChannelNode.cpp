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
  \class SoX3DMultiChannelNode SoX3DMultiChannelNode.h Inventor/X3Dnodes/SoX3DMultiChannelNode.h
  \brief The SoX3DMultiChannelNode class is the base class for X3D nodes with one child for each texture unit.

  \ingroup coin_X3Dnodes

  This class is not an X3D node type. The children are in a field of the subclass,
  and each is traversed with its own texture unit.
*/

/*!
  \var SoSFNode SoX3DMultiChannelNode::metadata
  Information about the node.
*/

#include <Inventor/X3Dnodes/SoX3DMultiChannelNode.h>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoPickAction.h>
#include <Inventor/actions/SoSearchAction.h>
#include <Inventor/fields/SoMFNode.h>

#include "coindefs.h"
#include "x3d/SoX3DChildListP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DTextureUnitsP.h"

class SoX3DMultiChannelNodeP : public SoX3DChildList {
public:
  SoX3DMultiChannelNodeP(SoNode * node) : children(node) { }
  SoChildList children;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_ABSTRACT_SOURCE(SoX3DMultiChannelNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DMultiChannelNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DMultiChannelNode);
}

/*!
  Constructor.
*/
SoX3DMultiChannelNode::SoX3DMultiChannelNode(void)
{
  PRIVATE(this) = new SoX3DMultiChannelNodeP(this);
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DMultiChannelNode);
  SO_X3D_ADD_FIELDS_X3DNode();
}

/*!
  Destructor.
*/
SoX3DMultiChannelNode::~SoX3DMultiChannelNode()
{
  // Without this, the list would notify this node when it is destroyed.
  PRIVATE(this)->invalidate();
  PRIVATE(this)->update(PRIVATE(this)->children, std::vector<SoNode *>());
  delete PRIVATE(this);
}

/*!
  \fn const SoMFNode & SoX3DMultiChannelNode::getChannels(void) const
  Returns the field with the children.
*/

/*!
  Called before a child is traversed, unless searching. It is skipped if the
  return value is \c FALSE. The default method does nothing.
*/
SbBool
SoX3DMultiChannelNode::setupChannel(SoAction * COIN_UNUSED_ARG(action), const int COIN_UNUSED_ARG(unit))
{
  return TRUE;
}

/*!
  Applies the last child to the texture units which do not have one.
*/
void
SoX3DMultiChannelNode::repeatLastChannel(SoAction * action)
{
  const SoMFNode & channels = this->getChannels();
  const int num = channels.getNum();
  if (num > 0 && channels[num - 1]) SoX3DTextureUnits::apply(action, channels[num - 1], num);
}

// Doc in parent. A NULL in the field has a dummy node in the list, so the
// indices are the same.
SoChildList *
SoX3DMultiChannelNode::getChildren(void) const
{
  if (!PRIVATE(this)->isValid()) {
    const SoMFNode & channels = this->getChannels();
    std::vector<SoNode *> nodes;
    for (int i = 0; i < channels.getNum(); i++) nodes.push_back(channels[i]);
    PRIVATE(this)->update(PRIVATE(this)->children, nodes);
  }
  return &PRIVATE(this)->children;
}

// Doc in parent
void
SoX3DMultiChannelNode::doAction(SoAction * action)
{
  SoState * state = action->getState();
  SoChildList * children = this->getChildren();
  const int unit = SoX3DTextureUnits::get(state);
  for (int i = 0; i < children->getLength() && !action->hasTerminated(); i++) {
    SoX3DTextureUnits::set(state, this, i);
    if (this->setupChannel(action, i)) children->traverse(action, i);
  }
  SoX3DTextureUnits::set(state, this, unit);
}

// Doc in parent
void
SoX3DMultiChannelNode::callback(SoCallbackAction * action)
{
  this->doAction(action);
}

// Doc in parent
void
SoX3DMultiChannelNode::GLRender(SoGLRenderAction * action)
{
  this->doAction(action);
}

// Doc in parent
void
SoX3DMultiChannelNode::pick(SoPickAction * action)
{
  this->doAction(action);
}

// Doc in parent
void
SoX3DMultiChannelNode::getMatrix(SoGetMatrixAction * action)
{
  // There is only one texture matrix, which is the first unless the path is
  // to another one.
  int numindices;
  const int * indices;
  int child = 0;
  if (action->getPathCode(numindices, indices) == SoAction::IN_PATH) child = indices[0];
  SoChildList * children = this->getChildren();
  if (child < children->getLength()) children->traverse(action, child);
}

// Doc in parent
void
SoX3DMultiChannelNode::search(SoSearchAction * action)
{
  inherited::search(action);
  if (!action->isFound()) this->getChildren()->traverse(action);
}

// Doc in parent
SbBool
SoX3DMultiChannelNode::readInstance(SoInput * in, unsigned short flags)
{
  const SbBool ok = inherited::readInstance(in, flags);
  PRIVATE(this)->invalidate();
  return ok;
}

// Doc in parent
void
SoX3DMultiChannelNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->invalidate();
}

// Doc in parent
void
SoX3DMultiChannelNode::notify(SoNotList * list)
{
  // The children notify both the child list's parent, which is this node, and
  // the field. Only the latter is needed.
  if (PRIVATE(this)->isUpdating() || list->getLastRec()->getType() == SoNotRec::PARENT) return;

  if (list->getLastField() == &this->getChannels()) {
    PRIVATE(this)->invalidate();
    // Update the list right away, so that paths through this node are correct
    // when an action is applied to them. A connected field must not be
    // evaluated during notification.
    if (!this->getChannels().isConnected()) (void) this->getChildren();
  }
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
