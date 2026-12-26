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
  \class SoX3DContourPolyline2D SoX3DContourPolyline2D.h Inventor/X3Dnodes/SoX3DContourPolyline2D.h
  \brief The SoX3DContourPolyline2D class is the X3D ContourPolyline2D node.

  \ingroup coin_X3Dnodes

  Lines between points, as a part of an SoX3DContour2D node. See ISO/IEC 19775-1, 27.4.2.

  It can also be the curve of an SoX3DNurbsSweptSurface or SoX3DNurbsSwungSurface node.
*/

#include <Inventor/X3Dnodes/SoX3DContourPolyline2D.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DContourPolyline2D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DContourPolyline2D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DContourPolyline2D);
}

/*!
  Constructor.
*/
SoX3DContourPolyline2D::SoX3DContourPolyline2D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DContourPolyline2D);
  SO_X3D_ADD_FIELDS_ContourPolyline2D();
}

/*!
  Destructor.
*/
SoX3DContourPolyline2D::~SoX3DContourPolyline2D()
{
}

#endif // HAVE_X3D
