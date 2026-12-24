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
  \class SoX3DSwitch SoX3DSwitch.h Inventor/X3Dnodes/SoX3DSwitch.h
  \brief The SoX3DSwitch class is the X3D Switch node.

  \ingroup coin_X3Dnodes

  A group where only one of the children is used. Those which are not used still get
  events from routes. See ISO/IEC 19775-1, 10.4.3.
*/

/*!
  \var SoSFInt32 SoX3DSwitch::whichChoice
  The index of the child to use. None is used if there is no such child.
*/

#include <Inventor/X3Dnodes/SoX3DSwitch.h>

#include <Inventor/actions/SoAudioRenderAction.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoHandleEventAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/actions/SoSearchAction.h>
#include <Inventor/misc/SoChildList.h>
#include <Inventor/misc/SoState.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DSwitch);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSwitch::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSwitch);
}

/*!
  Constructor.
*/
SoX3DSwitch::SoX3DSwitch(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSwitch);
  SO_X3D_ADD_FIELDS_Switch();
}

/*!
  Destructor.
*/
SoX3DSwitch::~SoX3DSwitch()
{
}

/*!
  Returns the child which is used, or \c NULL.
*/
SoNode *
SoX3DSwitch::getChosenChild(void) const
{
  const int index = this->whichChoice.getValue();
  return index >= 0 && index < this->getNumChildren() ? this->getChild(index) : NULL;
}

// Doc in parent
void
SoX3DSwitch::doAction(SoAction * action)
{
  if (!this->getChosenChild()) return;
  const int index = this->whichChoice.getValue();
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
SoX3DSwitch::callback(SoCallbackAction * action)
{
  SoX3DSwitch::doAction(action);
}

// Doc in parent
void
SoX3DSwitch::GLRenderBelowPath(SoGLRenderAction * action)
{
  SoX3DSwitch::doAction(action);
}

// Doc in parent
void
SoX3DSwitch::GLRenderInPath(SoGLRenderAction * action)
{
  SoX3DSwitch::doAction(action);
}

// Doc in parent
void
SoX3DSwitch::getBoundingBox(SoGetBoundingBoxAction * action)
{
  SoX3DSwitch::doAction(action);
}

// Doc in parent
void
SoX3DSwitch::handleEvent(SoHandleEventAction * action)
{
  SoX3DSwitch::doAction(action);
}

// Doc in parent
void
SoX3DSwitch::rayPick(SoRayPickAction * action)
{
  SoX3DSwitch::doAction(action);
}

// Doc in parent
void
SoX3DSwitch::search(SoSearchAction * action)
{
  if (action->isSearchingAll()) {
    inherited::search(action);
    return;
  }
  SoNode::search(action);
  if (!action->isFound()) SoX3DSwitch::doAction(action);
}

// Doc in parent
void
SoX3DSwitch::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoX3DSwitch::doAction(action);
}

// Doc in parent
void
SoX3DSwitch::audioRender(SoAudioRenderAction * action)
{
  SoX3DSwitch::doAction(action);
}

#endif // HAVE_X3D
