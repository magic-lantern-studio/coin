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
