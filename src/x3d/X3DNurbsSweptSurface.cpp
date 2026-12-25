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
  \class SoX3DNurbsSweptSurface SoX3DNurbsSweptSurface.h Inventor/X3Dnodes/SoX3DNurbsSweptSurface.h
  \brief The SoX3DNurbsSweptSurface class is the X3D NurbsSweptSurface node.

  \ingroup coin_X3Dnodes

  A surface which is made by moving a cross section along a path. See ISO/IEC 19775-1, 27.4.11.

  The cross section is turned in the same way as that of an SoX3DExtrusion node. For a closed cross section, the front is its outside.
  For another one it is the same side as for an SoX3DExtrusion node. The direction of the path does not matter. There are no caps.
*/

/*!
  \var SoSFNode SoX3DNurbsSweptSurface::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DNurbsSweptSurface::ccw
  With \c FALSE, the front and the back are exchanged.
*/

/*!
  \var SoSFNode SoX3DNurbsSweptSurface::crossSectionCurve
  The cross section, as an SoX3DNurbsCurve2D or SoX3DContourPolyline2D node.
*/

/*!
  \var SoSFBool SoX3DNurbsSweptSurface::solid
  Whether only the front is visible. Default value is \c TRUE.
*/

/*!
  \var SoSFNode SoX3DNurbsSweptSurface::trajectoryCurve
  The path, as an SoX3DNurbsCurve node.
*/

#include <Inventor/X3Dnodes/SoX3DNurbsSweptSurface.h>

#include <algorithm>
#include <cmath>
#include <mutex>
#include <vector>

#include <Inventor/X3Dnodes/SoX3DCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DNormal.h>
#include <Inventor/X3Dnodes/SoX3DNurbsCurve.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DNurbsP.h"

class SoX3DNurbsSweptSurfaceP {
public:
  SoX3DNurbsSweptSurfaceP(void) : valid(FALSE) { }
  void build(const SoX3DNurbsSweptSurface * node);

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

// The area inside the cross section, which is negative if it is clockwise.
static double
get_area(const SoX3DNurbsPath & path)
{
  double area = 0.0;
  for (size_t i = 0; i < path.steps.size(); i++) {
    const SbVec3d a = path.points[path.steps[i].first].place - path.points[0].place, b = path.points[path.steps[i].second].place - path.points[0].place;
    area += (a[0] * b[1] - a[1] * b[0]) / 2.0;
  }
  return area;
}

// The planes are those of 13.3.5.2, but with the exact directions of the curve.
static void
get_frames(const SoX3DNurbsPath & path, std::vector<SoX3DNurbsShape::Frame> & frames)
{
  struct Place { SbVec3d in, out, y, z; };
  std::vector<Place> places;
  std::vector<int> which;
  for (size_t i = 0; i < path.points.size(); i++) {
    const SbVec3d direction = get_unit(path.points[i].direction);
    if (path.points[i].same == int(i)) {
      const Place place = { direction, direction, direction, SbVec3d(0.0, 0.0, 0.0) };
      places.push_back(place);
    }
    else places.back().out = direction;
    which.push_back(int(places.size()) - 1);
  }
  const int last = int(places.size()) - 1;
  if (path.closed) {
    places[0].in = places[last].in;
    places[last].out = places[0].out;
  }
  int first = -1; // with a z axis
  for (int i = 0; i <= last; i++) {
    Place & place = places[i];
    place.y = get_unit(place.in + place.out);
    if (place.y.length() == 0.0) place.y = place.out; // it goes back the same way
    if (place.y.length() == 0.0 && i > 0) place.y = places[i - 1].y;
  }
  for (int i = last - 1; i >= 0; i--) if (places[i].y.length() == 0.0) places[i].y = places[i + 1].y;
  for (int i = 0; i <= last; i++) {
    Place & place = places[i];
    if (!path.closed && (i == 0 || i == last)) continue;
    const SbVec3d z = places[i > 0 ? i - 1 : last - 1].out.cross(places[i < last ? i + 1 : 1].in);
    if (z.length() < 1e-6) continue; // on a line
    place.z = get_unit(z);
    if (first < 0) first = i;
  }
  const SbVec3d xaxis(1.0, 0.0, 0.0), yaxis(0.0, 1.0, 0.0), zaxis(0.0, 0.0, 1.0);
  if (first < 0) {
    // The shortest turn from the y axis to the direction of the line.
    const SbVec3d & y = places[0].y;
    const SbVec3d axis = yaxis.cross(y);
    const double cosine = y[1];
    SbVec3d z = zaxis;
    if (axis.length() > 1e-9) z = zaxis * cosine + axis.cross(zaxis) + axis * (axis.dot(zaxis) / (1.0 + SbMax(cosine, -1.0 + 1e-12)));
    else if (cosine < 0.0) z = -zaxis;
    for (int i = 0; i <= last; i++) places[i].z = z;
  }
  else {
    for (int i = 0; i < first; i++) places[i].z = places[first].z;
    for (int i = first + 1; i <= last; i++) {
      if (places[i].z.length() == 0.0) places[i].z = places[i - 1].z;
      else if (places[i].z.dot(places[i - 1].z) < 0.0) places[i].z.negate();
    }
    if (path.closed) places[last].z = places[0].z;
  }
  frames.resize(path.points.size());
  for (size_t i = 0; i < frames.size(); i++) {
    const Place & place = places[which[i]];
    SbVec3d x = get_unit(place.y.cross(place.z));
    if (x.length() == 0.0) x = get_unit(place.y.cross(std::fabs(place.y[0]) < 0.9 ? xaxis : zaxis));
    frames[i].origin = path.points[i].place;
    frames[i].x = x;
    frames[i].y = x.cross(place.y);
  }
}

void
SoX3DNurbsSweptSurfaceP::build(const SoX3DNurbsSweptSurface * node)
{
  SoNode * curve = node->trajectoryCurve.getValue();
  SoX3DNurbsPath section, path;
  if (!curve || !curve->isOfType(SoX3DNurbsCurve::getClassTypeId()) ||
      !section.set(node->crossSectionCurve.getValue(), TRUE) || !path.set(curve, TRUE)) return;
  std::vector<SoX3DNurbsShape::Frame> frames;
  get_frames(path, frames);
  SbBool reversed = section.closed && get_area(section) > 0.0;
  if (!node->ccw.getValue()) reversed = !reversed;
  this->shape.sweep(section, path, frames, reversed);
}

SO_NODE_SOURCE(SoX3DNurbsSweptSurface);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNurbsSweptSurface::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DNurbsSweptSurface);
}

/*!
  Constructor.
*/
SoX3DNurbsSweptSurface::SoX3DNurbsSweptSurface(void)
{
  PRIVATE(this) = new SoX3DNurbsSweptSurfaceP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNurbsSweptSurface);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_NurbsSweptSurface();
}

/*!
  Destructor.
*/
SoX3DNurbsSweptSurface::~SoX3DNurbsSweptSurface()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DNurbsSweptSurface::getProperties(Properties & properties)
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
SoX3DNurbsSweptSurface::createFaces(SoX3DMesh & mesh)
{
  PRIVATE(this)->shape.addTo(mesh);
}

// Doc in parent
void
SoX3DNurbsSweptSurface::notify(SoNotList * list)
{
  PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
