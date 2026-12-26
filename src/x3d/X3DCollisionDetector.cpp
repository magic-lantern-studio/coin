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

#include "x3d/SoX3DCollisionDetectorP.h"

#include <algorithm>
#include <cfloat>
#include <climits>
#include <cstdint>

#include <Inventor/SbBox3f.h>
#include <Inventor/SoPrimitiveVertex.h>
#include <Inventor/X3Dnodes/SoX3DBox.h>
#include <Inventor/X3Dnodes/SoX3DCollidableOffset.h>
#include <Inventor/X3Dnodes/SoX3DCollidableShape.h>
#include <Inventor/X3Dnodes/SoX3DCollisionCollection.h>
#include <Inventor/X3Dnodes/SoX3DCollisionSpace.h>
#include <Inventor/X3Dnodes/SoX3DCylinder.h>
#include <Inventor/X3Dnodes/SoX3DShape.h>
#include <Inventor/X3Dnodes/SoX3DSphere.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/errors/SoDebugError.h>

#include "coindefs.h"
#include "x3d/SoX3DGeoP.h"
#include "x3d/SoX3DODEP.h"

#ifdef HAVE_X3D_PHYSICS

static const double LARGEST = 1e9;

class SoX3DCollisionDetector::Engine {
public:
  Engine(void) {
    dInitODE2(0);
    dAllocateODEDataForThread(dAllocateMaskAll);
    this->space = dHashSpaceCreate(0);
    dHashSpaceSetLevels(this->space, -4, 14);
    this->found.resize(256);
  }
  ~Engine() {
    if (!this->space) return;
    dSpaceDestroy(this->space);
    dCloseODE();
  }

  void touch(dGeomID first, dGeomID second);
  static void nearCB(void * closure, dGeomID first, dGeomID second) { static_cast<Engine *>(closure)->touch(first, second); }

  dSpaceID space;
  std::vector<dContactGeom> found;

  // Only for one search.
  std::vector<SoX3DTouch> * touches;
  const std::vector<Item> * items;
  const Pairs * ignored;
  SbBool movingonly;
};

// The geometry of an object.
class SoX3DCollisionDetector::Shape {
public:
  Shape(void) : used(FALSE), geom(NULL), mesh(NULL), geometry(NULL), geometryid(0), exact(FALSE) { }
  ~Shape() { this->clear(); }

  void update(dSpaceID space, const SoX3DShape * shape, const SbBool exact);
  void abandon(void) {
    this->geom = NULL;
    this->mesh = NULL;
  }
  void setPlace(const SoX3DPlace & place, const int index);

  SbBool used;
  dGeomID geom; // or NULL

private:
  void clear(void) {
    if (this->geom) dGeomDestroy(this->geom);
    if (this->mesh) dGeomTriMeshDataDestroy(this->mesh);
    this->geom = NULL;
    this->mesh = NULL;
    this->points.clear();
    this->indices.clear();
    this->inner = SoX3DPlace();
  }
  void setBox(dSpaceID space, const SbVec3f & center, const SbVec3f & size);
  static void addTriangle(void * closure, SoCallbackAction * action, const SoPrimitiveVertex * v1, const SoPrimitiveVertex * v2,
                          const SoPrimitiveVertex * v3);

  dTriMeshDataID mesh;
  std::vector<float> points;
  std::vector<dTriIndex> indices;
  SoX3DPlace inner;

  // What it was made from.
  const SoNode * geometry;
  SbUniqueId geometryid;
  SbVec3f center, size;
  SbBool exact;
};

void
SoX3DCollisionDetector::Shape::setBox(dSpaceID space, const SbVec3f & boxcenter, const SbVec3f & boxsize)
{
  double sides[3];
  // Something flat still has two sides.
  for (int i = 0; i < 3; i++) sides[i] = so_x3d_limit(boxsize[i], 1e-5, LARGEST, 1e-5);
  this->geom = dCreateBox(space, dReal(sides[0]), dReal(sides[1]), dReal(sides[2]));
  this->inner.position = so_x3d_limit(SbVec3d(boxcenter), LARGEST);
}

void
SoX3DCollisionDetector::Shape::addTriangle(void * closure, SoCallbackAction * COIN_UNUSED_ARG(action), const SoPrimitiveVertex * v1,
                                           const SoPrimitiveVertex * v2, const SoPrimitiveVertex * v3)
{
  std::vector<SbVec3f> & corners = *static_cast<std::vector<SbVec3f> *>(closure);
  const SbVec3f p[3] = { v1->getPoint(), v2->getPoint(), v3->getPoint() };
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) if (!(std::fabs(p[i][j]) <= LARGEST)) return;
  }
  // Those without an area have no normal.
  if (!((SbVec3d(p[1]) - SbVec3d(p[0])).cross(SbVec3d(p[2]) - SbVec3d(p[0])).length() > 1e-14)) return;
  corners.insert(corners.end(), p, p + 3);
}

