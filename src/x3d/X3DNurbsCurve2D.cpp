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
  \class SoX3DNurbsCurve2D SoX3DNurbsCurve2D.h Inventor/X3Dnodes/SoX3DNurbsCurve2D.h
  \brief The SoX3DNurbsCurve2D class is the X3D NurbsCurve2D node.

  \ingroup coin_X3Dnodes

  A NURBS curve with two dimensions, as a part of an SoX3DContour2D node, or for an SoX3DNurbsSweptSurface or
  SoX3DNurbsSwungSurface node. See ISO/IEC 19775-1, 27.4.5, and SoX3DNurbsCurve.
*/

/*!
  \var SoSFBool SoX3DNurbsCurve2D::closed
  Whether the curve is smooth where it meets itself. This needs the same control points at both ends, without other weights
  than one near them, and periodic knots, or none.
*/

/*!
  \var SoMFDouble SoX3DNurbsCurve2D::knot
  The knots, in ascending order. There is one for each control point, and as many more as the order. If the number is not right, a uniform vector is used.
*/

/*!
  \var SoSFInt32 SoX3DNurbsCurve2D::order
  The degree plus one. It can be from 2 to 32.
*/

/*!
  \var SoSFInt32 SoX3DNurbsCurve2D::tessellation
  How many steps the curve is drawn with. A negative number is multiplied with the number of control points. With 0, Coin chooses it.
*/

/*!
  \var SoMFDouble SoX3DNurbsCurve2D::weight
  The weight of each control point. If there are not enough, all of them are one.
*/

#include <Inventor/X3Dnodes/SoX3DNurbsCurve2D.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DNurbsCurve2D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNurbsCurve2D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DNurbsCurve2D);
}

/*!
  Constructor.
*/
SoX3DNurbsCurve2D::SoX3DNurbsCurve2D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNurbsCurve2D);
  SO_X3D_ADD_FIELDS_NurbsCurve2D();
}

/*!
  Destructor.
*/
SoX3DNurbsCurve2D::~SoX3DNurbsCurve2D()
{
}

#endif // HAVE_X3D
