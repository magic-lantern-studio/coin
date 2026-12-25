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

#include "x3d/SoX3DPickerP.h"

#include <algorithm>
#include <cmath>

#include <Inventor/SbViewportRegion.h>
#include <Inventor/SoPath.h>
#include <Inventor/SoPrimitiveVertex.h>
#include <Inventor/X3Dnodes/SoX3DInline.h>
#include <Inventor/X3Dnodes/SoX3DPickableGroup.h>
#include <Inventor/X3Dnodes/SoX3DShape.h>
#include <Inventor/X3Dnodes/SoX3DVolumeDataNode.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>

#include "x3d/SoX3DConvexP.h"
#include "x3d/SoX3DNodeRefP.h"
#include "x3d/SoX3DWeakNodeP.h"

// More shapes than this are not used for one sensor.
static const size_t MAXOBJECTS = 10000;

// Collects the shapes in a target.
class SoX3DPicker::Collector {
public:
  Collector(const SbMatrix & place, const Filter & pickable, const std::set<const SoNode *> & parents, Objects & found)
    : matrix(place), filter(pickable), above(parents), objects(found) { }

  void apply(SoNode * target) {
    SoCallbackAction action;
    action.addPreCallback(SoX3DPickableGroup::getClassTypeId(), groupCB, this);
    action.addPreCallback(SoX3DShape::getClassTypeId(), shapeCB, this);
    action.addPreCallback(SoX3DVolumeDataNode::getClassTypeId(), shapeCB, this);
    action.apply(target);
  }

private:
  static SoCallbackAction::Response groupCB(void * closure, SoCallbackAction *, const SoNode * node) {
    return static_cast<Collector *>(closure)->filter(static_cast<const SoX3DPickableGroup *>(node)) ?
      SoCallbackAction::CONTINUE : SoCallbackAction::PRUNE;
  }
  static SoCallbackAction::Response shapeCB(void * closure, SoCallbackAction * action, const SoNode * node) {
    Collector * thisp = static_cast<Collector *>(closure);
    if (thisp->objects.size() >= MAXOBJECTS) return SoCallbackAction::ABORT;
    Object object;
    object.shape = object.reported = const_cast<SoNode *>(node);
    object.matrix = action->getModelMatrix() * thisp->matrix;
    // What is in another file, or in an instance of a prototype, is not visible for the scene.
    const SoPath * path = action->getCurPath();
    for (int i = 0; i < path->getLength(); i++) {
      SoNode * parent = path->getNode(i);
      if (thisp->above.count(parent)) continue;
      if (!parent->isOfType(SoX3DInline::getClassTypeId()) && !SoX3DInterface::find(parent, NULL)) continue;
      object.reported = parent;
      break;
    }
    thisp->objects.push_back(object);
    return SoCallbackAction::PRUNE;
  }

  const SbMatrix & matrix;
  const Filter & filter;
  const std::set<const SoNode *> & above;
  Objects & objects;
};

// An object as seen by the sensor.
class SoX3DPicker::Placed {
public:
  Placed(const Object & source, const SbMatrix & sensor) : object(source), matrix(source.matrix) {
    this->matrix.multRight(sensor.inverse());
    this->valid = !object.box.isEmpty() && std::fabs(this->matrix.det4()) > 0.0f;
    if (!this->valid) return;
    this->box = object.box;
    this->box.transform(this->matrix);
    for (int i = 0; i < 8; i++) {
      const SbVec3f & low = object.box.getMin(), & high = object.box.getMax();
      this->corners[i] = this->place(SbVec3f((i & 1 ? high : low)[0], (i & 2 ? high : low)[1], (i & 4 ? high : low)[2]));
    }
  }
  SbVec3d place(const SbVec3f & point) const {
    SbVec3f result;
    this->matrix.multVecMatrix(point, result);
    return SbVec3d(result[0], result[1], result[2]);
  }
  // Coordinates have about seven digits, so what is nearer than this touches.
  double getPrecision(const SbBox3f & other) const {
    float largest = 0.0f;
    for (int i = 0; i < 3; i++) {
      largest = SbMax(largest, SbMax(std::fabs(this->box.getMin()[i]), std::fabs(this->box.getMax()[i])));
      largest = SbMax(largest, SbMax(std::fabs(other.getMin()[i]), std::fabs(other.getMax()[i])));
    }
    return largest * 2e-6;
  }
  static SbBool isNear(const SbBox3f & a, const SbBox3f & b, const double precision) {
    if (a.isEmpty() || b.isEmpty()) return FALSE;
    for (int i = 0; i < 3; i++) {
      if (a.getMin()[i] > b.getMax()[i] + precision || b.getMin()[i] > a.getMax()[i] + precision) return FALSE;
    }
    return TRUE;
  }
  SbBool isNear(const SbBox3f & other, const double precision) const { return this->valid && isNear(this->box, other, precision); }

