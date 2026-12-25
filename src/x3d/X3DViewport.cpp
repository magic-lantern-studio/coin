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
  \class SoX3DViewport SoX3DViewport.h Inventor/X3Dnodes/SoX3DViewport.h
  \brief The SoX3DViewport class is the X3D Viewport node.

  \ingroup coin_X3Dnodes

  Limits what is drawn to a part of the window. See ISO/IEC 19775-1, 35.4.3.

  As a group, it hides all of its children which is outside of the boundary, and does not change
  where they are. What is hidden can not be picked.

  In the \a viewport field of an SoX3DLayer it sets the part of the window which is for that
  layer. The view is fitted into it, so that several layers can show the same objects from
  different directions next to each other. The children are not used then.
*/

/*!
  \var SoMFFloat SoX3DViewport::clipBoundary
  The left, right, bottom and top of the part, as fractions of all that is drawn on.
*/

#include <Inventor/X3Dnodes/SoX3DViewport.h>

#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/misc/SoState.h>

#include "x3d/SoX3DLayoutElementP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DViewport);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DViewport::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DViewport);
}

/*!
  Constructor.
*/
SoX3DViewport::SoX3DViewport(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DViewport);
  SO_X3D_ADD_FIELDS_Viewport();
}

/*!
  Destructor.
*/
SoX3DViewport::~SoX3DViewport()
{
}

// Doc in parent
void
SoX3DViewport::GLRenderBelowPath(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  state->push();
  SoX3DLayoutElement::clip(state, this->clipBoundary);
  {
    const SoX3DLayoutElement::Scissor scissor(state);
    inherited::GLRenderBelowPath(action);
  }
  state->pop();
}

// Doc in parent
void
SoX3DViewport::GLRenderInPath(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  state->push();
  SoX3DLayoutElement::clip(state, this->clipBoundary);
  {
    const SoX3DLayoutElement::Scissor scissor(state);
    inherited::GLRenderInPath(action);
  }
  state->pop();
}

// Doc in parent
void
SoX3DViewport::rayPick(SoRayPickAction * action)
{
  SoState * state = action->getState();
  state->push();
  SoX3DLayoutElement::clip(state, this->clipBoundary);
  if (SoX3DLayoutElement::isPickInside(action)) inherited::rayPick(action);
  state->pop();
}

#endif // HAVE_X3D
