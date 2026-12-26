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
