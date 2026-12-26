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
