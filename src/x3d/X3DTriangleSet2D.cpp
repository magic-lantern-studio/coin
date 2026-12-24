/**************************************************************************\
 * Copyright (c) Kongsberg Oil & Gas Technologies AS
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *
 * Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the following disclaimer.
 *
 * Redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the distribution.
 *
 * Neither the name of the copyright holder nor the names of its
 * contributors may be used to endorse or promote products derived from
 * this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
\**************************************************************************/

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
