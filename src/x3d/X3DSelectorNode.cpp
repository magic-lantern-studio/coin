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
  \class SoX3DSelectorNode SoX3DSelectorNode.h Inventor/X3Dnodes/SoX3DSelectorNode.h
  \brief The SoX3DSelectorNode class is for X3D grouping nodes which choose one of their children.

  \ingroup coin_X3Dnodes

  The base class of grouping nodes where only one of the children is used.
*/

#include <Inventor/X3Dnodes/SoX3DSelectorNode.h>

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

#include "coindefs.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DSelectorNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSelectorNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DSelectorNode);
}

/*!
  Constructor.
*/
SoX3DSelectorNode::SoX3DSelectorNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSelectorNode);
}

/*!
  Destructor.
*/
SoX3DSelectorNode::~SoX3DSelectorNode()
{
}

/*!
  \fn int SoX3DSelectorNode::getCurrentChoice(void) const
  Returns the index of the child which is used. There is no such child if it is
  outside the range of the children.
*/

/*!
  Returns the index of the child for an action. The default is the same as
  getCurrentChoice().
*/
int
SoX3DSelectorNode::chooseChild(SoAction * COIN_UNUSED_ARG(action))
{
  return this->getCurrentChoice();
}

// Doc in parent
void
SoX3DSelectorNode::doAction(SoAction * action)
{
  const int index = this->chooseChild(action);
  if (index < 0 || index >= this->getNumChildren()) return;
  int numindices;
  const int * indices;
  if (action->getPathCode(numindices, indices) == SoAction::IN_PATH) {
    int i = 0;
    while (i < numindices && indices[i] != index) i++;
    if (i == numindices) return; // no path is through the child which is used
  }
  SoState * state = action->getState();
  state->push();
  this->getChildren()->traverse(action, index);
  state->pop();
}

// Doc in parent
void
SoX3DSelectorNode::callback(SoCallbackAction * action)
{
  SoX3DSelectorNode::doAction(action);
}

// Doc in parent
void
SoX3DSelectorNode::GLRenderBelowPath(SoGLRenderAction * action)
{
  SoX3DSelectorNode::doAction(action);
}

// Doc in parent
void
SoX3DSelectorNode::GLRenderInPath(SoGLRenderAction * action)
{
  SoX3DSelectorNode::doAction(action);
}

// Doc in parent
void
SoX3DSelectorNode::getBoundingBox(SoGetBoundingBoxAction * action)
{
  SoX3DSelectorNode::doAction(action);
}

// Doc in parent
void
SoX3DSelectorNode::handleEvent(SoHandleEventAction * action)
{
  SoX3DSelectorNode::doAction(action);
}

// Doc in parent
void
SoX3DSelectorNode::rayPick(SoRayPickAction * action)
{
  SoX3DSelectorNode::doAction(action);
}

// Doc in parent
void
SoX3DSelectorNode::search(SoSearchAction * action)
{
  if (action->isSearchingAll()) {
    inherited::search(action);
    return;
  }
  SoNode::search(action);
  if (!action->isFound()) SoX3DSelectorNode::doAction(action);
}

// Doc in parent
void
SoX3DSelectorNode::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoX3DSelectorNode::doAction(action);
}

// Doc in parent
void
SoX3DSelectorNode::audioRender(SoAudioRenderAction * action)
{
  int numindices;
  const int * indices;
  if (action->getPathCode(numindices, indices) == SoAction::IN_PATH) {
    SoX3DSelectorNode::doAction(action);
    return;
  }
  // The others are traversed so that their sounds stop.
  SoState * state = action->getState();
  const int index = this->chooseChild(action);
  const SbBool active = SoSoundElement::isPartOfActiveSceneGraph(state);
  for (int i = 0; i < this->getChildren()->getLength(); i++) {
    state->push();
    SoSoundElement::setIsPartOfActiveSceneGraph(state, this, active && i == index);
    this->getChildren()->traverse(action, i);
    state->pop();
  }
}

#endif // HAVE_X3D
