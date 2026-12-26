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
  \class SoX3DTextureCoordinate SoX3DTextureCoordinate.h Inventor/X3Dnodes/SoX3DTextureCoordinate.h
  \brief The SoX3DTextureCoordinate class is the X3D TextureCoordinate node.

  \ingroup coin_X3Dnodes

  A set of 2D texture coordinates, for the \a texCoord field of geometry nodes.
  See ISO/IEC 19775-1, 18.4.7.
*/

/*!
  \var SoSFNode SoX3DTextureCoordinate::metadata
  Information about the node.
*/

/*!
  \var SoMFVec2f SoX3DTextureCoordinate::point
  The texture coordinates.
*/

#include <Inventor/X3Dnodes/SoX3DTextureCoordinate.h>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoPickAction.h>
#include <Inventor/elements/SoGLMultiTextureCoordinateElement.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DTextureUnitsP.h"

SO_NODE_SOURCE(SoX3DTextureCoordinate);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTextureCoordinate::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTextureCoordinate);
}

/*!
  Constructor.
*/
SoX3DTextureCoordinate::SoX3DTextureCoordinate(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTextureCoordinate);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_TextureCoordinate();
}

/*!
  Destructor.
*/
SoX3DTextureCoordinate::~SoX3DTextureCoordinate()
{
}

// Doc in parent
void
SoX3DTextureCoordinate::doAction(SoAction * action)
{
  SoMultiTextureCoordinateElement::set2(action->getState(), this,
                                        SoX3DTextureUnits::get(action->getState()),
                                        this->point.getNum(), this->point.getValues(0));
}

// Doc in parent
void
SoX3DTextureCoordinate::GLRender(SoGLRenderAction * action)
{
  // Turn off generation of texture coordinates.
  SoGLMultiTextureCoordinateElement::setTexGen(action->getState(), this,
                                               SoX3DTextureUnits::get(action->getState()), NULL);
  SoX3DTextureCoordinate::doAction(action);
}

// Doc in parent
void
SoX3DTextureCoordinate::callback(SoCallbackAction * action)
{
  SoX3DTextureCoordinate::doAction(action);
}

// Doc in parent
void
SoX3DTextureCoordinate::pick(SoPickAction * action)
{
  SoX3DTextureCoordinate::doAction(action);
}

// Doc in parent
void
SoX3DTextureCoordinate::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoX3DTextureCoordinate::doAction(action);
}

#endif // HAVE_X3D
