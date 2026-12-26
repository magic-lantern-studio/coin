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
  \class SoX3DArcClose2D SoX3DArcClose2D.h Inventor/X3Dnodes/SoX3DArcClose2D.h
  \brief The SoX3DArcClose2D class is the X3D ArcClose2D node.

  \ingroup coin_X3Dnodes

  A filled part of a circle in the plane z = 0, which is a whole one if both angles are the
  same. The number of lines does not depend on the complexity in the state. See ISO/IEC
  19775-1, 14.3.2.
*/

/*!
  \var SoSFString SoX3DArcClose2D::closureType
  "PIE" if the ends of the arc are connected to the center, or "CHORD" if they are
  connected to each other.
*/

/*!
  \var SoSFFloat SoX3DArcClose2D::endAngle
  Where the arc ends, in radians. The angle is counterclockwise from the x axis.
*/

/*!
  \var SoSFFloat SoX3DArcClose2D::radius
  The radius of the circle.
*/

/*!
  \var SoSFBool SoX3DArcClose2D::solid
  Whether it can only be seen from the front.
*/

/*!
  \var SoSFFloat SoX3DArcClose2D::startAngle
  Where the arc starts.
*/

#include <Inventor/X3Dnodes/SoX3DArcClose2D.h>

#include "x3d/SoX3DArcP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DOwnCoordinatesP.h"

SO_NODE_SOURCE(SoX3DArcClose2D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DArcClose2D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DArcClose2D);
}

/*!
  Constructor.
*/
SoX3DArcClose2D::SoX3DArcClose2D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DArcClose2D);
  SO_X3D_ADD_FIELDS_ArcClose2D();
  this->own = new SoX3DOwnCoordinates;
}

/*!
  Destructor.
*/
SoX3DArcClose2D::~SoX3DArcClose2D()
{
  delete this->own;
}

// Doc in parent
void
SoX3DArcClose2D::getProperties(Properties & properties)
{
  if (!this->own->valid) {
    std::vector<SbVec2f> points;
    const SbBool whole = SoX3DArc::add(points, this->radius.getValue(), this->startAngle.getValue(), this->endAngle.getValue());
    if (whole && !points.empty()) points.pop_back(); // the same as the first one
    else if (!whole && this->closureType.getValue() != "CHORD") points.push_back(SbVec2f(0.0f, 0.0f));
    this->own->set(points.empty() ? NULL : &points[0], int(points.size()));
  }
  properties.coord = this->own->coord;
  properties.color = properties.normal = NULL;
  properties.texcoord = this->own->texcoord;
  properties.ccw = TRUE;
  properties.solid = this->solid.getValue();
}

// Doc in parent
void
SoX3DArcClose2D::createFaces(SoX3DMesh & mesh)
{
  std::vector<SoX3DMesh::Corner> corners(mesh.coords.size());
  for (size_t i = 0; i < corners.size(); i++) {
    corners[i].coord = corners[i].texcoord = int(i);
    corners[i].color = corners[i].normal = 0;
  }
  if (corners.size() > 2) mesh.addFace(&corners[0], int(corners.size()));
  mesh.end(FALSE, 0.0f, FALSE);
}

// Doc in parent
void
SoX3DArcClose2D::notify(SoNotList * list)
{
  this->own->valid = FALSE;
  inherited::notify(list);
}

#endif // HAVE_X3D