  const Object & object;
  SbMatrix matrix; // to the sensor
  SbBool valid;
  SbBox3f box;     // around the object
  SbVec3d corners[8];
};

// The functions of an action which are called for each primitive.
class MeshBuilder {
public:
  static void triangleCB(void * closure, SoCallbackAction * action, const SoPrimitiveVertex * a, const SoPrimitiveVertex * b, const SoPrimitiveVertex * c) {
    std::vector<SoX3DPicker::Vertex> & destination = static_cast<SoX3DPicker::Mesh *>(closure)->triangles;
    add(destination, action, a);
    add(destination, action, b);
    add(destination, action, c);
  }
  static void lineCB(void * closure, SoCallbackAction * action, const SoPrimitiveVertex * a, const SoPrimitiveVertex * b) {
    std::vector<SoX3DPicker::Vertex> & destination = static_cast<SoX3DPicker::Mesh *>(closure)->lines;
    add(destination, action, a);
    add(destination, action, b);
  }
  static void pointCB(void * closure, SoCallbackAction * action, const SoPrimitiveVertex * a) {
    add(static_cast<SoX3DPicker::Mesh *>(closure)->points, action, a);
  }
private:
  static void add(std::vector<SoX3DPicker::Vertex> & destination, SoCallbackAction * action, const SoPrimitiveVertex * source) {
    SoX3DPicker::Vertex vertex;
    action->getModelMatrix().multVecMatrix(source->getPoint(), vertex.point);
    vertex.normal = source->getNormal();
    vertex.texcoord = source->getTextureCoords();
    destination.push_back(vertex);
  }
};

SoX3DPicker::Entry &
SoX3DPicker::getEntry(SoNode * node)
{
  Entry & entry = this->entries[node];
  if (entry.id != node->getNodeId()) {
    entry = Entry();
    entry.id = node->getNodeId();
  }
  entry.used = TRUE;
  return entry;
}

const SbBox3f &
SoX3DPicker::getBox(SoNode * node)
{
  Entry & entry = this->getEntry(node);
  if (!entry.hasbox) {
    entry.hasbox = TRUE;
    SoGetBoundingBoxAction action(SbViewportRegion(100, 100));
    action.apply(node);
    entry.box = action.getBoundingBox();
  }
  return entry.box;
}

const SoX3DPicker::Mesh &
SoX3DPicker::getMesh(SoNode * node)
{
  Entry & entry = this->getEntry(node);
  if (!entry.mesh) {
    const std::shared_ptr<Mesh> mesh(new Mesh);
    SoCallbackAction action;
    action.addTriangleCallback(SoShape::getClassTypeId(), MeshBuilder::triangleCB, mesh.get());
    action.addLineSegmentCallback(SoShape::getClassTypeId(), MeshBuilder::lineCB, mesh.get());
    action.addPointCallback(SoShape::getClassTypeId(), MeshBuilder::pointCB, mesh.get());
    action.apply(node);
    entry.mesh = mesh;
  }
  return *entry.mesh;
}

void
SoX3DPicker::removeUnused(void)
{
  std::map<const SoNode *, Entry>::iterator it = this->entries.begin();
  while (it != this->entries.end()) {
    if (it->second.used) {
      it->second.used = FALSE;
      ++it;
    }
    else this->entries.erase(it++);
  }
}

void
SoX3DPicker::addObjects(SoNode * target, const SbMatrix & matrix, const Filter & filter, const std::set<const SoNode *> & above, Objects & objects)
{
  const size_t first = objects.size();
  Collector(matrix, filter, above, objects).apply(target);
  for (size_t i = first; i < objects.size(); i++) objects[i].box = this->getBox(objects[i].shape);
}

static SbVec3f
to_float(const SbVec3d & v)
{
  return SbVec3f(float(v[0]), float(v[1]), float(v[2]));
}

