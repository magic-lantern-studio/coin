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
  \class SoX3DGeoElevationGrid SoX3DGeoElevationGrid.h Inventor/X3Dnodes/SoX3DGeoElevationGrid.h
  \brief The SoX3DGeoElevationGrid class is the X3D GeoElevationGrid node.

  \ingroup coin_X3Dnodes

  A terrain, with heights on a regular grid of geographic coordinates. See ISO/IEC 19775-1, 25.3.2.

  The height of \a geoGridOrigin is added to all of the heights. The standard does not say what that is for. If
  there are not enough heights, only the rows which are complete are used. A grid with geocentric
  coordinates is not drawn, as it has no directions for the spacing.

  See SoX3DGeoCoordinate for the coordinates.
*/

/*!
  \var SoSFNode SoX3DGeoElevationGrid::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DGeoElevationGrid::ccw
  Whether the front is up. Default value is \c TRUE.
*/

/*!
  \var SoSFNode SoX3DGeoElevationGrid::color
  The colors, if any.
*/

/*!
  \var SoSFBool SoX3DGeoElevationGrid::colorPerVertex
  Whether there is a color for each vertex, and not for each quadrilateral.
*/

/*!
  \var SoSFDouble SoX3DGeoElevationGrid::creaseAngle
  Generated normals are smooth between faces with a smaller angle than this.
*/

/*!
  \var SoSFVec3d SoX3DGeoElevationGrid::geoGridOrigin
  The south-west corner.
*/

/*!
  \var SoSFNode SoX3DGeoElevationGrid::geoOrigin
  An SoX3DGeoOrigin node, or \c NULL. Deprecated, see SoX3DGeoOrigin.
*/

/*!
  \var SoMFString SoX3DGeoElevationGrid::geoSystem
  The spatial reference frame of the geographic coordinates. See SoX3DGeoCoordinate.
*/

/*!
  \var SoMFDouble SoX3DGeoElevationGrid::height
  The heights from west to east, with the row in the south first.
*/

/*!
  \var SoSFNode SoX3DGeoElevationGrid::normal
  The normals. If \c NULL, they are generated.
*/

/*!
  \var SoSFBool SoX3DGeoElevationGrid::normalPerVertex
  Whether there is a normal for each vertex, and not for each quadrilateral.
*/

/*!
  \var SoMFDouble SoX3DGeoElevationGrid::set_height
  Event which sets \a height.
*/

/*!
  \var SoSFBool SoX3DGeoElevationGrid::solid
  Whether only the front is visible. Default value is \c TRUE.
*/

/*!
  \var SoSFNode SoX3DGeoElevationGrid::texCoord
  The texture coordinates. If \c NULL, the image covers all of the grid once.
*/

/*!
  \var SoSFInt32 SoX3DGeoElevationGrid::xDimension
  The number of heights from west to east.
*/

/*!
  \var SoSFDouble SoX3DGeoElevationGrid::xSpacing
  The distance between them, in degrees or meters.
*/

/*!
  \var SoSFFloat SoX3DGeoElevationGrid::yScale
  A factor for the heights.
*/

/*!
  \var SoSFInt32 SoX3DGeoElevationGrid::zDimension
  The number of heights from south to north.
*/

/*!
  \var SoSFDouble SoX3DGeoElevationGrid::zSpacing
  The distance between them, in degrees or meters.
*/

#include <Inventor/X3Dnodes/SoX3DGeoElevationGrid.h>

#include <mutex>

#include <Inventor/X3Dnodes/SoX3DGeoCoordinate.h>
#include <Inventor/errors/SoDebugError.h>

#include "x3d/SoX3DGeoP.h"
#include "x3d/SoX3DInputFieldsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

class SoX3DGeoElevationGridP : public SoX3DInputFields {
public:
  SoX3DGeoElevationGridP(void) : coord(new SoX3DGeoCoordinate), valid(FALSE), columns(0), rows(0) {
    this->coord->ref();
  }
  ~SoX3DGeoElevationGridP() { this->coord->unref(); }

  SoX3DGeoCoordinate * coord; // made from the heights
  void update(const SoX3DGeoElevationGrid * node);

  std::mutex mutex;
  SbBool valid;
  int columns;
  int rows;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DGeoElevationGrid);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGeoElevationGrid::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DGeoElevationGrid);
}

/*!
  Constructor.
*/
SoX3DGeoElevationGrid::SoX3DGeoElevationGrid(void)
{
  PRIVATE(this) = new SoX3DGeoElevationGridP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGeoElevationGrid);
  SO_X3D_ADD_FIELDS_GeoElevationGrid();
  PRIVATE(this)->add(&this->set_height, &this->height);
}

