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
  \class SoX3DNBodyCollidableNode SoX3DNBodyCollidableNode.h Inventor/X3Dnodes/SoX3DNBodyCollidableNode.h
  \brief The SoX3DNBodyCollidableNode class is the base class for objects which can collide.

  \ingroup coin_X3Dnodes

  If a node of this type is in SoX3DRigidBody::geometry, it gets the place of the body. If it is also in a scene, it is drawn there,
  and moves with the body. The SoGroup methods which change the children, like addChild(), can not be used. See ISO/IEC 19775-1,
  37.3.1.

  The place is in the coordinate system of the bodies. Transformations of the nodes above this one are only used for drawing.
*/

/*!
  \var SoSFNode SoX3DNBodyCollidableNode::metadata
  Information about the node.
*/

/*!
  \var SoSFVec3f SoX3DNBodyCollidableNode::bboxCenter
  Center of the bounding box given by the author of the scene. This is only a
  hint, which Coin does not use: it computes the actual bounding box.
*/

/*!
  \var SoSFVec3f SoX3DNBodyCollidableNode::bboxSize
  Size of the bounding box given by the author of the scene, see \a bboxCenter.
  The default value, (-1, -1, -1), means it is not specified.
*/

/*!
  \var SoSFBool SoX3DNBodyCollidableNode::enabled
  Whether the object can collide. It is drawn in any case.
*/

/*!
  \var SoSFRotation SoX3DNBodyCollidableNode::rotation
  The rotation, done before the translation.
*/

/*!
  \var SoSFVec3f SoX3DNBodyCollidableNode::translation
  The distance to move.
*/

/*!
  \fn const SoSFNode & SoX3DNBodyCollidableNode::getContent(void) const
  Implemented in subclasses to return the field with the node which is moved.
*/

#include <Inventor/X3Dnodes/SoX3DNBodyCollidableNode.h>

#include <Inventor/SbMatrix.h>
#include <Inventor/actions/SoAudioRenderAction.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/misc/SoChildList.h>
#include <Inventor/misc/SoState.h>

#include "x3d/SoX3DChildListP.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DNBodyCollidableNodeP : public SoX3DChildList { };

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_ABSTRACT_SOURCE(SoX3DNBodyCollidableNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNBodyCollidableNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DNBodyCollidableNode);
}

/*!
  Constructor.
*/
SoX3DNBodyCollidableNode::SoX3DNBodyCollidableNode(void)
{
  PRIVATE(this) = new SoX3DNBodyCollidableNodeP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNBodyCollidableNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DNBodyCollidableNode();
}

/*!
  Destructor.
*/
SoX3DNBodyCollidableNode::~SoX3DNBodyCollidableNode()
{
  delete PRIVATE(this);
  PRIVATE(this) = NULL;
}

SbMatrix
SoX3DNBodyCollidableNode::makeMatrix(void) const
{
  SbMatrix matrix;
  matrix.setTransform(this->translation.getValue(), this->rotation.getValue(), SbVec3f(1.0f, 1.0f, 1.0f));
  return matrix;
}

void
SoX3DNBodyCollidableNode::applyMatrix(SoState * state)
{
  if (!state->isElementEnabled(SoModelMatrixElement::getClassStackIndex())) return;
  const SbMatrix matrix = this->makeMatrix();
  if (matrix != SbMatrix::identity()) SoModelMatrixElement::mult(state, this, matrix);
}

// Doc in parent
SoChildList *
SoX3DNBodyCollidableNode::getChildren(void) const
{
  // The field does not exist any more if the node is being destroyed.
  if (PRIVATE(this) && this->getTypeId() != SoX3DNBodyCollidableNode::getClassTypeId() && !PRIVATE(this)->isValid()) {
    std::vector<SoNode *> nodes;
    if (this->getContent().getValue()) nodes.push_back(this->getContent().getValue());
    PRIVATE(this)->update(*SoGroup::children, nodes);
    so_x3d_structure_version++;
  }
  return SoGroup::children;
}