// The length in the scene of something the sensor sees.
static double
get_length(const SbVec3d & v, const SbMatrix & sensor)
{
  SbVec3f result;
  sensor.multDirMatrix(to_float(v), result);
  return result.length();
}

static SbBox3f
get_box(const std::vector<SoX3DPicker::Vertex> & vertices)
{
  SbBox3f result;
  for (size_t i = 0; i < vertices.size(); i++) result.extendBy(vertices[i].point);
  return result;
}

static double
get_part(const double value, const double other)
{
  return SbClamp(value / (value - other), 0.0, 1.0);
}

// Finds the part of a line from p to q which is on a triangle, if it is not parallel to
// it, or otherwise the parts between which it is on it. Returns how many of them there are.
static int
intersect(const SbVec3d & p, const SbVec3d & q, const SbVec3d * corners, const double precision, double & first, double & last)
{
  SbVec3d normal = (corners[1] - corners[0]).cross(corners[2] - corners[0]);
  if (!(normal.normalize() > 0.0)) return 0;
  const double a = normal.dot(p - corners[0]), b = normal.dot(q - corners[0]);
  const SbBool parallel = std::fabs(a) <= precision && std::fabs(b) <= precision;
  if (!parallel && ((a > precision && b > precision) || (a < -precision && b < -precision))) return 0;
  first = 0.0;
  last = 1.0;
  if (!parallel) first = last = (a > 0.0) == (b > 0.0) ? (std::fabs(a) < std::fabs(b) ? 0.0 : 1.0) : get_part(a, b);
  for (int i = 0; i < 3; i++) {
    SbVec3d inwards = normal.cross(corners[(i + 1) % 3] - corners[i]);
    if (!(inwards.normalize() > 0.0)) return 0;
    const double c = inwards.dot(p - corners[i]), d = inwards.dot(q - corners[i]);
    if (!parallel) {
      if (c + (d - c) * first < -precision) return 0;
      continue;
    }
    if (c < -precision && d < -precision) return 0;
    if (c < -precision) first = SbMax(first, get_part(c, d));
    if (d < -precision) last = SbMin(last, get_part(c, d));
  }
  if (first > last) return 0;
  return parallel ? 2 : 1;
}

// Where a line meets a surface.
struct Crossing {
  double part;
  size_t triangle;
  SbBool operator<(const Crossing & other) const { return this->part < other.part; }
};

// How much each corner of a triangle counts for a point in it.
static void
get_weights(const SbVec3d & point, const SbVec3d * corners, float * weights)
{
  const SbVec3d normal = (corners[1] - corners[0]).cross(corners[2] - corners[0]);
  const double square = normal.dot(normal);
  for (int i = 0; i < 3; i++) {
    const SbVec3d & from = corners[(i + 1) % 3];
    weights[i] = float(SbClamp((corners[(i + 2) % 3] - from).cross(point - from).dot(normal) / square, 0.0, 1.0));
  }
}