void
SoX3DCollisionDetector::Shape::update(dSpaceID space, const SoX3DShape * shape, const SbBool useexact)
{
  SoNode * node = shape->geometry.getValue();
  const SbUniqueId id = node ? node->getNodeId() : 0;
  const SbVec3f boxcenter = shape->bboxCenter.getValue(), boxsize = shape->bboxSize.getValue();
  if (this->used && node == this->geometry && id == this->geometryid && this->exact == useexact && boxcenter == this->center &&
      boxsize == this->size) return;
  this->clear();
  this->used = TRUE;
  this->geometry = node;
  this->geometryid = id;
  this->exact = useexact;
  this->center = boxcenter;
  this->size = boxsize;

  if (boxsize[0] >= 0.0f && boxsize[1] >= 0.0f && boxsize[2] >= 0.0f) {
    this->setBox(space, boxcenter, boxsize);
    return;
  }
  if (!node) return;
  if (node->isOfType(SoX3DBox::getClassTypeId())) {
    this->setBox(space, SbVec3f(0.0f, 0.0f, 0.0f), static_cast<const SoX3DBox *>(node)->size.getValue());
    return;
  }
  if (node->isOfType(SoX3DSphere::getClassTypeId())) {
    this->geom = dCreateSphere(space, dReal(so_x3d_limit(static_cast<const SoX3DSphere *>(node)->radius.getValue(), 1e-5, LARGEST, 1e-5)));
    return;
  }
  if (node->isOfType(SoX3DCylinder::getClassTypeId())) {
    const SoX3DCylinder * cylinder = static_cast<const SoX3DCylinder *>(node);
    this->geom = dCreateCylinder(space, dReal(so_x3d_limit(cylinder->radius.getValue(), 1e-5, LARGEST, 1e-5)),
                                 dReal(so_x3d_limit(cylinder->height.getValue(), 1e-5, LARGEST, 1e-5)));
    // Its axis is z in the library.
    this->inner.rotation = SbDPRotation(SbVec3d(1.0, 0.0, 0.0), -M_PI / 2.0);
    return;
  }

  std::vector<SbVec3f> corners;
  SoCallbackAction action;
  action.addTriangleCallback(SoShape::getClassTypeId(), Shape::addTriangle, &corners);
  action.apply(node);
  SbDPMatrix offset;
  if (SoX3DGeo::getOffset(node, offset)) {
    const SbMatrix matrix = SoX3DGeo::toFloat(offset);
    for (SbVec3f & point : corners) matrix.multVecMatrix(SbVec3f(point), point);
  }
  if (corners.empty() || corners.size() > size_t(INT_MAX) / 16) return;
  if (!useexact) {
    SbBox3f box;
    for (const SbVec3f & point : corners) box.extendBy(point);
    this->setBox(space, box.getCenter(), box.getMax() - box.getMin());
    return;
  }

  // The same points must have the same index.
  std::map<std::pair<float, std::pair<float, float> >, dTriIndex> known;
  for (const SbVec3f & point : corners) {
    const std::pair<float, std::pair<float, float> > key(point[0], std::make_pair(point[1], point[2]));
    const auto result = known.insert(std::make_pair(key, dTriIndex(known.size())));
    if (result.second) for (int i = 0; i < 3; i++) this->points.push_back(point[i]);
    this->indices.push_back(result.first->second);
  }
  this->mesh = dGeomTriMeshDataCreate();
  dGeomTriMeshDataBuildSingle(this->mesh, this->points.data(), 3 * int(sizeof(float)), int(this->points.size() / 3),
                              this->indices.data(), int(this->indices.size()), 3 * int(sizeof(dTriIndex)));
  this->geom = dCreateTriMesh(space, this->mesh, 0, 0, 0);
}

void
SoX3DCollisionDetector::Shape::setPlace(const SoX3DPlace & place, const int index)
{
  const SoX3DPlace all = place.combine(this->inner);
  const SbVec3d position = so_x3d_limit(all.position, LARGEST);
  dQuaternion q;
  so_x3d_to_ode(so_x3d_limit(all.rotation), q);
  dGeomSetPosition(this->geom, dReal(position[0]), dReal(position[1]), dReal(position[2]));
  dGeomSetQuaternion(this->geom, q);
  dGeomSetData(this->geom, reinterpret_cast<void *>(intptr_t(index)));
}

