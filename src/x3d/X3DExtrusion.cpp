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
  \class SoX3DExtrusion SoX3DExtrusion.h Inventor/X3Dnodes/SoX3DExtrusion.h
  \brief The SoX3DExtrusion class is the X3D Extrusion node.

  \ingroup coin_X3Dnodes

  A shape made by moving a curve along another one. See ISO/IEC 19775-1, 13.3.5.

  If there are fewer scales or orientations than points in the spine, the last one is
  used for the rest. In texture coordinates, the lengths of the curves are used.
*/

/*!
  \var SoSFBool SoX3DExtrusion::beginCap
  Whether there is a surface at the beginning.
*/

/*!
  \var SoSFBool SoX3DExtrusion::ccw
  Whether the front is outside if the cross section is counterclockwise, seen from the
  end.
*/

/*!
  \var SoSFBool SoX3DExtrusion::convex
  Whether the cross section is convex.
*/

/*!
  \var SoSFFloat SoX3DExtrusion::creaseAngle
  The surface is smooth between faces with a smaller angle than this.
*/

/*!
  \var SoMFVec2f SoX3DExtrusion::crossSection
  The curve which is moved along the spine, in the plane y = 0.
*/

/*!
  \var SoSFBool SoX3DExtrusion::endCap
  Whether there is a surface at the end.
*/

/*!
  \var SoMFRotation SoX3DExtrusion::orientation
  How the cross section is turned at each point of the spine.
*/

/*!
  \var SoMFVec2f SoX3DExtrusion::scale
  How the cross section is scaled at each point of the spine.
*/

/*!
  \var SoMFVec2f SoX3DExtrusion::set_crossSection
  Event which sets \a crossSection.
*/

/*!
  \var SoMFRotation SoX3DExtrusion::set_orientation
  Event which sets \a orientation.
*/

/*!
  \var SoMFVec2f SoX3DExtrusion::set_scale
  Event which sets \a scale.
*/

/*!
  \var SoMFVec3f SoX3DExtrusion::set_spine
  Event which sets \a spine.
*/

/*!
  \var SoSFBool SoX3DExtrusion::solid
  Whether only the front is visible. Default value is \c TRUE.
*/

/*!
  \var SoMFVec3f SoX3DExtrusion::spine
  The points the cross section is moved through.
*/

#include <Inventor/X3Dnodes/SoX3DExtrusion.h>

#include <algorithm>
#include <cmath>
#include <vector>

#include <Inventor/SbBox2f.h>
#include <Inventor/SbRotation.h>
#include <Inventor/errors/SoDebugError.h>

#include "x3d/SoX3DInputFieldsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DOwnCoordinatesP.h"

// Small files can have very many points otherwise.
static const double MAXPOINTS = 1e6;

class SoX3DExtrusionP : public SoX3DInputFields, public SoX3DOwnCoordinates {
public:
  SoX3DExtrusionP(void) : columns(0), rows(0), closed(FALSE), joined(FALSE) { }

  // The axes of the cross section at a point.
  struct Plane { SbVec3f x, y, z; };
  static void getPlanes(const SbVec3f * spine, const int num, std::vector<Plane> & planes);
  void build(const SoX3DExtrusion * node);

  int columns; // points in the cross section
  int rows;    // points in the spine
  SbBool closed; // the cross section ends where it begins
  SbBool joined; // so does the spine, with the same cross section
};

#define PRIVATE(obj) ((obj)->pimpl)

// SbVec3f::normalize() has a warning if the length is zero.
static SbBool
make_unit(SbVec3f & v)
{
  const float length = v.length();
  if (!(length > 0.0f)) return FALSE;
  v /= length;
  return TRUE;
}