// Doc in parent
void
SoX3DNBodyCollidableNode::doAction(SoAction * action)
{
  (void) this->getChildren();
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::doAction(action);
  state->pop();
}

// Doc in parent
void
SoX3DNBodyCollidableNode::callback(SoCallbackAction * action)
{
  (void) this->getChildren();
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::callback(action);
  state->pop();
}

// Doc in parent
void
SoX3DNBodyCollidableNode::getBoundingBox(SoGetBoundingBoxAction * action)
{
  (void) this->getChildren();
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::getBoundingBox(action);
  state->pop();
}

// Doc in parent
void
SoX3DNBodyCollidableNode::rayPick(SoRayPickAction * action)
{
  (void) this->getChildren();
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::rayPick(action);
  state->pop();
}

// Doc in parent
void
SoX3DNBodyCollidableNode::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  (void) this->getChildren();
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::getPrimitiveCount(action);
  state->pop();
}

// Doc in parent
void
SoX3DNBodyCollidableNode::audioRender(SoAudioRenderAction * action)
{
  (void) this->getChildren();
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::audioRender(action);
  state->pop();
}

// Doc in parent
void
SoX3DNBodyCollidableNode::GLRenderBelowPath(SoGLRenderAction * action)
{
  (void) this->getChildren();
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::GLRenderBelowPath(action);
  state->pop();
}

// Doc in parent
void
SoX3DNBodyCollidableNode::GLRenderInPath(SoGLRenderAction * action)
{
  // The parent class calls GLRenderBelowPath() at the end of the path, which
  // applies the matrix itself.
  if (action->getCurPathCode() != SoAction::IN_PATH) {
    this->GLRenderBelowPath(action);
    return;
  }
  (void) this->getChildren();
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::GLRenderInPath(action);
  state->pop();
}

// Doc in parent
void
SoX3DNBodyCollidableNode::getMatrix(SoGetMatrixAction * action)
{
  (void) this->getChildren();
  const SbMatrix matrix = this->makeMatrix();
  action->getMatrix().multLeft(matrix);
  action->getInverse().multRight(matrix.inverse());
  inherited::getMatrix(action);
}

// SoGroup reads, writes, counts and copies its child list. Here the child
// is in a field, so use what SoNode does for its fields instead.

// Doc in parent
void
SoX3DNBodyCollidableNode::write(SoWriteAction * action)
{
  SoNode::write(action);
}

// Doc in parent
void
SoX3DNBodyCollidableNode::addWriteReference(SoOutput * out, SbBool isfromfield)
{
  SoNode::addWriteReference(out, isfromfield);
}

// Doc in parent
SbBool
SoX3DNBodyCollidableNode::readInstance(SoInput * in, unsigned short flags)
{
  const SbBool ok = SoNode::readInstance(in, flags);
  PRIVATE(this)->invalidate();
  return ok;
}

// Doc in parent
void
SoX3DNBodyCollidableNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  SoNode::copyContents(from, copyconnections);
  PRIVATE(this)->invalidate();
}

// Doc in parent
void
SoX3DNBodyCollidableNode::notify(SoNotList * list)
{
  if (!PRIVATE(this)) { // it is being destroyed
    inherited::notify(list);
    return;
  }
  // The child notifies both the child list's parent, which is this node, and
  // the field. Only the latter is needed.
  if (PRIVATE(this)->isUpdating() || list->getLastRec()->getType() == SoNotRec::PARENT) return;

  const SoField * field = list->getLastField();
  if (field && field == &this->getContent() && (field->isConnected() || list->getLastRec()->getPrevious() == NULL)) {
    PRIVATE(this)->invalidate();
    // Update the list right away, so that paths through this node are correct
    // when an action is applied to them. A connected field must not be
    // evaluated during notification.
    if (!field->isConnected()) (void) this->getChildren();
  }
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
