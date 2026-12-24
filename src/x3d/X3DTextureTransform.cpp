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
  \class SoX3DTextureTransform SoX3DTextureTransform.h Inventor/X3Dnodes/SoX3DTextureTransform.h
  \brief The SoX3DTextureTransform class is the X3D TextureTransform node.

  \ingroup coin_X3Dnodes

  A 2D transformation of texture coordinates, for the \a textureTransform field
  of SoX3DAppearance. As it applies to the coordinates and not to the texture,
  the texture appears to be transformed the opposite way. See ISO/IEC 19775-1,
  18.4.10.
*/

/*!
  \var SoSFNode SoX3DTextureTransform::metadata
  Information about the node.
*/

/*!
  \var SoSFVec2f SoX3DTextureTransform::center
  The center of rotation and scaling.
*/

/*!
  \var SoSFFloat SoX3DTextureTransform::rotation
  The angle to rotate, in radians.
*/

/*!
  \var SoSFVec2f SoX3DTextureTransform::scale
  The scale factors.
*/

/*!
  \var SoSFVec2f SoX3DTextureTransform::translation
  The distance to move.
*/

#include <Inventor/X3Dnodes/SoX3DTextureTransform.h>

#include <cmath>

#include <Inventor/SbMatrix.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoPickAction.h>
#include <Inventor/elements/SoMultiTextureMatrixElement.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DTextureUnitsP.h"

SO_NODE_SOURCE(SoX3DTextureTransform);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTextureTransform::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTextureTransform);
}

/*!
  Constructor.
*/
SoX3DTextureTransform::SoX3DTextureTransform(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTextureTransform);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_TextureTransform();
}

/*!
  Destructor.
*/
SoX3DTextureTransform::~SoX3DTextureTransform()
{
}

// The specification gives Tc' = -C * S * R * C * T * Tc for column vectors.
// Matrices here are for row vectors, so the same product is built from the
// right hand side.
SbMatrix
SoX3DTextureTransform::makeMatrix(void) const
{
  const SbVec2f c = this->center.getValue();
  const SbVec2f s = this->scale.getValue();
  const SbVec2f t = this->translation.getValue() + c;
  const float cosa = std::cos(this->rotation.getValue());
  const float sina = std::sin(this->rotation.getValue());

  SbMatrix matrix = SbMatrix::identity();
  matrix[0][0] = cosa * s[0];
  matrix[0][1] = sina * s[1];
  matrix[1][0] = -sina * s[0];
  matrix[1][1] = cosa * s[1];
  matrix[3][0] = (t[0] * cosa - t[1] * sina) * s[0] - c[0];
  matrix[3][1] = (t[0] * sina + t[1] * cosa) * s[1] - c[1];
  return matrix;
}

// Doc in parent
void
SoX3DTextureTransform::doAction(SoAction * action)
{
  SoState * state = action->getState();
  SoMultiTextureMatrixElement::mult(state, this, SoX3DTextureUnits::get(state), this->makeMatrix());
}

// Doc in parent
void
SoX3DTextureTransform::GLRender(SoGLRenderAction * action)
{
  SoX3DTextureTransform::doAction(action);
}

// Doc in parent
void
SoX3DTextureTransform::callback(SoCallbackAction * action)
{
  SoX3DTextureTransform::doAction(action);
}

// Doc in parent
void
SoX3DTextureTransform::pick(SoPickAction * action)
{
  SoX3DTextureTransform::doAction(action);
}

// Doc in parent
void
SoX3DTextureTransform::getMatrix(SoGetMatrixAction * action)
{
  const SbMatrix matrix = this->makeMatrix();
  action->getTextureMatrix().multLeft(matrix);
  action->getTextureInverse().multRight(matrix.inverse());
}

#endif // HAVE_X3D
