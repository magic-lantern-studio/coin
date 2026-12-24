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
