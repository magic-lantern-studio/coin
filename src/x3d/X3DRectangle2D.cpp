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
  \class SoX3DRectangle2D SoX3DRectangle2D.h Inventor/X3Dnodes/SoX3DRectangle2D.h
  \brief The SoX3DRectangle2D class is the X3D Rectangle2D node.

  \ingroup coin_X3Dnodes

  A rectangle in the plane z = 0, with its center at 0 0. See ISO/IEC 19775-1,
  14.3.7.
*/

/*!
  \var SoSFVec2f SoX3DRectangle2D::size
  The width and height. Default value is 2 2.
*/

/*!
  \var SoSFBool SoX3DRectangle2D::solid
  Whether only the front is visible. Default value is \c FALSE.
*/

#include <Inventor/X3Dnodes/SoX3DRectangle2D.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DOwnCoordinatesP.h"

SO_NODE_SOURCE(SoX3DRectangle2D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DRectangle2D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DRectangle2D);
}

/*!
  Constructor.
*/
SoX3DRectangle2D::SoX3DRectangle2D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DRectangle2D);
  SO_X3D_ADD_FIELDS_Rectangle2D();
  this->own = new SoX3DOwnCoordinates;
}

/*!
  Destructor.
*/
SoX3DRectangle2D::~SoX3DRectangle2D()
{
  delete this->own;
}

// Doc in parent
void
SoX3DRectangle2D::getProperties(Properties & properties)
{
  if (!this->own->valid) {
    const SbVec2f half = this->size.getValue() * 0.5f;
    const SbVec2f points[] = { -half, SbVec2f(half[0], -half[1]), half, SbVec2f(-half[0], half[1]) };
    this->own->set(points, 4);
  }
  properties.coord = this->own->coord;
  properties.color = properties.normal = NULL;
  properties.texcoord = this->own->texcoord;
  properties.ccw = TRUE;
  properties.solid = this->solid.getValue();
}

// Doc in parent
void
SoX3DRectangle2D::createFaces(SoX3DMesh & mesh)
{
  const SoX3DMesh::Corner corners[] = { { 0, 0, 0, 0 }, { 1, 0, 0, 1 }, { 2, 0, 0, 2 }, { 3, 0, 0, 3 } };
  mesh.addFace(corners, 4);
  mesh.end(FALSE, 0.0f, TRUE);
}

// Doc in parent
void
SoX3DRectangle2D::notify(SoNotList * list)
{
  this->own->valid = FALSE;
  inherited::notify(list);
}

#endif // HAVE_X3D