void
SoX3DPicker::pickLines(const Objects & objects, SoNode * geometry, const SbMatrix & sensor, const SbBool bounds, Hits & hits)
{
  const std::vector<Vertex> lines = this->getMesh(geometry).lines;
  const SbBox3f linebox = get_box(lines);
  for (size_t i = 0; i < objects.size(); i++) {
    const Placed placed(objects[i], sensor);
    const double precision = placed.getPrecision(linebox);
    if (!placed.isNear(linebox, precision)) continue;
    const SbMatrix inverse = placed.matrix.inverse();
    const SbMatrix normalmatrix = inverse.transpose();

    std::vector<SbVec3d> corners;
    const std::vector<Vertex> * triangles = NULL;
    if (!bounds) {
      triangles = &this->getMesh(objects[i].shape).triangles;
      corners.reserve(triangles->size());
      for (size_t j = 0; j < triangles->size(); j++) corners.push_back(placed.place((*triangles)[j].point));
    }
    for (size_t j = 0; j + 1 < lines.size(); j += 2) {
      const SbVec3d p(lines[j].point[0], lines[j].point[1], lines[j].point[2]);
      const SbVec3d q(lines[j + 1].point[0], lines[j + 1].point[1], lines[j + 1].point[2]);
      const double length = (q - p).length();
      if (!(length > 0.0)) continue;
      const double tolerance = precision / length * 2.0;
      Hit hit;
      hit.node = objects[i].reported;
      hit.texcoord.setValue(0.0f, 0.0f, 0.0f);

      if (bounds) {
        // In the coordinate system of the box.
        SbVec3f from, to;
        inverse.multVecMatrix(lines[j].point, from);
        inverse.multVecMatrix(lines[j + 1].point, to);
        const SbVec3f & low = objects[i].box.getMin(), & high = objects[i].box.getMax();
        const double size = precision * (to - from).length() / length;
        double parts[] = { 0.0, 1.0 };
        SbVec3f normals[2];
        SbBool inside = TRUE;
        for (int axis = 0; axis < 3 && inside; axis++) {
          for (int side = 0; side < 2 && inside; side++) {
            const double a = (side ? double(high[axis]) - from[axis] : double(from[axis]) - low[axis]) + size;
            const double b = (side ? double(high[axis]) - to[axis] : double(to[axis]) - low[axis]) + size;
            if (a < 0.0 && b < 0.0) inside = FALSE;
            else if (a < 0.0 || b < 0.0) {
              const int end = a < 0.0 ? 0 : 1;
              const double part = get_part(a, b);
              if (end ? part < parts[1] : part > parts[0]) {
                parts[end] = part;
                normals[end].setValue(0.0f, 0.0f, 0.0f);
                normals[end][axis] = side ? 1.0f : -1.0f;
              }
            }
          }
        }
        if (!inside || parts[0] > parts[1]) continue;
        // Completely inside of the box, it touches at its start.
        const SbBool contained = parts[0] == 0.0 && parts[1] == 1.0;
        for (int end = 0; end < 2; end++) {
          if (contained ? end == 1 : parts[end] == double(end)) continue;
          if (end == 1 && parts[0] > 0.0 && parts[1] - parts[0] <= tolerance * 2.0) continue; // the box is flat
          const SbVec3d offset = (q - p) * parts[end];
          if (contained) hit.normal = to_float((p - q) / length);
          else normalmatrix.multDirMatrix(normals[end], hit.normal);
          (void) hit.normal.normalize();
          hit.point = to_float(p + offset);
          hit.distance = get_length(offset, sensor);
          hits.push_back(hit);
        }
        continue;
      }

      std::vector<Crossing> crossings;
      std::vector<std::pair<Crossing, Crossing> > parallels;
      for (size_t k = 0; k + 2 < corners.size(); k += 3) {
        Crossing first, last;
        first.triangle = last.triangle = k;
        const int num = intersect(p, q, &corners[k], precision, first.part, last.part);
        if (num == 1) crossings.push_back(first);
        else if (num == 2) parallels.push_back(std::make_pair(first, last));
      }
      // Where the line is on a surface, only the edges of that are used, not those of its triangles.
      std::sort(parallels.begin(), parallels.end());
      SbBool contained = FALSE;
      Crossing start = Crossing();
      for (size_t k = 0; k < parallels.size(); ) {
        const Crossing first = parallels[k].first;
        Crossing last = parallels[k].second;
        for (k++; k < parallels.size() && parallels[k].first.part <= last.part + tolerance; k++) {
          if (last < parallels[k].second) last = parallels[k].second;
        }
        const SbBool atstart = first.part <= tolerance, atend = last.part >= 1.0 - tolerance;
        if (atstart && atend) {
          contained = TRUE;
          start = first;
        }
        if (!atstart) crossings.push_back(first);
        if (!atend) crossings.push_back(last);
      }
      if (contained && crossings.empty()) crossings.push_back(start);
      std::stable_sort(crossings.begin(), crossings.end());
      for (size_t k = 0; k < crossings.size(); k++) {
        // Next to an edge, several triangles have the same point.
        if (k > 0 && crossings[k].part - crossings[k - 1].part <= tolerance) continue;
        const SbVec3d offset = (q - p) * crossings[k].part;
        const SbVec3d * points = &corners[crossings[k].triangle];
        const Vertex * vertices = &(*triangles)[crossings[k].triangle];
        float weights[3];
        get_weights(p + offset, points, weights);
        SbVec3f normal(0.0f, 0.0f, 0.0f);
        SbVec4f texcoord(0.0f, 0.0f, 0.0f, 0.0f);
        for (int l = 0; l < 3; l++) {
          normal += vertices[l].normal * weights[l];
          texcoord += vertices[l].texcoord * weights[l];
        }
        normalmatrix.multDirMatrix(normal, hit.normal);
        if (!(hit.normal.normalize() > 0.0f)) {
          hit.normal = to_float((points[1] - points[0]).cross(points[2] - points[0]));
          (void) hit.normal.normalize();
        }
        const float w = texcoord[3] == 0.0f ? 1.0f : texcoord[3];
        hit.texcoord.setValue(texcoord[0] / w, texcoord[1] / w, texcoord[2] / w);
        hit.point = to_float(p + offset);
        hit.distance = get_length(offset, sensor);
        hits.push_back(hit);
      }
    }
  }
}

