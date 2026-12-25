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
  \class SoX3DTextureTransform3D SoX3DTextureTransform3D.h Inventor/X3Dnodes/SoX3DTextureTransform3D.h
  \brief The SoX3DTextureTransform3D class is the X3D TextureTransform3D node.

  \ingroup coin_X3Dnodes

  The coordinates are moved, then rotated around the center, and then scaled around it,
  as for SoX3DTextureTransform. See ISO/IEC 19775-1, 33.4.7.
*/

/*!
  \var SoSFNode SoX3DTextureTransform3D::metadata
  Information about the node.
*/

/*!
  \var SoSFVec3f SoX3DTextureTransform3D::center
  The point which the rotation and the scale do not move.
*/

/*!
  \var SoSFRotation SoX3DTextureTransform3D::rotation
  The rotation of the coordinates.
*/

/*!
  \var SoSFVec3f SoX3DTextureTransform3D::scale
  Factors for the coordinates.
*/

/*!
  \var SoSFVec3f SoX3DTextureTransform3D::translation
  What is added to the coordinates.
*/

#include <Inventor/X3Dnodes/SoX3DTextureTransform3D.h>

#include <Inventor/SbMatrix.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoPickAction.h>
#include <Inventor/elements/SoMultiTextureMatrixElement.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DTextureUnitsP.h"

SO_NODE_SOURCE(SoX3DTextureTransform3D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTextureTransform3D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTextureTransform3D);
}

/*!
  Constructor.
*/
SoX3DTextureTransform3D::SoX3DTextureTransform3D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTextureTransform3D);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_TextureTransform3D();
}

/*!
  Destructor.
*/
SoX3DTextureTransform3D::~SoX3DTextureTransform3D()
{
}

SbMatrix
SoX3DTextureTransform3D::makeMatrix(void) const
{
  const SbVec3f c = this->center.getValue();
  SbMatrix matrix, next;
  matrix.setTranslate(this->translation.getValue() + c);
  next.setRotate(this->rotation.getValue());
  matrix.multRight(next);
  next.setScale(this->scale.getValue());
  matrix.multRight(next);
  next.setTranslate(-c);
  matrix.multRight(next);
  return matrix;
}

// Doc in parent
void
SoX3DTextureTransform3D::doAction(SoAction * action)
{
  SoState * state = action->getState();
  SoMultiTextureMatrixElement::mult(state, this, SoX3DTextureUnits::get(state), this->makeMatrix());
}

// Doc in parent
void
SoX3DTextureTransform3D::GLRender(SoGLRenderAction * action)
{
  SoX3DTextureTransform3D::doAction(action);
}

// Doc in parent
void
SoX3DTextureTransform3D::callback(SoCallbackAction * action)
{
  SoX3DTextureTransform3D::doAction(action);
}

// Doc in parent
void
SoX3DTextureTransform3D::pick(SoPickAction * action)
{
  SoX3DTextureTransform3D::doAction(action);
}

// Doc in parent
void
SoX3DTextureTransform3D::getMatrix(SoGetMatrixAction * action)
{
  const SbMatrix matrix = this->makeMatrix();
  action->getTextureMatrix().multLeft(matrix);
  action->getTextureInverse().multRight(matrix.inverse());
}

#endif // HAVE_X3D
