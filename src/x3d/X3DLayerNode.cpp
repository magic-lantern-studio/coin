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
  \class SoX3DLayerNode SoX3DLayerNode.h Inventor/X3Dnodes/SoX3DLayerNode.h
  \brief The SoX3DLayerNode class is the base class for X3D layers.

  \ingroup coin_X3Dnodes

  See ISO/IEC 19775-1, 35.3.1. The layers are in an SoX3DLayerSet, which has more about them.

  Subclasses add the fields for the children, and then call attachEvents().
*/

/*!
  \var SoMFNode SoX3DLayerNode::addChildren
  Event which adds nodes to the children, if they are not there already.
*/

/*!
  \var SoSFBool SoX3DLayerNode::isPickable
  Whether what is in the layer can be picked, with the mouse or by pick sensors. Default value is
  \c TRUE.
*/

/*!
  \var SoMFNode SoX3DLayerNode::removeChildren
  Event which removes nodes from the children.
*/

/*!
  \var SoSFNode SoX3DLayerNode::viewport
  The part of the window, as an SoX3DViewport.
*/

#include <Inventor/X3Dnodes/SoX3DLayerNode.h>

#include <Inventor/X3Dnodes/SoX3DViewport.h>
#include <Inventor/actions/SoAudioRenderAction.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/misc/SoState.h>

#include "x3d/SoX3DChildEventsP.h"
#include "x3d/SoX3DLayoutElementP.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DLayerNodeP : public SoX3DChildEvents {
public:
  SoX3DLayerNodeP(SoX3DLayerNode * node) : SoX3DChildEvents(node, &node->addChildren, &node->removeChildren) { }
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_ABSTRACT_SOURCE(SoX3DLayerNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DLayerNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DLayerNode);
}

/*!
  Constructor.
*/
SoX3DLayerNode::SoX3DLayerNode(void)
{
  PRIVATE(this) = new SoX3DLayerNodeP(this);
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DLayerNode);
  SO_X3D_ADD_FIELDS_X3DLayerNode();
}

/*!
  Destructor.
*/
SoX3DLayerNode::~SoX3DLayerNode()
{
  delete PRIVATE(this);
}

/*!
  Must be called by the constructors of subclasses when they have added their fields.
*/
void
SoX3DLayerNode::attachEvents(void)
{
  PRIVATE(this)->attach();
}

// Doc in parent
void
SoX3DLayerNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  // Copying the event fields should not trigger the events.
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

/*!
  Sets the part of the window which is for the layer. Subclasses can also set the coordinate
  system. The camera is set by the scene.
*/
void
SoX3DLayerNode::applyLayout(SoState * state)
{
  SoNode * node = this->viewport.getValue();
  if (node && node->isOfType(SoX3DViewport::getClassTypeId())) SoX3DLayoutElement::clip(state, static_cast<SoX3DViewport *>(node)->clipBoundary);
}

// Doc in parent
void
SoX3DLayerNode::doAction(SoAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyLayout(state);
  inherited::doAction(action);
  state->pop();
}

// Doc in parent
void
SoX3DLayerNode::audioRender(SoAudioRenderAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyLayout(state);
  inherited::audioRender(action);
  state->pop();
}

// Doc in parent
void
SoX3DLayerNode::callback(SoCallbackAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyLayout(state);
  inherited::callback(action);
  state->pop();
}

// Doc in parent
void
SoX3DLayerNode::getBoundingBox(SoGetBoundingBoxAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyLayout(state);
  inherited::getBoundingBox(action);
  state->pop();
}

// Doc in parent
void
SoX3DLayerNode::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyLayout(state);
  inherited::getPrimitiveCount(action);
  state->pop();
}

// Doc in parent
void
SoX3DLayerNode::GLRenderBelowPath(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyLayout(state);
  {
    const SoX3DLayoutElement::Scissor scissor(state);
    inherited::GLRenderBelowPath(action);
  }
  state->pop();
}

// Doc in parent
void
SoX3DLayerNode::GLRenderInPath(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyLayout(state);
  {
    const SoX3DLayoutElement::Scissor scissor(state);
    inherited::GLRenderInPath(action);
  }
  state->pop();
}

// Doc in parent
void
SoX3DLayerNode::rayPick(SoRayPickAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyLayout(state);
  if (SoX3DLayoutElement::isPickInside(action)) inherited::rayPick(action);
  state->pop();
}

#undef PRIVATE

#endif // HAVE_X3D
