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
  std::vector<SoX3DPolylines::Vertex> vertices(lines.source.numcoords);
  for (size_t i = 0; i < vertices.size(); i++) {
    vertices[i].coord = int(i);
    vertices[i].color = 0;
  }
  if (vertices.size() > 1) lines.add(&vertices[0], int(vertices.size()));
}

// Doc in parent
void
SoX3DPolyline2D::notify(SoNotList * list)
{
  this->own->valid = FALSE;
  inherited::notify(list);
}

#endif // HAVE_X3D
