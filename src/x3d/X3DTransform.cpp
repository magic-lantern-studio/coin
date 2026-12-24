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
  \class SoX3DTransform SoX3DTransform.h Inventor/X3Dnodes/SoX3DTransform.h
  \brief The SoX3DTransform class is the X3D Transform node.

  \ingroup coin_X3Dnodes

  A group with its own coordinate system. The transformation works as documented
  for SoTransform, and only affects the children. See ISO/IEC 19775-1, 10.4.4.
*/

/*!
  \var SoSFVec3f SoX3DTransform::center
  The center of rotation and scaling.
*/

/*!
  \var SoSFRotation SoX3DTransform::rotation
  The rotation, done after scaling.
*/

/*!
  \var SoSFVec3f SoX3DTransform::scale
  The scale factors. They should be larger than 0.
*/

/*!
  \var SoSFRotation SoX3DTransform::scaleOrientation
  A rotation of the coordinate system in which scaling is done.
*/

/*!
  \var SoSFVec3f SoX3DTransform::translation
  The distance to move, done after rotation.
*/

#include <Inventor/X3Dnodes/SoX3DTransform.h>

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

SO_NODE_SOURCE(SoX3DTransform);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTransform::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTransform);
}

/*!
  Constructor.
*/
SoX3DTransform::SoX3DTransform(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTransform);
  SO_X3D_ADD_FIELDS_Transform();
}

/*!
  Destructor.
*/
SoX3DTransform::~SoX3DTransform()
{
}

SbMatrix
SoX3DTransform::makeMatrix(void) const
{
  SbMatrix matrix;
  matrix.setTransform(this->translation.getValue(), this->rotation.getValue(),
                      this->scale.getValue(), this->scaleOrientation.getValue(),
                      this->center.getValue());
  return matrix;
}

void
SoX3DTransform::applyMatrix(SoState * state)
{
  if (!state->isElementEnabled(SoModelMatrixElement::getClassStackIndex())) return;
  const SbMatrix matrix = this->makeMatrix();
  if (matrix != SbMatrix::identity()) SoModelMatrixElement::mult(state, this, matrix);
}

// Doc in parent
void
SoX3DTransform::doAction(SoAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::doAction(action);
  state->pop();
}

// Doc in parent
void
SoX3DTransform::callback(SoCallbackAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::callback(action);
  state->pop();
}

// Doc in parent
void
SoX3DTransform::getBoundingBox(SoGetBoundingBoxAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::getBoundingBox(action);
  state->pop();
}

// Doc in parent
void
SoX3DTransform::rayPick(SoRayPickAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::rayPick(action);
  state->pop();
}

// Doc in parent
void
SoX3DTransform::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::getPrimitiveCount(action);
  state->pop();
}

// Doc in parent
void
SoX3DTransform::audioRender(SoAudioRenderAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::audioRender(action);
  state->pop();
}

// Doc in parent
void
SoX3DTransform::GLRenderBelowPath(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::GLRenderBelowPath(action);
  state->pop();
}

// Doc in parent
void
SoX3DTransform::GLRenderInPath(SoGLRenderAction * action)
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
SoX3DTransform::getMatrix(SoGetMatrixAction * action)
{
  const SbMatrix matrix = this->makeMatrix();
  action->getMatrix().multLeft(matrix);
  action->getInverse().multRight(matrix.inverse());
  inherited::getMatrix(action);
}

#endif // HAVE_X3D