// The triangles of a surface, for testing what is inside of it.
class Surface {
public:
  void add(const SbVec3d & corner) {
    this->corners.push_back(corner);
    if (this->corners.size() % 3) return;
    const SbVec3d * points = &this->corners[this->corners.size() - 3];
    Limits limits;
    for (int i = 0; i < 3; i++) {
      limits.low[i] = SbMin(points[0][i], SbMin(points[1][i], points[2][i]));
      limits.high[i] = SbMax(points[0][i], SbMax(points[1][i], points[2][i]));
    }
    this->limits.push_back(limits);
  }

  // Whether the point is on the surface, or inside of it. It is inside if most of the rays in
  // both directions of the axes leave the surface, so that small holes do not matter.
  SbBool contains(const SbVec3d & point, const double precision) const {
    const SoX3DConvexPoints convex(&point, 1);
    int sums[3][2] = { { 0, 0 }, { 0, 0 }, { 0, 0 } };
    for (size_t i = 0; i < this->limits.size(); i++) {
      const Limits & limits = this->limits[i];
      const SbVec3d * points = &this->corners[i * 3];
      SbBool within[3], near = TRUE;
      for (int j = 0; j < 3; j++) {
        within[j] = point[j] >= limits.low[j] && point[j] <= limits.high[j];
        if (point[j] < limits.low[j] - precision || point[j] > limits.high[j] + precision) near = FALSE;
      }
      if (near && SoX3DConvex::getDistance(convex, SoX3DConvexPoints(points, 3), precision) <= precision) return TRUE;
      for (int axis = 0; axis < 3; axis++) {
        const int u = (axis + 1) % 3, v = (axis + 2) % 3;
        if (!within[u] || !within[v]) continue;
        const int turns = getTurns(point, points, u, v);
        if (!turns) continue;
        const SbVec3d normal = (points[1] - points[0]).cross(points[2] - points[0]);
        const double height = normal.dot(points[0] - point) * normal[axis];
        sums[axis][height > 0.0 ? 1 : 0] += turns;
      }
    }
    int inside = 0;
    for (int i = 0; i < 6; i++) {
      if (sums[i / 2][i % 2]) inside++;
    }
    return inside > 3;
  }

private:
  struct Limits { double low[3], high[3]; };

  // How often the sides of a triangle go around the point, as seen along an axis. For a side
  // of two triangles, the result is the same, so a ray can not pass between them.
  static int getTurns(const SbVec3d & point, const SbVec3d * points, const int u, const int v) {
    int turns = 0;
    for (int i = 0; i < 3; i++) {
      const SbVec3d * low = &points[i], * high = &points[(i + 1) % 3];
      const SbBool up = (*low)[v] <= point[v] && (*high)[v] > point[v];
      if (!up && !((*high)[v] <= point[v] && (*low)[v] > point[v])) continue;
      if (!up) std::swap(low, high);
      const double side = ((*high)[u] - (*low)[u]) * (point[v] - (*low)[v]) - (point[u] - (*low)[u]) * ((*high)[v] - (*low)[v]);
      if (side > 0.0) turns += up ? 1 : -1;
    }
    return turns;
  }

  std::vector<SbVec3d> corners;
  std::vector<Limits> limits; // for each triangle
};

