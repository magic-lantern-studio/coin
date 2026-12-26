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
