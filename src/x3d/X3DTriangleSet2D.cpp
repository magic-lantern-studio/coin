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
  \class SoX3DTriangleSet2D SoX3DTriangleSet2D.h Inventor/X3Dnodes/SoX3DTriangleSet2D.h
  \brief The SoX3DTriangleSet2D class is the X3D TriangleSet2D node.

  \ingroup coin_X3Dnodes

  Triangles in the plane z = 0. See ISO/IEC 19775-1, 14.3.8.

  An image covers all of the triangles once.
*/

/*!
  \var SoSFBool SoX3DTriangleSet2D::solid
  Whether only the front is visible. Default value is \c FALSE.
*/

/*!
  \var SoMFVec2f SoX3DTriangleSet2D::vertices
  The corners, with three for each triangle.
*/

#include <Inventor/X3Dnodes/SoX3DTriangleSet2D.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DOwnCoordinatesP.h"

SO_NODE_SOURCE(SoX3DTriangleSet2D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTriangleSet2D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTriangleSet2D);
}

/*!
  Constructor.
*/
SoX3DTriangleSet2D::SoX3DTriangleSet2D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTriangleSet2D);
  SO_X3D_ADD_FIELDS_TriangleSet2D();
  this->own = new SoX3DOwnCoordinates;
}

/*!
  Destructor.
*/
SoX3DTriangleSet2D::~SoX3DTriangleSet2D()
{
  delete this->own;
}

// Doc in parent
void
SoX3DTriangleSet2D::getProperties(Properties & properties)
{
  if (!this->own->valid) this->own->set(this->vertices.getValues(0), this->vertices.getNum());
  properties.coord = this->own->coord;
  properties.color = properties.normal = NULL;
  properties.texcoord = this->own->texcoord;
  properties.ccw = TRUE;
  properties.solid = this->solid.getValue();
}

// Doc in parent
void
SoX3DTriangleSet2D::createFaces(SoX3DMesh & mesh)
{
  for (int i = 0; i + 2 < mesh.source.numcoords; i += 3) {
    // The front is in the direction of the z axis for both orders.
    const SbVec3f a = mesh.coords[i + 1] - mesh.coords[i], b = mesh.coords[i + 2] - mesh.coords[i];
    const SbBool turned = a[0] * b[1] < a[1] * b[0];
    mesh.addTriangle(i, i + (turned ? 2 : 1), i + (turned ? 1 : 2));
  }
  mesh.end(FALSE, 0.0f, TRUE);
}

// Doc in parent
void
SoX3DTriangleSet2D::notify(SoNotList * list)
{
  this->own->valid = FALSE;
  inherited::notify(list);
}

#endif // HAVE_X3D