// Keeps the deepest one, and those which are far from each other.
static int
reduce(dContactGeom * contacts, const int num, const int most)
{
  if (num <= most) return num;
  int deepest = 0;
  for (int i = 1; i < num; i++) if (contacts[i].depth > contacts[deepest].depth) deepest = i;
  std::swap(contacts[0], contacts[deepest]);
  std::vector<double> distances(num, DBL_MAX);
  for (int kept = 1; kept < most; kept++) {
    int farthest = kept;
    for (int i = kept; i < num; i++) {
      double distance = 0.0;
      for (int j = 0; j < 3; j++) distance += std::pow(double(contacts[i].pos[j]) - contacts[kept - 1].pos[j], 2.0);
      distances[i] = SbMin(distances[i], distance);
      if (distances[i] > distances[farthest]) farthest = i;
    }
    std::swap(contacts[kept], contacts[farthest]);
    std::swap(distances[kept], distances[farthest]);
  }
  return most;
}

void
SoX3DCollisionDetector::Engine::touch(dGeomID first, dGeomID second)
{
  intptr_t indices[2] = { reinterpret_cast<intptr_t>(dGeomGetData(first)), reinterpret_cast<intptr_t>(dGeomGetData(second)) };
  // The order does not depend on the library.
  if (indices[0] > indices[1]) {
    std::swap(indices[0], indices[1]);
    std::swap(first, second);
  }
  const Item & a = (*this->items)[indices[0]];
  const Item & b = (*this->items)[indices[1]];
  if (this->movingonly && !a.moving && !b.moving) return;
  if (a.body >= 0 && b.body >= 0 && (a.body == b.body || this->ignored->count(std::minmax(a.body, b.body)))) return;
  if (this->touches->size() >= size_t(MAXIMUM)) return;

  const int most = dGeomGetClass(first) == dTriMeshClass || dGeomGetClass(second) == dTriMeshClass ? 256 : 16;
  int num = dCollide(first, second, most, this->found.data(), int(sizeof(dContactGeom)));
  num = reduce(this->found.data(), num, 8);
  for (int i = 0; i < num; i++) {
    const dContactGeom & contact = this->found[i];
    SoX3DTouch touch;
    touch.nodes[0] = a.node;
    touch.nodes[1] = b.node;
    touch.bodies[0] = a.body;
    touch.bodies[1] = b.body;
    touch.indices[0] = int(indices[0]);
    touch.indices[1] = int(indices[1]);
    touch.position.setValue(contact.pos[0], contact.pos[1], contact.pos[2]);
    // In the library, it is the other way round.
    touch.normal.setValue(-contact.normal[0], -contact.normal[1], -contact.normal[2]);
    touch.depth = contact.depth;
    const double length = touch.normal.length();
    if (!(length > 0.5 && length < 2.0) || !(touch.depth >= 0.0 &&
                                             touch.depth <= LARGEST) || !std::isfinite(touch.position.length())) continue;
    touch.normal /= length;
    this->touches->push_back(touch);
  }
}

SoX3DCollisionDetector::SoX3DCollisionDetector(void)
  : engine(NULL), failed(FALSE)
{
}

SoX3DCollisionDetector::~SoX3DCollisionDetector()
{
  for (const auto & shape : this->shapes) delete shape.second;
  delete this->engine;
}

static SoX3DPlace
get_place(const SoX3DNBodyCollidableNode * node)
{
  const float * q = node->rotation.getValue().getValue();
  return SoX3DPlace(so_x3d_limit(SbVec3d(node->translation.getValue()), LARGEST), so_x3d_limit(SbDPRotation(q[0], q[1], q[2], q[3])));
}

