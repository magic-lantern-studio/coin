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
  \class SoX3DPolyline2D SoX3DPolyline2D.h Inventor/X3Dnodes/SoX3DPolyline2D.h
  \brief The SoX3DPolyline2D class is the X3D Polyline2D node.

  \ingroup coin_X3Dnodes

  A line through points in the plane z = 0. See ISO/IEC 19775-1, 14.3.5.
*/

/*!
  \var SoMFVec2f SoX3DPolyline2D::lineSegments
  The points the line goes through.
*/

#include <Inventor/X3Dnodes/SoX3DPolyline2D.h>

#include "x3d/SoX3DArcP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DOwnCoordinatesP.h"

SO_NODE_SOURCE(SoX3DPolyline2D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DPolyline2D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DPolyline2D);
}

/*!
  Constructor.
*/
SoX3DPolyline2D::SoX3DPolyline2D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DPolyline2D);
  SO_X3D_ADD_FIELDS_Polyline2D();
  this->own = new SoX3DOwnCoordinates;
}

/*!
  Destructor.
*/
SoX3DPolyline2D::~SoX3DPolyline2D()
{
  delete this->own;
}

// Doc in parent
void
SoX3DPolyline2D::getProperties(Properties & properties)
{
  if (!this->own->valid) this->own->set(this->lineSegments.getValues(0), this->lineSegments.getNum());
  properties.coord = this->own->coord;
  properties.color = NULL;
}

// Doc in parent
void
SoX3DPolyline2D::createLines(SoX3DPolylines & lines)
{
  SoX3DArc::addLine(lines);
}

// Doc in parent
void
SoX3DPolyline2D::notify(SoNotList * list)
{
  this->own->valid = FALSE;
  inherited::notify(list);
}

#endif // HAVE_X3D
