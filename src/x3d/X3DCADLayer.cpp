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
  \class SoX3DCADLayer SoX3DCADLayer.h Inventor/X3Dnodes/SoX3DCADLayer.h
  \brief The SoX3DCADLayer class is the X3D CADLayer node.

  \ingroup coin_X3Dnodes

  A group with the nodes in one layer of a CAD model. They can be hidden, which
  includes that they are not picked, do not get events and are not in the bounding box.
  See ISO/IEC 19775-1, 32.4.3.
*/

/*!
  \var SoSFString SoX3DCADLayer::name
  The name of the layer.
*/

/*!
  \var SoMFBool SoX3DCADLayer::visible
  Whether each of the children is visible. Those without a value are.
*/

#include <Inventor/X3Dnodes/SoX3DCADLayer.h>

#include <Inventor/actions/SoAudioRenderAction.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoHandleEventAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/actions/SoSearchAction.h>
#include <Inventor/elements/SoSoundElement.h>
#include <Inventor/misc/SoChildList.h>
#include <Inventor/misc/SoState.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DScopedP.h"

SO_NODE_SOURCE(SoX3DCADLayer);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DCADLayer::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DCADLayer);
}

/*!
  Constructor.
*/
SoX3DCADLayer::SoX3DCADLayer(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DCADLayer);
  SO_X3D_ADD_FIELDS_CADLayer();
}

/*!
  Destructor.
*/
SoX3DCADLayer::~SoX3DCADLayer()
{
}

/*!
  Returns whether the child with this \a index is visible.
*/
SbBool
SoX3DCADLayer::isChildVisible(const int index) const
{
  return index >= this->visible.getNum() || this->visible[index];
}

// Lights and clip planes are for all of the children, but only if they are not hidden.
template <class Action> void
SoX3DCADLayer::addScoped(Action * action, void (SoNode::*method)(Action *))
{
  const SoChildList & list = *this->getChildren();
  for (int i = 0; i < list.getLength(); i++) {
    if (!this->isChildVisible(i) || !SoX3DScoped::isScoped(list[i])) continue;
    (list[i]->*method)(action);
  }
}

// Doc in parent
void
SoX3DCADLayer::doAction(SoAction * action)
{
  int numindices = 0;
  const int * indices = NULL;
  const SbBool inpath = action->getPathCode(numindices, indices) == SoAction::IN_PATH;
  const int num = inpath ? numindices : this->getChildren()->getLength();
  SoState * state = action->getState();
  state->push();
  for (int i = 0; i < num && !action->hasTerminated(); i++) {
    const int index = inpath ? indices[i] : i;
    if (this->isChildVisible(index)) this->getChildren()->traverse(action, index);
  }
  state->pop();
}

// Doc in parent
void
SoX3DCADLayer::callback(SoCallbackAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->addScoped(action, &SoNode::callback);
  SoX3DCADLayer::doAction(action);
  state->pop();
}

// Doc in parent
void
SoX3DCADLayer::GLRenderBelowPath(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->addScoped(action, &SoNode::GLRender);
  SoX3DCADLayer::doAction(action);
  state->pop();
}

// Doc in parent
void
SoX3DCADLayer::GLRenderInPath(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->addScoped(action, &SoNode::GLRender);
  SoX3DCADLayer::doAction(action);
  state->pop();
}

// Doc in parent
void
SoX3DCADLayer::getBoundingBox(SoGetBoundingBoxAction * action)
{
  int numindices = 0;
  const int * indices = NULL;
  const SbBool inpath = action->getPathCode(numindices, indices) == SoAction::IN_PATH;
  const int num = inpath ? numindices : this->getChildren()->getLength();
  SoState * state = action->getState();
  SbVec3f center(0.0f, 0.0f, 0.0f);
  int numcenters = 0;
  state->push();
  for (int i = 0; i < num; i++) {
    const int index = inpath ? indices[i] : i;
    if (!this->isChildVisible(index)) continue;
    this->getChildren()->traverse(action, index);
    if (!action->isCenterSet()) continue;
    center += action->getCenter();
    numcenters++;
    action->resetCenter();
  }
  state->pop();
  if (numcenters > 0) action->setCenter(center / float(numcenters), FALSE);
}

// Doc in parent
void
SoX3DCADLayer::handleEvent(SoHandleEventAction * action)
{
  SoX3DCADLayer::doAction(action);
}

// Doc in parent
void
SoX3DCADLayer::rayPick(SoRayPickAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->addScoped(action, &SoNode::rayPick);
  SoX3DCADLayer::doAction(action);
  state->pop();
}

// Doc in parent
void
SoX3DCADLayer::search(SoSearchAction * action)
{
  if (action->isSearchingAll()) {
    inherited::search(action);
    return;
  }
  SoNode::search(action);
  if (!action->isFound()) SoX3DCADLayer::doAction(action);
}

// Doc in parent
void
SoX3DCADLayer::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoX3DCADLayer::doAction(action);
}

// Doc in parent
void
SoX3DCADLayer::audioRender(SoAudioRenderAction * action)
{
  int numindices;
  const int * indices;
  if (action->getPathCode(numindices, indices) == SoAction::IN_PATH) {
    SoX3DCADLayer::doAction(action);
    return;
  }
  // The others are traversed so that their sounds stop.
  SoState * state = action->getState();
  const SbBool active = SoSoundElement::isPartOfActiveSceneGraph(state);
  for (int i = 0; i < this->getChildren()->getLength(); i++) {
    state->push();
    SoSoundElement::setIsPartOfActiveSceneGraph(state, this, active && this->isChildVisible(i));
    this->getChildren()->traverse(action, i);
    state->pop();
  }
}

#endif // HAVE_X3D