void
SoX3DExtrusionP::getPlanes(const SbVec3f * spine, const int num, std::vector<Plane> & planes)
{
  // Points which are at the same place have the same plane.
  std::vector<SbVec3f> points;
  std::vector<int> which(num);
  for (int i = 0; i < num; i++) {
    if (i == 0 || spine[i] != spine[i - 1]) points.push_back(spine[i]);
    which[i] = int(points.size()) - 1;
  }
  const int last = int(points.size()) - 1;
  const Plane standard = { SbVec3f(1.0f, 0.0f, 0.0f), SbVec3f(0.0f, 1.0f, 0.0f), SbVec3f(0.0f, 0.0f, 1.0f) };
  std::vector<Plane> found(points.size(), standard);
  if (last > 0) {
    const SbBool isclosed = last > 1 && points[0] == points[last];
    std::vector<char> hasz(points.size(), 0);
    int first = -1; // with a z axis
    for (int i = 0; i <= last; i++) {
      const SbBool end = (i == 0 || i == last) && !isclosed;
      const SbVec3f & previous = points[i > 0 ? i - 1 : isclosed ? last - 1 : 0];
      const SbVec3f & next = points[i < last ? i + 1 : isclosed ? 1 : last];
      SbVec3f y = next - previous;
      if (!make_unit(y)) { // it goes back the same way
        y = next - points[i];
        (void) make_unit(y);
      }
      found[i].y = y;
      if (end) continue;
      SbVec3f a = next - points[i], b = previous - points[i];
      if (!make_unit(a) || !make_unit(b)) continue;
      SbVec3f z = a.cross(b);
      if (z.length() < 1e-5f) continue; // on a line
      (void) make_unit(z);
      found[i].z = z;
      hasz[i] = 1;
      if (first < 0) first = i;
    }
    if (first < 0) {
      const SbRotation rotation(standard.y, found[0].y);
      for (int i = 0; i <= last; i++) {
        rotation.multVec(standard.x, found[i].x);
        rotation.multVec(standard.y, found[i].y);
        rotation.multVec(standard.z, found[i].z);
      }
    }
    else {
      for (int i = 0; i < first; i++) found[i].z = found[first].z;
      for (int i = first + 1; i <= last; i++) {
        if (!hasz[i]) found[i].z = found[i - 1].z;
        else if (found[i].z.dot(found[i - 1].z) < 0.0f) found[i].z.negate();
      }
      if (isclosed) found[last].z = found[0].z;
      for (int i = 0; i <= last; i++) {
        Plane & plane = found[i];
        plane.x = plane.y.cross(plane.z);
        if (!make_unit(plane.x)) {
          // The z axis is from another point, and is not in this plane.
          plane.x = plane.y.cross(std::fabs(plane.y[0]) < 0.9f ? standard.x : standard.z);
          (void) make_unit(plane.x);
        }
        plane.z = plane.x.cross(plane.y);
      }
    }
  }
  planes.resize(num);
  for (int i = 0; i < num; i++) planes[i] = found[which[i]];
}

void
SoX3DExtrusionP::build(const SoX3DExtrusion * node)
{
  this->valid = TRUE;
  this->columns = node->crossSection.getNum();
  this->rows = node->spine.getNum();
  if (double(this->columns) * this->rows > MAXPOINTS) {
    SoDebugError::postWarning("SoX3DExtrusion", "There are too many points, %d x %d.", this->columns, this->rows);
    this->columns = 0;
  }
  if (this->columns < 2 || this->rows < 2) this->columns = this->rows = 0;
  const int num = this->columns * this->rows;
  this->coord->point.setNum(num + 2 * this->columns);
  this->texcoord->point.setNum(num + 2 * this->columns);
  if (num == 0) return;

  const SbVec2f * section = node->crossSection.getValues(0);
  const SbVec3f * spine = node->spine.getValues(0);
  std::vector<Plane> planes;
  getPlanes(spine, this->rows, planes);

  std::vector<float> s(this->columns, 0.0f), t(this->rows, 0.0f);
  SbBox2f box;
  for (int i = 0; i < this->columns; i++) {
    box.extendBy(section[i]);
    if (i > 0) s[i] = s[i - 1] + (section[i] - section[i - 1]).length();
  }
  for (int j = 1; j < this->rows; j++) t[j] = t[j - 1] + (spine[j] - spine[j - 1]).length();
  const float slength = s.back() > 0.0f ? s.back() : 1.0f, tlength = t.back() > 0.0f ? t.back() : 1.0f;
  const SbVec2f boxsize = box.getMax() - box.getMin();
  const float largest = SbMax(boxsize[0], boxsize[1]) > 0.0f ? SbMax(boxsize[0], boxsize[1]) : 1.0f;

  SbVec3f * coords = this->coord->point.startEditing();
  SbVec2f * texcoords = this->texcoord->point.startEditing();
  const int numscales = node->scale.getNum(), numorientations = node->orientation.getNum();
  for (int j = 0; j < this->rows; j++) {
    const SbVec2f scale = numscales ? node->scale[SbMin(j, numscales - 1)] : SbVec2f(1.0f, 1.0f);
    const SbRotation rotation = numorientations ? node->orientation[SbMin(j, numorientations - 1)] : SbRotation::identity();
    for (int i = 0; i < this->columns; i++) {
      SbVec3f p(section[i][0] * scale[0], 0.0f, section[i][1] * scale[1]);
      rotation.multVec(p, p);
      coords[j * this->columns + i] = spine[j] + planes[j].x * p[0] + planes[j].y * p[1] + planes[j].z * p[2];
      texcoords[j * this->columns + i].setValue(s[i] / slength, t[j] / tlength);
    }
  }
  // The caps have their own points, so that the edges are sharp.
  for (int i = 0; i < this->columns; i++) {
    coords[num + i] = coords[i];
    coords[num + this->columns + i] = coords[num - this->columns + i];
    texcoords[num + i] = texcoords[num + this->columns + i] = (section[i] - box.getMin()) / largest;
  }
  this->closed = this->columns > 2 && section[0] == section[this->columns - 1];
  this->joined = this->rows > 2 && std::equal(coords, coords + this->columns, coords + num - this->columns);
  this->coord->point.finishEditing();
  this->texcoord->point.finishEditing();
}