void
SoX3DPicker::pickPoints(const Objects & objects, SoNode * geometry, const SbMatrix & sensor, const SbBool bounds, Hits & hits)
{
  const std::vector<Vertex> points = this->getMesh(geometry).points;
  const SbBox3f pointbox = get_box(points);
  std::vector<Hits> found(points.size()); // for each point
  for (size_t i = 0; i < objects.size(); i++) {
    const Placed placed(objects[i], sensor);
    const double precision = placed.getPrecision(pointbox);
    if (!placed.isNear(pointbox, precision)) continue;
    Surface surface;
    const SoX3DConvexPoints box(placed.corners, 8);
    if (!bounds) {
      const std::vector<Vertex> & triangles = this->getMesh(objects[i].shape).triangles;
      for (size_t j = 0; j < triangles.size(); j++) surface.add(placed.place(triangles[j].point));
    }
    for (size_t j = 0; j < points.size(); j++) {
      if (!placed.isNear(SbBox3f(points[j].point, points[j].point), precision)) continue;
      const SbVec3d point(points[j].point[0], points[j].point[1], points[j].point[2]);
      if (bounds ? SoX3DConvex::getDistance(SoX3DConvexPoints(&point, 1), box, precision) > precision : !surface.contains(point, precision)) continue;
      Hit hit;
      hit.node = objects[i].reported;
      hit.distance = 0.0;
      hit.point = points[j].point;
      hit.normal = hit.texcoord = SbVec3f(0.0f, 0.0f, 0.0f);
      found[j].push_back(hit);
    }
  }
  for (size_t i = 0; i < found.size(); i++) hits.insert(hits.end(), found[i].begin(), found[i].end());
}

// Adds a node, unless it is there already with a smaller distance.
static void
add_node(SoX3DPicker::Hits & hits, SoNode * node, const double distance)
{
  for (size_t i = 0; i < hits.size(); i++) {
    if (hits[i].node != node) continue;
    hits[i].distance = SbMin(hits[i].distance, distance);
    return;
  }
  SoX3DPicker::Hit hit;
  hit.node = node;
  hit.distance = distance;
  hit.point = hit.normal = hit.texcoord = SbVec3f(0.0f, 0.0f, 0.0f);
  hits.push_back(hit);
}

static void
get_corners(const SbBox3f & box, SbVec3d * corners)
{
  const SbVec3f & low = box.getMin(), & high = box.getMax();
  for (int i = 0; i < 8; i++) corners[i].setValue((i & 1 ? high : low)[0], (i & 2 ? high : low)[1], (i & 4 ? high : low)[2]);
}

static SbVec3d
to_scene(const SbVec3d & point, const SbMatrix & sensor)
{
  SbVec3f result;
  sensor.multVecMatrix(to_float(point), result);
  return SbVec3d(result[0], result[1], result[2]);
}

void
SoX3DPicker::pickConvex(const Objects & objects, const SoX3DConvex & convex, const SbBox3f & box, const SbVec3f & center, const SbMatrix & sensor,
                        const SbBool bounds, Hits & hits)
{
  const SbVec3d localcenter(center[0], center[1], center[2]);
  const SbVec3d scenecenter = to_scene(localcenter, sensor);
  const SoX3DConvexPoints centerpoint(&scenecenter, 1);
  // The distance in the scene from the center to a few points.
  const auto getdistance = [&](const SbVec3d * points, const int num) -> double {
    SbVec3d placed[8];
    for (int i = 0; i < num; i++) placed[i] = to_scene(points[i], sensor);
    return SoX3DConvex::getDistance(centerpoint, SoX3DConvexPoints(placed, size_t(num)), HUGE_VAL);
  };
  SbVec3d boxcorners[8];
  get_corners(box, boxcorners);

  for (size_t i = 0; i < objects.size(); i++) {
    const Placed placed(objects[i], sensor);
    const double precision = placed.getPrecision(box);
    if (!placed.isNear(box, precision)) continue;
    if (bounds) {
      if (SoX3DConvex::getDistance(SoX3DConvexPoints(boxcorners, 8), SoX3DConvexPoints(placed.corners, 8), precision) > precision) continue;
      add_node(hits, objects[i].reported, getdistance(placed.corners, 8));
      continue;
    }
    const Mesh & mesh = this->getMesh(objects[i].shape);
    double nearest = HUGE_VAL;
    const std::vector<Vertex> * const lists[] = { &mesh.points, &mesh.lines, &mesh.triangles };
    std::vector<SbVec3d> corners;
    for (int size = 1; size <= 3; size++) {
      const std::vector<Vertex> & vertices = *lists[size - 1];
      corners.clear();
      for (size_t j = 0; j < vertices.size(); j++) corners.push_back(placed.place(vertices[j].point));
      for (size_t j = 0; j + size <= corners.size(); j += size) {
        SbBox3f part;
        for (int k = 0; k < size; k++) part.extendBy(to_float(corners[j + k]));
        if (!Placed::isNear(part, box, precision)) continue;
        if (SoX3DConvex::getDistance(convex, SoX3DConvexPoints(&corners[j], size_t(size)), precision) > precision) continue;
        nearest = SbMin(nearest, getdistance(&corners[j], size));
      }
    }
    // All of the geometry of the sensor can be inside of the object. Here corners has the triangles.
    if (nearest == HUGE_VAL) {
      Surface surface;
      for (size_t j = 0; j < corners.size(); j++) surface.add(corners[j]);
      if (surface.contains(localcenter, precision)) nearest = 0.0;
    }
    if (nearest < HUGE_VAL) add_node(hits, objects[i].reported, nearest);
  }
}

