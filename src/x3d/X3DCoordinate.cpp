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
  \class SoX3DCoordinate SoX3DCoordinate.h Inventor/X3Dnodes/SoX3DCoordinate.h
  \brief The SoX3DCoordinate class is the X3D Coordinate node.

  \ingroup coin_X3Dnodes

  A set of 3D coordinates, for the \a coord field of geometry nodes. See
  ISO/IEC 19775-1, 11.4.4.
*/

/*!
  \var SoSFNode SoX3DCoordinate::metadata
  Information about the node.
*/

/*!
  \var SoMFVec3f SoX3DCoordinate::point
  The coordinates.
*/

#include <Inventor/X3Dnodes/SoX3DCoordinate.h>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoPickAction.h>
#include <Inventor/elements/SoCoordinateElement.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DCoordinate);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DCoordinate::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DCoordinate);
}

/*!
  Constructor.
*/
SoX3DCoordinate::SoX3DCoordinate(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DCoordinate);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_Coordinate();
}

/*!
  Destructor.
*/
SoX3DCoordinate::~SoX3DCoordinate()
{
}

// Doc in parent
void
SoX3DCoordinate::doAction(SoAction * action)
{
  SoCoordinateElement::set3(action->getState(), this,
                            this->point.getNum(), this->point.getValues(0));
}

// Doc in parent
void
SoX3DCoordinate::GLRender(SoGLRenderAction * action)
{
  SoX3DCoordinate::doAction(action);
}

// Doc in parent
void
SoX3DCoordinate::callback(SoCallbackAction * action)
{
  SoX3DCoordinate::doAction(action);
}

// Doc in parent
void
SoX3DCoordinate::getBoundingBox(SoGetBoundingBoxAction * action)
{
  SoX3DCoordinate::doAction(action);
}

// Doc in parent
void
SoX3DCoordinate::pick(SoPickAction * action)
{
  SoX3DCoordinate::doAction(action);
}

// Doc in parent
void
SoX3DCoordinate::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoX3DCoordinate::doAction(action);
}

#endif // HAVE_X3D
