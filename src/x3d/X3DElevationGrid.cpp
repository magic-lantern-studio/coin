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
  \class SoX3DElevationGrid SoX3DElevationGrid.h Inventor/X3Dnodes/SoX3DElevationGrid.h
  \brief The SoX3DElevationGrid class is the X3D ElevationGrid node.

  \ingroup coin_X3Dnodes

  A terrain, with heights on a regular grid. See ISO/IEC 19775-1, 13.3.4.

  If there are not enough heights, only the rows which are complete are used.
*/

/*!
  \var SoMFNode SoX3DElevationGrid::attrib
  Values for the vertices which are used by shaders, as nodes which are derived from
  SoX3DVertexAttributeNode.
*/

/*!
  \var SoSFBool SoX3DElevationGrid::ccw
  Whether the front is up. Default value is \c TRUE.
*/

/*!
  \var SoSFNode SoX3DElevationGrid::color
  The colors, if any.
*/

/*!
  \var SoSFBool SoX3DElevationGrid::colorPerVertex
  Whether there is a color for each vertex, and not for each quadrilateral.
*/

/*!
  \var SoSFFloat SoX3DElevationGrid::creaseAngle
  Generated normals are smooth between faces with a smaller angle than this.
*/

/*!
  \var SoSFNode SoX3DElevationGrid::fogCoord
  Fog coordinates. Not used yet.
*/

/*!
  \var SoMFFloat SoX3DElevationGrid::height
  The heights, with those for the first row in the x direction first.
*/

/*!
  \var SoSFNode SoX3DElevationGrid::normal
  The normals. If \c NULL, they are generated.
*/

/*!
  \var SoSFBool SoX3DElevationGrid::normalPerVertex
  Whether there is a normal for each vertex, and not for each quadrilateral.
*/

/*!
  \var SoMFFloat SoX3DElevationGrid::set_height
  Event which sets \a height.
*/

/*!
  \var SoSFBool SoX3DElevationGrid::solid
  Whether only the front is visible. Default value is \c TRUE.
*/

/*!
  \var SoSFNode SoX3DElevationGrid::texCoord
  The texture coordinates. If \c NULL, the image covers all of the grid once.
*/

/*!
  \var SoSFInt32 SoX3DElevationGrid::xDimension
  The number of heights in the x direction.
*/

/*!
  \var SoSFFloat SoX3DElevationGrid::xSpacing
  The distance between heights in the x direction.
*/

/*!
  \var SoSFInt32 SoX3DElevationGrid::zDimension
  The number of heights in the z direction.
*/

/*!
  \var SoSFFloat SoX3DElevationGrid::zSpacing
  The distance between heights in the z direction.
*/

#include <Inventor/X3Dnodes/SoX3DElevationGrid.h>

#include <Inventor/X3Dnodes/SoX3DCoordinate.h>
#include <Inventor/errors/SoDebugError.h>

#include "x3d/SoX3DInputFieldsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

class SoX3DElevationGridP : public SoX3DInputFields {
public:
  SoX3DElevationGridP(void) : coord(new SoX3DCoordinate), valid(FALSE), columns(0), rows(0) {
    this->coord->ref();
  }
  ~SoX3DElevationGridP() { this->coord->unref(); }

  SoX3DCoordinate * coord; // made from the heights
  SbBool valid;
  int columns;
  int rows;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DElevationGrid);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DElevationGrid::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DElevationGrid);
}

/*!
  Constructor.
*/
SoX3DElevationGrid::SoX3DElevationGrid(void)
{
  PRIVATE(this) = new SoX3DElevationGridP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DElevationGrid);
  SO_X3D_ADD_FIELDS_ElevationGrid();
  PRIVATE(this)->add(&this->set_height, &this->height);
}

/*!
  Destructor.
*/
SoX3DElevationGrid::~SoX3DElevationGrid()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DElevationGrid::getProperties(Properties & properties)
{
  if (!PRIVATE(this)->valid) {
    PRIVATE(this)->valid = TRUE;
    const int numheights = this->height.getNum();
    int columns = SbMax(this->xDimension.getValue(), 0);
    int rows = SbMax(this->zDimension.getValue(), 0);
    if (columns > 0 && rows > numheights / columns) {
      rows = numheights / columns;
      SoDebugError::postWarning("SoX3DElevationGrid", "There are only %d heights, for a grid of %d x %d.",
                                numheights, columns, this->zDimension.getValue());
    }
    if (columns < 2 || rows < 2) columns = rows = 0;
    PRIVATE(this)->columns = columns;
    PRIVATE(this)->rows = rows;

    SoMFVec3f & point = PRIVATE(this)->coord->point;
    point.setNum(columns * rows);
    SbVec3f * points = point.startEditing();
    const float * heights = this->height.getValues(0);
    const float xspacing = this->xSpacing.getValue(), zspacing = this->zSpacing.getValue();
    for (int j = 0; j < rows; j++) {
      for (int i = 0; i < columns; i++) {
        points[j * columns + i].setValue(i * xspacing, heights[j * columns + i], j * zspacing);
      }
    }
    point.finishEditing();
  }
  properties.coord = PRIVATE(this)->coord;
  properties.color = this->color.getValue();
  properties.normal = this->normal.getValue();
  properties.texcoord = this->texCoord.getValue();
  properties.ccw = this->ccw.getValue();
  properties.solid = this->solid.getValue();
}

// Doc in parent
void
SoX3DElevationGrid::createFaces(SoX3DMesh & mesh)
{
  const int columns = PRIVATE(this)->columns, rows = PRIVATE(this)->rows;
  const SbBool colorpervertex = this->colorPerVertex.getValue();
  const SbBool normalpervertex = this->normalPerVertex.getValue();
  for (int j = 0; j + 1 < rows; j++) {
    for (int i = 0; i + 1 < columns; i++) {
      // The seam is from the first corner to the opposite one.
      const int first = j * columns + i, face = j * (columns - 1) + i;
      const int indices[] = { first, first + columns, first + columns + 1, first + 1 };
      SoX3DMesh::Corner corners[4];
      for (int k = 0; k < 4; k++) {
        corners[k].coord = corners[k].texcoord = indices[k];
        corners[k].color = colorpervertex ? indices[k] : face;
        corners[k].normal = normalpervertex ? indices[k] : face;
      }
      mesh.addFace(corners, 4);
    }
  }
  mesh.end(normalpervertex, this->creaseAngle.getValue(), TRUE);

  // The default texture coordinates are not those of other geometry.
  if (int(mesh.texcoords.size()) == columns * rows) {
    for (int k = 0; k < columns * rows; k++) {
      mesh.texcoords[k].setValue(float(k % columns) / (columns - 1), float(k / columns) / (rows - 1));
    }
  }
}

// Doc in parent
void
SoX3DElevationGrid::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

// Doc in parent
void
SoX3DElevationGrid::notify(SoNotList * list)
{
  PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