void
SoX3DPicker::pickVolume(const Objects & objects, SoNode * geometry, const SbMatrix & sensor, const SbBool bounds, Hits & hits)
{
  const SbBox3f box = this->getBox(geometry);
  if (box.isEmpty()) return;
  SbVec3d boxcorners[8];
  get_corners(box, boxcorners);
  std::vector<SbVec3d> hull;
  if (!bounds) {
    const Mesh & mesh = this->getMesh(geometry);
    const std::vector<Vertex> * const lists[] = { &mesh.triangles, &mesh.lines, &mesh.points };
    std::set<SbVec3f, bool (*)(const SbVec3f &, const SbVec3f &)> known([](const SbVec3f & a, const SbVec3f & b) -> bool {
      return std::lexicographical_compare(a.getValue(), a.getValue() + 3, b.getValue(), b.getValue() + 3);
    });
    for (int i = 0; i < 3; i++) {
      for (size_t j = 0; j < lists[i]->size(); j++) {
        const SbVec3f & point = (*lists[i])[j].point;
        if (known.insert(point).second) hull.push_back(SbVec3d(point[0], point[1], point[2]));
      }
    }
    if (hull.empty()) return;
  }
  const SoX3DConvexPoints volume(hull.empty() ? boxcorners : &hull[0], hull.empty() ? 8 : hull.size());
  // Planes which had a point on one side and the volume on the other. The next points are often
  // on the same side, and this is much faster than computing their distance.
  static const size_t MAXPLANES = 32;
  std::vector<std::pair<SbVec3d, double> > planes;
  const auto istouching = [&](const SbVec3d & point, const double precision) -> SbBool {
    for (size_t i = 0; i < planes.size(); i++) {
      if (planes[i].first.dot(point) - planes[i].second > precision) return FALSE;
    }
    SbVec3d direction(0.0, 0.0, 0.0);
    if (SoX3DConvex::getDistance(SoX3DConvexPoints(&point, 1), volume, precision, &direction) <= precision) return TRUE;
    if (planes.size() < MAXPLANES && direction.dot(direction) > 0.0) {
      planes.push_back(std::make_pair(direction, volume.getSupport(direction).dot(direction)));
    }
    return FALSE;
  };
  const SbVec3d center = to_scene((boxcorners[0] + boxcorners[7]) / 2.0, sensor);

  for (size_t i = 0; i < objects.size(); i++) {
    const Placed placed(objects[i], sensor);
    const double precision = placed.getPrecision(box);
    if (!placed.isNear(box, precision)) continue;
    SbBool touches = FALSE;
    if (bounds) touches = SoX3DConvex::getDistance(volume, SoX3DConvexPoints(placed.corners, 8), precision) <= precision;
    else {
      const Mesh & mesh = this->getMesh(objects[i].shape);
      const std::vector<Vertex> * const lists[] = { &mesh.triangles, &mesh.lines, &mesh.points };
      for (int j = 0; j < 3 && !touches; j++) {
        for (size_t k = 0; k < lists[j]->size() && !touches; k++) {
          const SbVec3d point = placed.place((*lists[j])[k].point);
          const SbVec3f small = to_float(point);
          if (!Placed::isNear(SbBox3f(small, small), box, precision)) continue;
          touches = istouching(point, precision);
        }
      }
    }
    if (touches) add_node(hits, objects[i].reported, (to_scene((placed.corners[0] + placed.corners[7]) / 2.0, sensor) - center).length());
  }
}

#endif // HAVE_X3D
