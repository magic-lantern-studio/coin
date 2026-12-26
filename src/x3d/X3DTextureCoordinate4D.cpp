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
  \class SoX3DTextureCoordinate4D SoX3DTextureCoordinate4D.h Inventor/X3Dnodes/SoX3DTextureCoordinate4D.h
  \brief The SoX3DTextureCoordinate4D class is the X3D TextureCoordinate4D node.

  \ingroup coin_X3Dnodes

  Homogeneous coordinates for 3D textures: the first three are divided by the fourth one.
  See ISO/IEC 19775-1, 33.4.5.
*/

/*!
  \var SoSFNode SoX3DTextureCoordinate4D::metadata
  Information about the node.
*/

/*!
  \var SoMFVec4f SoX3DTextureCoordinate4D::point
  The coordinates.
*/

#include <Inventor/X3Dnodes/SoX3DTextureCoordinate4D.h>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoPickAction.h>
#include <Inventor/elements/SoGLMultiTextureCoordinateElement.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DTextureUnitsP.h"

SO_NODE_SOURCE(SoX3DTextureCoordinate4D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTextureCoordinate4D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTextureCoordinate4D);
}

/*!
  Constructor.
*/
SoX3DTextureCoordinate4D::SoX3DTextureCoordinate4D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTextureCoordinate4D);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_TextureCoordinate4D();
}

/*!
  Destructor.
*/
SoX3DTextureCoordinate4D::~SoX3DTextureCoordinate4D()
{
}

// Doc in parent
void
SoX3DTextureCoordinate4D::doAction(SoAction * action)
{
  SoMultiTextureCoordinateElement::set4(action->getState(), this,
                                        SoX3DTextureUnits::get(action->getState()),
                                        this->point.getNum(), this->point.getValues(0));
}

// Doc in parent
void
SoX3DTextureCoordinate4D::GLRender(SoGLRenderAction * action)
{
  // Turn off generation of texture coordinates.
  SoGLMultiTextureCoordinateElement::setTexGen(action->getState(), this,
                                               SoX3DTextureUnits::get(action->getState()), NULL);
  SoX3DTextureCoordinate4D::doAction(action);
}

// Doc in parent
void
SoX3DTextureCoordinate4D::callback(SoCallbackAction * action)
{
  SoX3DTextureCoordinate4D::doAction(action);
}

// Doc in parent
void
SoX3DTextureCoordinate4D::pick(SoPickAction * action)
{
  SoX3DTextureCoordinate4D::doAction(action);
}

// Doc in parent
void
SoX3DTextureCoordinate4D::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoX3DTextureCoordinate4D::doAction(action);
}

#endif // HAVE_X3D
