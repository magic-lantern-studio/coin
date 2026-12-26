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