void
SoX3DCollisionDetector::collect(SoNode * node, const SbBool exact, std::set<const SoNode *> & done)
{
  // Each one is only used once.
  if (!node || !done.insert(node).second) return;
  if (node->isOfType(SoX3DCollisionSpace::getClassTypeId())) {
    const SoX3DCollisionSpace * space = static_cast<const SoX3DCollisionSpace *>(node);
    if (!space->enabled.getValue()) return;
    for (int i = 0; i < space->collidables.getNum(); i++) this->collect(space->collidables[i], space->useGeometry.getValue(), done);
    return;
  }
  if (!node->isOfType(SoX3DNBodyCollidableNode::getClassTypeId())) return;

  Item item;
  item.node = static_cast<SoX3DNBodyCollidableNode *>(node);
  item.place = get_place(item.node);
  item.body = -1;
  item.moving = FALSE;
  const SoX3DNBodyCollidableNode * inner = item.node;
  for (int depth = 0; inner && inner->enabled.getValue() && depth < 100; depth++) {
    if (depth) item.offset = item.offset.combine(get_place(inner));
    if (inner->isOfType(SoX3DCollidableShape::getClassTypeId())) {
      const SoNode * shape = static_cast<const SoX3DCollidableShape *>(inner)->shape.getValue();
      if (!shape || !shape->isOfType(SoX3DShape::getClassTypeId())) return;
      Shape * & found = this->shapes[node];
      if (!found) found = new Shape;
      found->update(this->engine->space, static_cast<const SoX3DShape *>(shape), exact);
      found->used = TRUE;
      item.shape = found;
      if (found->geom) this->items.push_back(item);
      return;
    }
    if (!inner->isOfType(SoX3DCollidableOffset::getClassTypeId())) return;
    const SoNode * next = static_cast<const SoX3DCollidableOffset *>(inner)->collidable.getValue();
    inner = next && next->isOfType(SoX3DNBodyCollidableNode::getClassTypeId()) ? static_cast<const SoX3DNBodyCollidableNode *>(next) : NULL;
  }
}

// After a failure in the library.
void
SoX3DCollisionDetector::abandon(void)
{
  SoDebugError::postWarning("SoX3DCollisionCollection", "Something has a size or place for which collisions can not be found.");
  this->failed = TRUE;
  this->items.clear();
  for (const auto & shape : this->shapes) {
    shape.second->abandon();
    delete shape.second;
  }
  this->shapes.clear();
  if (this->engine) this->engine->space = NULL;
}

void
SoX3DCollisionDetector::update(const SoX3DCollisionCollection * collection)
{
  this->items.clear();
  if (this->failed) return;
  const SoX3DODEGuard guard;
  if (!this->engine) this->engine = new Engine;
  std::set<const SoNode *> done;
  if (collection && collection->enabled.getValue()) {
    try {
      for (int i = 0; i < collection->collidables.getNum(); i++) this->collect(collection->collidables[i], TRUE, done);
    }
    catch (const SoX3DODEGuard::Failure &) {
      this->abandon();
    }
  }
  // Remove the shapes of the others.
  std::set<const SoNode *> kept;
  for (const Item & item : this->items) kept.insert(item.node);
  for (std::map<const SoNode *, Shape *>::iterator it = this->shapes.begin(); it != this->shapes.end(); ) {
    if (kept.count(it->first)) ++it;
    else {
      delete it->second;
      this->shapes.erase(it++);
    }
  }
}

void
SoX3DCollisionDetector::find(std::vector<SoX3DTouch> & touches, const SbBool movingonly, const Pairs & ignored)
{
  touches.clear();
  if (this->items.size() < 2) return;
  const SoX3DODEGuard guard;
  for (size_t i = 0; i < this->items.size(); i++) {
    this->items[i].shape->setPlace(this->items[i].place.combine(this->items[i].offset), int(i));
  }
  this->engine->touches = &touches;
  this->engine->items = &this->items;
  this->engine->ignored = &ignored;
  this->engine->movingonly = movingonly;
  dAllocateODEDataForThread(dAllocateMaskAll);
  try {
    dSpaceCollide(this->engine->space, this->engine, Engine::nearCB);
  }
  catch (const SoX3DODEGuard::Failure &) {
    touches.clear();
    this->abandon();
    return;
  }
  // The order in the library depends on addresses.
  std::stable_sort(touches.begin(), touches.end(), [](const SoX3DTouch & a, const SoX3DTouch & b) {
    return a.indices[0] != b.indices[0] ? a.indices[0] < b.indices[0] : a.indices[1] < b.indices[1];
  });
}

#else // !HAVE_X3D_PHYSICS

SoX3DCollisionDetector::SoX3DCollisionDetector(void)
  : engine(NULL), failed(FALSE)
{
}

SoX3DCollisionDetector::~SoX3DCollisionDetector()
{
}

void
SoX3DCollisionDetector::update(const SoX3DCollisionCollection * COIN_UNUSED_ARG(collection))
{
}

void
SoX3DCollisionDetector::find(std::vector<SoX3DTouch> & touches, const SbBool COIN_UNUSED_ARG(movingonly),
                             const Pairs & COIN_UNUSED_ARG(ignored))
{
  touches.clear();
}

#endif // !HAVE_X3D_PHYSICS

#endif // HAVE_X3D
