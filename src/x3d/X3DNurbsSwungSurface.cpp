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
  \class SoX3DNurbsSwungSurface SoX3DNurbsSwungSurface.h Inventor/X3Dnodes/SoX3DNurbsSwungSurface.h
  \brief The SoX3DNurbsSwungSurface class is the X3D NurbsSwungSurface node.

  \ingroup coin_X3Dnodes

  A surface which is made by moving an upright profile along a path in the xz plane. See ISO/IEC 19775-1, 27.4.12.

  The profile keeps its shape and its size. It is at a right angle to the path, with positive distances on the outside of it. If the path is
  counterclockwise when it is seen from above, the front is the side which faces away from the axis, and otherwise the
  other one. The direction of the profile does not matter. For a closed profile, the outside of it is the front instead.
*/

/*!
  \var SoSFNode SoX3DNurbsSwungSurface::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DNurbsSwungSurface::ccw
  With \c FALSE, the front and the back are exchanged.
*/

/*!
  \var SoSFNode SoX3DNurbsSwungSurface::profileCurve
  The cross section, as an SoX3DNurbsCurve2D or SoX3DContourPolyline2D node. The first coordinate is the distance from the path, and the second one the height.
*/

/*!
  \var SoSFBool SoX3DNurbsSwungSurface::solid
  Whether only the front is visible. Default value is \c TRUE.
*/

/*!
  \var SoSFNode SoX3DNurbsSwungSurface::trajectoryCurve
  The path in the xz plane, as an SoX3DNurbsCurve2D or SoX3DContourPolyline2D node. The coordinates are x and z.
*/

#include <Inventor/X3Dnodes/SoX3DNurbsSwungSurface.h>

#include <algorithm>
#include <cmath>
#include <mutex>
#include <vector>

#include <Inventor/X3Dnodes/SoX3DCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DNormal.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DNurbsP.h"

class SoX3DNurbsSwungSurfaceP {
public:
  SoX3DNurbsSwungSurfaceP(void) : valid(FALSE) { }
  void build(const SoX3DNurbsSwungSurface * node);

  std::mutex mutex;
  SoX3DNurbsShape shape;
  SbBool valid;
};

#define PRIVATE(obj) ((obj)->pimpl)

// SbVec3d::normalize() has a warning if the length is zero.
static SbVec3d
get_unit(const SbVec3d & v)
{
  const double length = v.length();
  return length > 0.0 ? v / length : SbVec3d(0.0, 0.0, 0.0);
}

// Twice the area between the curve and the line from its end to its start.
static double
get_area(const SoX3DNurbsPath & path)
{
  double area = 0.0;
  const SbVec3d & origin = path.points[0].place;
  for (size_t i = 0; i < path.steps.size(); i++) {
    const SbVec3d a = path.points[path.steps[i].first].place - origin, b = path.points[path.steps[i].second].place - origin;
    area += a[0] * b[1] - a[1] * b[0];
  }
  return area;
}

void
SoX3DNurbsSwungSurfaceP::build(const SoX3DNurbsSwungSurface * node)
{
  SoX3DNurbsPath profile, path;
  if (!profile.set(node->profileCurve.getValue(), TRUE) || !path.set(node->trajectoryCurve.getValue(), TRUE)) return;

  // The x axis goes to the right and the z axis down when this is seen from above, so a positive area is clockwise.
  double pathsize = 0.0;
  for (size_t i = 0; i < path.points.size(); i++) pathsize = SbMax(pathsize, (path.points[i].place - path.points[0].place).length());
  const SbBool clockwise = get_area(path) > 1e-9 * pathsize * pathsize;
  const SbVec3d up(0.0, 1.0, 0.0);
  const int num = int(path.points.size());
  std::vector<SbVec3d> outward(num);
  for (int i = 0; i < num; i++) {
    const SbVec3d & direction = path.points[i].direction;
    outward[i] = get_unit(SbVec3d(direction[0], 0.0, direction[1]).cross(up)) * (clockwise ? -1.0 : 1.0);
    if (outward[i].length() == 0.0 && i > 0) outward[i] = outward[i - 1];
  }
  for (int i = num - 2; i >= 0; i--) if (outward[i].length() == 0.0) outward[i] = outward[i + 1];
  // At an edge of the path, the profile is in the middle between both sides.
  const auto join = [&](const int a, const int b) {
    const SbVec3d middle = get_unit(outward[a] + outward[b]);
    if (middle.length() > 0.0) outward[a] = outward[b] = middle;
  };
  for (int i = 0; i < num; i++) if (path.points[i].same != i) join(path.points[i].same, i);
  if (path.closed) join(0, num - 1);
  std::vector<SoX3DNurbsShape::Frame> frames(num);
  for (int i = 0; i < num; i++) {
    const SbVec3d & place = path.points[i].place;
    const SoX3DNurbsShape::Frame frame = { SbVec3d(place[0], 0.0, place[1]), outward[i], up };
    frames[i] = frame;
  }

  // Which side of the profile is outside: right of it if it goes up, or if it is around a counterclockwise area.
  double size = 0.0;
  for (size_t i = 0; i < profile.points.size(); i++) size = SbMax(size, (profile.points[i].place - profile.points[0].place).length());
  const SbVec3d way = profile.points.back().place - profile.points.front().place;
  const double area = get_area(profile);
  SbBool right = way[0] <= 0.0;
  if (!profile.closed && std::fabs(way[1]) > 1e-6 * size) right = way[1] > 0.0;
  else if (std::fabs(area) > 1e-6 * size * size) right = area > 0.0;
  // The surface is seen from the left of the profile if the path is counterclockwise.
  SbBool reversed = right;
  if (clockwise) reversed = !reversed;                    // the path goes the other way, on the same outside
  if (clockwise && !profile.closed) reversed = !reversed; // and the front is inside
  if (!node->ccw.getValue()) reversed = !reversed;
  this->shape.sweep(profile, path, frames, reversed);
}

SO_NODE_SOURCE(SoX3DNurbsSwungSurface);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNurbsSwungSurface::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DNurbsSwungSurface);
}

/*!
  Constructor.
*/
SoX3DNurbsSwungSurface::SoX3DNurbsSwungSurface(void)
{
  PRIVATE(this) = new SoX3DNurbsSwungSurfaceP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNurbsSwungSurface);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_NurbsSwungSurface();
}

/*!
  Destructor.
*/
SoX3DNurbsSwungSurface::~SoX3DNurbsSwungSurface()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DNurbsSwungSurface::getProperties(Properties & properties)
{
  const std::lock_guard<std::mutex> lock(PRIVATE(this)->mutex);
  if (!PRIVATE(this)->valid) {
    PRIVATE(this)->valid = TRUE;
    PRIVATE(this)->shape.clear();
    PRIVATE(this)->build(this);
    this->invalidateMesh();
  }
  properties.coord = PRIVATE(this)->shape.coord;
  properties.color = NULL;
  properties.normal = PRIVATE(this)->shape.normal;
  properties.texcoord = PRIVATE(this)->shape.texcoord;
  properties.ccw = !PRIVATE(this)->shape.isReversed();
  properties.solid = this->solid.getValue();
}

// Doc in parent
void
SoX3DNurbsSwungSurface::createFaces(SoX3DMesh & mesh)
{
  PRIVATE(this)->shape.addTo(mesh);
}

// Doc in parent
void
SoX3DNurbsSwungSurface::notify(SoNotList * list)
{
  PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
