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
  \class SoX3DTextureTransformMatrix3D SoX3DTextureTransformMatrix3D.h Inventor/X3Dnodes/SoX3DTextureTransformMatrix3D.h
  \brief The SoX3DTextureTransformMatrix3D class is the X3D TextureTransformMatrix3D node.

  \ingroup coin_X3Dnodes

  The coordinates are multiplied with a matrix. As in other X3D nodes, a translation is
  in its last four numbers. See ISO/IEC 19775-1, 33.4.6.
*/

/*!
  \var SoSFNode SoX3DTextureTransformMatrix3D::metadata
  Information about the node.
*/

/*!
  \var SoSFMatrix SoX3DTextureTransformMatrix3D::matrix
  The matrix.
*/

#include <Inventor/X3Dnodes/SoX3DTextureTransformMatrix3D.h>

#include <Inventor/SbMatrix.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoPickAction.h>
#include <Inventor/elements/SoMultiTextureMatrixElement.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DTextureUnitsP.h"

SO_NODE_SOURCE(SoX3DTextureTransformMatrix3D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTextureTransformMatrix3D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTextureTransformMatrix3D);
}

/*!
  Constructor.
*/
SoX3DTextureTransformMatrix3D::SoX3DTextureTransformMatrix3D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTextureTransformMatrix3D);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_TextureTransformMatrix3D();
}

/*!
  Destructor.
*/
SoX3DTextureTransformMatrix3D::~SoX3DTextureTransformMatrix3D()
{
}

SbMatrix
SoX3DTextureTransformMatrix3D::makeMatrix(void) const
{
  return this->matrix.getValue();
}

// Doc in parent
void
SoX3DTextureTransformMatrix3D::doAction(SoAction * action)
{
  SoState * state = action->getState();
  SoMultiTextureMatrixElement::mult(state, this, SoX3DTextureUnits::get(state), this->makeMatrix());
}

// Doc in parent
void
SoX3DTextureTransformMatrix3D::GLRender(SoGLRenderAction * action)
{
  SoX3DTextureTransformMatrix3D::doAction(action);
}

// Doc in parent
void
SoX3DTextureTransformMatrix3D::callback(SoCallbackAction * action)
{
  SoX3DTextureTransformMatrix3D::doAction(action);
}

// Doc in parent
void
SoX3DTextureTransformMatrix3D::pick(SoPickAction * action)
{
  SoX3DTextureTransformMatrix3D::doAction(action);
}

// Doc in parent
void
SoX3DTextureTransformMatrix3D::getMatrix(SoGetMatrixAction * action)
{
  const SbMatrix matrix = this->makeMatrix();
  action->getTextureMatrix().multLeft(matrix);
  if (matrix.det4() != 0.0f) action->getTextureInverse().multRight(matrix.inverse());
}

#endif // HAVE_X3D
