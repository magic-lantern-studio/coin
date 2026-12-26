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
  \class SoX3DCollidableShape SoX3DCollidableShape.h Inventor/X3Dnodes/SoX3DCollidableShape.h
  \brief The SoX3DCollidableShape class is the X3D CollidableShape node.

  \ingroup coin_X3Dnodes

  A shape which can collide. See ISO/IEC 19775-1, 37.4.3.

  If SoX3DShape::bboxSize is set, that box is used for collisions. Otherwise the geometry is, but not that of points and lines.
  An SoX3DBox, SoX3DSphere or SoX3DCylinder is exact, and everything else consists of triangles, which work best if they belong to
  something which does not move.
*/

/*!
  \var SoSFNode SoX3DCollidableShape::shape
  The SoX3DShape node.
*/

#include <Inventor/X3Dnodes/SoX3DCollidableShape.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DCollidableShape);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DCollidableShape::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DCollidableShape);
}

/*!
  Constructor.
*/
SoX3DCollidableShape::SoX3DCollidableShape(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DCollidableShape);
  SO_X3D_ADD_FIELDS_CollidableShape();
}

/*!
  Destructor.
*/
SoX3DCollidableShape::~SoX3DCollidableShape()
{
}

// Doc in parent
const SoSFNode &
SoX3DCollidableShape::getContent(void) const
{
  return this->shape;
}

#endif // HAVE_X3D
