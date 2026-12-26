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