/*!
  Destructor.
*/
SoX3DGeoElevationGrid::~SoX3DGeoElevationGrid()
{
  delete PRIVATE(this);
}

void
SoX3DGeoElevationGridP::update(const SoX3DGeoElevationGrid * node)
{
  const std::lock_guard<std::mutex> lock(this->mutex);
  if (this->valid) return;
  this->valid = TRUE;
  const int numheights = node->height.getNum();
  int numcolumns = SbMax(node->xDimension.getValue(), 0);
  int numrows = SbMax(node->zDimension.getValue(), 0);
  if (numcolumns > 0 && numrows > numheights / numcolumns) {
    numrows = numheights / numcolumns;
    SoDebugError::postWarning("SoX3DGeoElevationGrid", "There are only %d heights, for a grid of %d x %d.",
                              numheights, numcolumns, node->zDimension.getValue());
  }
  const SoX3DGeo geo(node->geoSystem, node->geoOrigin);
  if (geo.getType() == SoX3DGeo::GC && numcolumns > 0 && numrows > 0) {
    SoDebugError::postWarning("SoX3DGeoElevationGrid", "The geoSystem must be \"GD\" or \"UTM\".");
    numcolumns = 0;
  }
  if (numcolumns < 2 || numrows < 2) numcolumns = numrows = 0;
  this->columns = numcolumns;
  this->rows = numrows;

  this->coord->geoSystem = node->geoSystem;
  this->coord->geoOrigin = node->geoOrigin.getValue();
  SoMFVec3d & point = this->coord->point;
  point.setNum(numcolumns * numrows);
  SbVec3d * points = point.startEditing();
  const double * heights = node->height.getValues(0);
  const SbVec3d origin = node->geoGridOrigin.getValue();
  const double east = node->xSpacing.getValue(), north = node->zSpacing.getValue(), scale = node->yScale.getValue();
  for (int j = 0; j < numrows; j++) {
    for (int i = 0; i < numcolumns; i++) {
      points[j * numcolumns + i] = geo.move(origin, i * east, j * north, heights[j * numcolumns + i] * scale);
    }
  }
  point.finishEditing();
}

/*!
  Returns what must be added to the coordinates the grid is drawn with. See SoX3DGeoCoordinate::getOffset().
*/
const SbVec3d &
SoX3DGeoElevationGrid::getOffset(void)
{
  PRIVATE(this)->update(this);
  return PRIVATE(this)->coord->getOffset();
}

// Doc in parent
void
SoX3DGeoElevationGrid::getProperties(Properties & properties)
{
  PRIVATE(this)->update(this);
  properties.coord = PRIVATE(this)->coord;
  properties.color = this->color.getValue();
  properties.normal = this->normal.getValue();
  properties.texcoord = this->texCoord.getValue();
  properties.ccw = this->ccw.getValue();
  properties.solid = this->solid.getValue();
}

// Doc in parent
void
SoX3DGeoElevationGrid::createFaces(SoX3DMesh & mesh)
{
  const int columns = PRIVATE(this)->columns, rows = PRIVATE(this)->rows;
  const SbBool colorpervertex = this->colorPerVertex.getValue();
  const SbBool normalpervertex = this->normalPerVertex.getValue();
  for (int j = 0; j + 1 < rows; j++) {
    for (int i = 0; i + 1 < columns; i++) {
      // The seam is from the first corner to the opposite one. The rows go to the north.
      const int first = j * columns + i, face = j * (columns - 1) + i;
      const int indices[] = { first, first + 1, first + columns + 1, first + columns };
      SoX3DMesh::Corner corners[4];
      for (int k = 0; k < 4; k++) {
        corners[k].coord = corners[k].texcoord = indices[k];
        corners[k].color = colorpervertex ? indices[k] : face;
        corners[k].normal = normalpervertex ? indices[k] : face;
      }
      mesh.addFace(corners, 4);
    }
  }
  mesh.end(normalpervertex, float(this->creaseAngle.getValue()), TRUE);

  // The default texture coordinates are not those of other geometry.
  if (int(mesh.texcoords.size()) == columns * rows) {
    for (int k = 0; k < columns * rows; k++) {
      mesh.texcoords[k].setValue(float(k % columns) / (columns - 1), float(k / columns) / (rows - 1));
    }
  }
}

// Doc in parent
void
SoX3DGeoElevationGrid::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

// Doc in parent
void
SoX3DGeoElevationGrid::notify(SoNotList * list)
{
  PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