SO_NODE_SOURCE(SoX3DExtrusion);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DExtrusion::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DExtrusion);
}

/*!
  Constructor.
*/
SoX3DExtrusion::SoX3DExtrusion(void)
{
  PRIVATE(this) = new SoX3DExtrusionP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DExtrusion);
  SO_X3D_ADD_FIELDS_Extrusion();
  PRIVATE(this)->add(&this->set_crossSection, &this->crossSection);
  PRIVATE(this)->add(&this->set_orientation, &this->orientation);
  PRIVATE(this)->add(&this->set_scale, &this->scale);
  PRIVATE(this)->add(&this->set_spine, &this->spine);
}

/*!
  Destructor.
*/
SoX3DExtrusion::~SoX3DExtrusion()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DExtrusion::getProperties(Properties & properties)
{
  if (!PRIVATE(this)->valid) PRIVATE(this)->build(this);
  properties.coord = PRIVATE(this)->coord;
  properties.color = properties.normal = NULL;
  properties.texcoord = PRIVATE(this)->texcoord;
  properties.ccw = this->ccw.getValue();
  properties.solid = this->solid.getValue();
}

// Doc in parent
void
SoX3DExtrusion::createFaces(SoX3DMesh & mesh)
{
  const int columns = PRIVATE(this)->columns, rows = PRIVATE(this)->rows, num = columns * rows;
  // Where the ends of the curves meet, the same points are used for normals which
  // are smooth.
  const int lastcolumn = PRIVATE(this)->closed ? columns - 1 : -1;
  const int lastrow = PRIVATE(this)->joined ? rows - 1 : -1;
  for (int j = 0; j + 1 < rows; j++) {
    for (int i = 0; i + 1 < columns; i++) {
      const int places[4][2] = { { i, j }, { i + 1, j }, { i + 1, j + 1 }, { i, j + 1 } };
      SoX3DMesh::Corner corners[4];
      for (int k = 0; k < 4; k++) {
        const int column = places[k][0], row = places[k][1];
        corners[k].coord = (row == lastrow ? 0 : row) * columns + (column == lastcolumn ? 0 : column);
        corners[k].texcoord = row * columns + column;
        corners[k].color = corners[k].normal = 0;
      }
      mesh.addFace(corners, 4, TRUE);
    }
  }
  const int numcap = PRIVATE(this)->closed ? columns - 1 : columns;
  for (int cap = 0; cap < 2 && numcap > 2; cap++) {
    if (!(cap ? this->endCap : this->beginCap).getValue()) continue;
    std::vector<SoX3DMesh::Corner> corners(numcap);
    for (int i = 0; i < numcap; i++) {
      corners[i].coord = corners[i].texcoord = num + cap * columns + (cap ? i : numcap - 1 - i);
      corners[i].color = corners[i].normal = 0;
    }
    mesh.addFace(&corners[0], numcap);
  }
  mesh.end(TRUE, this->creaseAngle.getValue(), this->convex.getValue());
}

// Doc in parent
void
SoX3DExtrusion::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

// Doc in parent
void
SoX3DExtrusion::notify(SoNotList * list)
{
  PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
