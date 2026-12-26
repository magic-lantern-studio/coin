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
  \class SoX3DTransformationNode SoX3DTransformationNode.h Inventor/X3Dnodes/SoX3DTransformationNode.h
  \brief The SoX3DTransformationNode class is for X3D grouping nodes which transform their children.

  \ingroup coin_X3Dnodes

  The base class of grouping nodes with a coordinate system of their own.
  Subclasses implement makeMatrix().
*/

#include <Inventor/X3Dnodes/SoX3DTransformationNode.h>

#include <Inventor/SbMatrix.h>
#include <Inventor/actions/SoAudioRenderAction.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/misc/SoState.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DTransformationNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTransformationNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DTransformationNode);
}

/*!
  Constructor.
*/
SoX3DTransformationNode::SoX3DTransformationNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTransformationNode);
}

/*!
  Destructor.
*/
SoX3DTransformationNode::~SoX3DTransformationNode()
{
}

/*!
  \fn SbMatrix SoX3DTransformationNode::makeMatrix(SoState * state) const
  Implemented in subclasses to return the transformation from the coordinate
  system of the children. The \a state is \c NULL if there is none.
*/

void
SoX3DTransformationNode::applyMatrix(SoState * state)
{
  if (!state->isElementEnabled(SoModelMatrixElement::getClassStackIndex())) return;
  const SbMatrix matrix = this->makeMatrix(state);
  if (matrix != SbMatrix::identity()) SoModelMatrixElement::mult(state, this, matrix);
}

// Doc in parent
void
SoX3DTransformationNode::doAction(SoAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::doAction(action);
  state->pop();
}

// Doc in parent
void
SoX3DTransformationNode::callback(SoCallbackAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::callback(action);
  state->pop();
}

// Doc in parent
void
SoX3DTransformationNode::getBoundingBox(SoGetBoundingBoxAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::getBoundingBox(action);
  state->pop();
}

// Doc in parent
void
SoX3DTransformationNode::rayPick(SoRayPickAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::rayPick(action);
  state->pop();
}

// Doc in parent
void
SoX3DTransformationNode::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::getPrimitiveCount(action);
  state->pop();
}

// Doc in parent
void
SoX3DTransformationNode::audioRender(SoAudioRenderAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::audioRender(action);
  state->pop();
}

// Doc in parent
void
SoX3DTransformationNode::GLRenderBelowPath(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::GLRenderBelowPath(action);
  state->pop();
}

// Doc in parent
void
SoX3DTransformationNode::GLRenderInPath(SoGLRenderAction * action)
{
  // The parent class calls GLRenderBelowPath() at the end of the path, which
  // applies the matrix itself.
  if (action->getCurPathCode() != SoAction::IN_PATH) {
    this->GLRenderBelowPath(action);
    return;
  }
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::GLRenderInPath(action);
  state->pop();
}

// Doc in parent
void
SoX3DTransformationNode::getMatrix(SoGetMatrixAction * action)
{
  const SbMatrix matrix = this->makeMatrix(NULL);
  action->getMatrix().multLeft(matrix);
  action->getInverse().multRight(matrix.inverse());
  inherited::getMatrix(action);
}

#endif // HAVE_X3D
