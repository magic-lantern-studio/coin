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

#include "x3d/SoX3DParticlesP.h"

#include <algorithm>
#include <atomic>
#include <cfloat>

#include <Inventor/SbDPMatrix.h>
#include <Inventor/SoPrimitiveVertex.h>
#include <Inventor/X3Dnodes/SoX3DParticleEmitterNode.h>
#include <Inventor/X3Dnodes/SoX3DParticlePhysicsModelNode.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/nodes/SoShape.h>

#include "coindefs.h"
#include "x3d/SoX3DGeoP.h"
#include "x3d/SoX3DMeshP.h"

// SbVec3f::normalize() has a warning if the length is zero.
static SbBool
make_unit(SbVec3f & v)
{
  const float length = v.length();
  if (!(length > 0.0f) || !(length <= FLT_MAX)) return FALSE;
  v /= length;
  return TRUE;
}

static SbBool
is_finite(const SbVec3f & v)
{
  return std::isfinite(v[0]) && std::isfinite(v[1]) && std::isfinite(v[2]);
}

SbVec3f
SoX3DRandom::getDirection(const SbVec3f & axis, const float angle)
{
  SbVec3f z = axis;
  float limit = SbClamp(angle, 0.0f, float(M_PI));
  if (!make_unit(z)) {
    z.setValue(0.0f, 0.0f, 1.0f);
    limit = float(M_PI);
  }
  if (!(limit > 0.0f)) return z;
  const float height = 1.0f - this->get() * (1.0f - std::cos(limit));
  const float around = this->get() * 2.0f * float(M_PI);
  const float radius = std::sqrt(SbMax(1.0f - height * height, 0.0f));
  SbVec3f x = z.cross(std::fabs(z[0]) < 0.5f ? SbVec3f(1.0f, 0.0f, 0.0f) : SbVec3f(0.0f, 1.0f, 0.0f));
  (void) make_unit(x);
  const SbVec3f y = z.cross(x);
  return z * height + x * (radius * std::cos(around)) + y * (radius * std::sin(around));
}

// *************************************************************************

namespace {
  struct Corners {
    std::vector<SbVec3f> points, normals;
    static void add(void * closure, SoCallbackAction * COIN_UNUSED_ARG(action), const SoPrimitiveVertex * a, const SoPrimitiveVertex * b, const SoPrimitiveVertex * c) {
      const SoPrimitiveVertex * v[] = { a, b, c };
      Corners * thisp = static_cast<Corners *>(closure);
      for (int i = 0; i < 3; i++) {
        thisp->points.push_back(v[i]->getPoint());
        thisp->normals.push_back(v[i]->getNormal());
      }
    }
  };
}

void
SoX3DSurface::set(SoNode * geometry)
{
  if (geometry == this->node && (!geometry || geometry->getNodeId() == this->nodeid)) return;
  this->node = geometry;
  this->nodeid = geometry ? geometry->getNodeId() : 0;
  this->triangles.clear();
  this->solid = TRUE;
  if (geometry) {
    const SoField * field = geometry->getField("solid");
    if (field && field->isOfType(SoSFBool::getClassTypeId())) this->solid = static_cast<const SoSFBool *>(field)->getValue();
    Corners corners;
    SoCallbackAction action;
    action.addTriangleCallback(SoShape::getClassTypeId(), Corners::add, &corners);
    action.apply(geometry);
    SbDPMatrix offset;
    if (SoX3DGeo::getOffset(geometry, offset)) {
      const SbMatrix matrix = SoX3DGeo::toFloat(offset);
      for (SbVec3f & point : corners.points) matrix.multVecMatrix(SbVec3f(point), point);
    }
    this->triangles.resize(corners.points.size() / 3);
    for (size_t i = 0; i < this->triangles.size() * 3; i++) {
      this->triangles[i / 3].points[i % 3] = corners.points[i];
      this->triangles[i / 3].normals[i % 3] = corners.normals[i];
    }
  }
  this->finish();
}

void
SoX3DSurface::set(const SoX3DMesh & mesh)
{
  this->node = NULL;
  this->triangles.resize(mesh.getNumTriangles());
  for (size_t i = 0; i < this->triangles.size() * 3; i++) {
    const SoX3DMesh::Corner & corner = mesh.corners[i];
    this->triangles[i / 3].points[i % 3] = mesh.coords[corner.coord];
    this->triangles[i / 3].normals[i % 3] = mesh.normals[corner.normal];
  }
  this->finish();
}

void
SoX3DSurface::finish(void)
{
  // Those without an area have no normal.
  this->triangles.erase(std::remove_if(this->triangles.begin(), this->triangles.end(), [](Triangle & triangle) {
    const SbVec3f * p = triangle.points;
    triangle.face = (p[1] - p[0]).cross(p[2] - p[0]);
    return !is_finite(p[0]) || !is_finite(p[1]) || !is_finite(p[2]) || !make_unit(triangle.face);
  }), this->triangles.end());
  this->branches.clear();
  this->areas.clear();
  if (this->triangles.empty()) return;
  this->build(0, int(this->triangles.size()));
  double sum = 0.0;
  for (const Triangle & triangle : this->triangles) {
    const SbVec3f * p = triangle.points;
    sum += (p[1] - p[0]).cross(p[2] - p[0]).length();
    this->areas.push_back(sum);
  }
}

int
SoX3DSurface::build(const int first, const int num)
{
  const int index = int(this->branches.size());
  this->branches.push_back(Branch());
  SbBox3f box;
  SbBox3f centers;
  for (int i = first; i < first + num; i++) {
    const SbVec3f * p = this->triangles[i].points;
    for (int j = 0; j < 3; j++) box.extendBy(p[j]);
    centers.extendBy((p[0] + p[1] + p[2]) / 3.0f);
  }
  int second = 0;
  if (num > 4) {
    const SbVec3f size = centers.getMax() - centers.getMin();
    const int axis = size[0] >= size[1] && size[0] >= size[2] ? 0 : (size[1] >= size[2] ? 1 : 2);
    const std::vector<Triangle>::iterator start = this->triangles.begin() + first;
    std::nth_element(start, start + num / 2, start + num, [axis](const Triangle & a, const Triangle & b) {
      return a.points[0][axis] + a.points[1][axis] + a.points[2][axis] < b.points[0][axis] + b.points[1][axis] + b.points[2][axis];
    });
    this->build(first, num / 2);
    second = this->build(first + num / 2, num - num / 2);
  }
  Branch & branch = this->branches[index];
  branch.box = box;
  branch.first = first;
  branch.num = second ? 0 : num;
  branch.second = second;
  return index;
}

// Whether the way from a point up to the end, which is a fraction, goes through the box.
SbBool
SoX3DSurface::isCrossed(const SbBox3f & box, const SbVec3f & from, const SbVec3f & way, const double end)
{
  double low = 0.0, high = end;
  for (int i = 0; i < 3; i++) {
    // Some room for rounding errors.
    const double margin = 1e-6 * (std::fabs(double(box.getMin()[i])) + std::fabs(double(box.getMax()[i])));
    const double a = double(box.getMin()[i]) - margin - from[i], b = double(box.getMax()[i]) + margin - from[i];
    if (way[i] == 0.0f) {
      if (a > 0.0 || b < 0.0) return FALSE;
      continue;
    }
    const double first = a / way[i], second = b / way[i];
    low = SbMax(low, SbMin(first, second));
    high = SbMin(high, SbMax(first, second));
  }
  return low <= high;
}

// Returns the fraction of the way, or a negative number.
double
SoX3DSurface::cross(const Triangle & triangle, const SbVec3f & from, const SbVec3f & way, const double tolerance, double * u, double * v)
{
  const SbVec3d origin(triangle.points[0]);
  const SbVec3d a = SbVec3d(triangle.points[1]) - origin, b = SbVec3d(triangle.points[2]) - origin, d(way);
  const SbVec3d p = d.cross(b);
  const double determinant = a.dot(p);
  if (determinant == 0.0) return -1.0;
  const SbVec3d s = SbVec3d(from) - origin;
  *u = s.dot(p) / determinant;
  if (!(*u >= -tolerance && *u <= 1.0 + tolerance)) return -1.0;
  const SbVec3d q = s.cross(a);
  *v = d.dot(q) / determinant;
  if (!(*v >= -tolerance && *u + *v <= 1.0 + tolerance)) return -1.0;
  return b.dot(q) / determinant;
}

SbBool
SoX3DSurface::findHit(const SbVec3f & from, const SbVec3f & to, Hit & hit) const
{
  if (this->triangles.empty()) return FALSE;
  const SbVec3f way = to - from;
  double nearest = 1.0;
  const Triangle * found = NULL;
  double foundu = 0.0, foundv = 0.0;
  int stack[64], num = 0;
  stack[num++] = 0;
  while (num) {
    const int index = stack[--num];
    const Branch & branch = this->branches[index];
    if (!isCrossed(branch.box, from, way, nearest)) continue;
    if (branch.num == 0) {
      stack[num++] = index + 1;
      stack[num++] = branch.second;
      continue;
    }
    for (int i = branch.first; i < branch.first + branch.num; i++) {
      double u, v;
      const double fraction = cross(this->triangles[i], from, way, 1e-6, &u, &v);
      // A particle can start on the surface.
      if (!(fraction > 0.0 && fraction <= nearest)) continue;
      nearest = fraction;
      found = &this->triangles[i];
      foundu = u;
      foundv = v;
    }
  }
  if (!found) return FALSE;
  hit.fraction = nearest;
  hit.point = from + way * float(nearest);
  hit.face = found->face;
  if (hit.face.dot(way) > 0.0f) hit.face = -hit.face;
  hit.normal = found->normals[0] * float(1.0 - foundu - foundv) + found->normals[1] * float(foundu) + found->normals[2] * float(foundv);
  if (hit.normal.dot(hit.face) < 0.0f) hit.normal = -hit.normal;
  if (!make_unit(hit.normal)) hit.normal = hit.face;
  return TRUE;
}

SbBool
SoX3DSurface::getPointOn(SoX3DRandom & random, SbVec3f & point, SbVec3f & normal) const
{
  if (this->triangles.empty()) return FALSE;
  const std::vector<double>::const_iterator it = std::upper_bound(this->areas.begin(), this->areas.end(), random.get() * this->areas.back());
  const Triangle & triangle = this->triangles[SbMin(size_t(it - this->areas.begin()), this->triangles.size() - 1)];
  float u = random.get(), v = random.get();
  if (u + v > 1.0f) {
    u = 1.0f - u;
    v = 1.0f - v;
  }
  point = triangle.points[0] * (1.0f - u - v) + triangle.points[1] * u + triangle.points[2] * v;
  normal = triangle.normals[0] * (1.0f - u - v) + triangle.normals[1] * u + triangle.normals[2] * v;
  if (!make_unit(normal)) normal = triangle.face;
  return TRUE;
}

// Tries points in the box around the surface. A point is inside if there is an odd number of triangles
// between it and the outside.
SbBool
SoX3DSurface::getPointInside(SoX3DRandom & random, SbVec3f & point) const
{
  if (this->triangles.empty()) return FALSE;
  const SbVec3f low = this->branches[0].box.getMin(), size = this->branches[0].box.getMax() - low;
  for (int attempt = 0; attempt < 200; attempt++) {
    for (int i = 0; i < 3; i++) point[i] = low[i] + size[i] * random.get();
    const SbVec3f from(point[0], point[1], low[2] - size[2]), way(0.0f, 0.0f, size[2] * 3.0f);
    const double place = way[2] > 0.0f ? (double(point[2]) - from[2]) / way[2] : 0.0;
    int below = 0, all = 0;
    int stack[64], num = 0;
    stack[num++] = 0;
    while (num) {
      const int index = stack[--num];
      const Branch & branch = this->branches[index];
      if (!isCrossed(branch.box, from, way, 1.0)) continue;
      if (branch.num == 0) {
        stack[num++] = index + 1;
        stack[num++] = branch.second;
        continue;
      }
      for (int i = branch.first; i < branch.first + branch.num; i++) {
        double u, v;
        const double fraction = cross(this->triangles[i], from, way, 0.0, &u, &v);
        if (fraction < 0.0) continue;
        all++;
        if (fraction < place) below++;
      }
    }
    if (all % 2 == 0 && below % 2 == 1) return TRUE;
  }
  return FALSE;
}

// *************************************************************************

void
SoX3DParticleForces::addWind(const SbVec3f & direction, const float strength, const float turbulence)
{
  Wind wind;
  wind.direction = direction;
  if (!make_unit(wind.direction)) return;
  wind.strength = strength;
  wind.angle = SbClamp(turbulence, 0.0f, 1.0f) * float(M_PI);
  this->winds.push_back(wind);
}

// The forces do not change during this time, so the result is exact.
void
SoX3DParticleForces::move(SoX3DParticle & particle, const float inversemass, SoX3DRandom & random, const float time) const
{
  particle.age += time;
  SbVec3f acceleration = this->force * inversemass;
  for (const Wind & wind : this->winds) acceleration += random.getDirection(wind.direction, wind.angle) * (wind.strength * inversemass);

  float left = time;
  for (int bounce = 0; bounce < 10; bounce++) {
    const SbVec3f next = particle.position + particle.velocity * left + acceleration * (0.5f * left * left);
    SoX3DSurface::Hit hit;
    hit.fraction = 2.0;
    for (const SoX3DSurface * surface : this->bounds) {
      SoX3DSurface::Hit other;
      if (surface->findHit(particle.position, next, other) && other.fraction < hit.fraction) hit = other;
    }
    if (hit.fraction > 1.0) {
      particle.position = next;
      particle.velocity += acceleration * left;
      return;
    }
    // When it was there. This has to be exact, as the particle would gain or lose energy each time.
    double when = hit.fraction * left;
    const double distance = SbMax(double(hit.face.dot(particle.position - hit.point)), 0.0);
    const double b = hit.face.dot(particle.velocity), c = 0.5 * hit.face.dot(acceleration);
    const double root = b * b - 4.0 * c * distance;
    if (root >= 0.0) {
      const double q = -0.5 * (b + (b < 0.0 ? -std::sqrt(root) : std::sqrt(root)));
      const double times[2] = { c != 0.0 ? q / c : -1.0, q != 0.0 ? distance / q : -1.0 };
      double best = HUGE_VAL;
      for (int i = 0; i < 2; i++) if (times[i] >= 0.0 && times[i] < best) best = times[i];
      if (best <= left) when = best;
    }
    const SbVec3f velocity = particle.velocity + acceleration * float(when);
    particle.velocity = velocity - hit.normal * (2.0f * velocity.dot(hit.normal));
    if (particle.velocity.dot(hit.face) <= 0.0f) {
      // This can be with normals which are not those of the triangle.
      const float into = velocity.dot(hit.face);
      particle.velocity = into < 0.0f ? velocity - hit.face * (2.0f * into) : velocity;
    }
    // Stays on the same side.
    const float size = SbMax(std::fabs(hit.point[0]), SbMax(std::fabs(hit.point[1]), std::fabs(hit.point[2])));
    particle.position = hit.point + hit.face * SbMax(size * 1e-6f, 1e-7f);
    left -= float(when);
    if (!(left > 0.0f)) return;
  }
}

// *************************************************************************

static unsigned int
next_seed(void)
{
  static std::atomic<unsigned int> seed(1);
  return seed++;
}

SoX3DParticles::SoX3DParticles(void)
  : random(next_seed()), pending(0.0), exploded(FALSE)
{
}

SoX3DParticles::~SoX3DParticles()
{
  this->clear();
}

void
SoX3DParticles::clear(void)
{
  this->particles.clear();
  this->updateGeometry(NULL);
  this->pending = 0.0;
  this->exploded = FALSE;
}

// Particles keep the geometry they were created with.
void
SoX3DParticles::updateGeometry(SoNode * geometry)
{
  if (this->geometries.size() == 1 && this->geometries[0] == geometry) return;
  if (geometry) geometry->ref();
  std::vector<int> places(this->geometries.size(), -1);
  std::vector<SoNode *> used;
  for (SoX3DParticle & particle : this->particles) {
    int & place = places[particle.geometry];
    if (place < 0) {
      place = int(used.size());
      used.push_back(this->geometries[particle.geometry]);
      if (used.back()) used.back()->ref();
    }
    particle.geometry = place;
  }
  // The last one is for new particles.
  if (geometry || !used.empty()) used.push_back(geometry);
  for (SoNode * node : this->geometries) if (node) node->unref();
  this->geometries.swap(used);
}

void
SoX3DParticles::add(const Setup & setup, const SoX3DParticleForces & forces, const double time)
{
  SoX3DParticle particle;
  particle.lifetime = this->random.vary(setup.lifetime, setup.variation);
  if (!(particle.lifetime > time)) return;
  if (!setup.emitter->emitParticle(particle, this->random)) return;
  particle.velocity *= this->random.vary(SbMax(setup.emitter->speed.getValue(), 0.0f), SbMax(setup.emitter->variation.getValue(), 0.0f));
  particle.size = setup.size;
  particle.age = 0.0f;
  particle.geometry = SbMax(int(this->geometries.size()) - 1, 0);
  const float mass = setup.emitter->mass.getValue();
  if (time > 0.0) forces.move(particle, mass > 0.0f ? 1.0f / mass : 0.0f, this->random, float(time));
  if (is_finite(particle.position) && is_finite(particle.velocity)) this->particles.push_back(particle);
}

void
SoX3DParticles::moveAll(const Setup & setup, const SoX3DParticleForces & forces, const float time)
{
  const float mass = setup.emitter->mass.getValue();
  const float inverse = mass > 0.0f ? 1.0f / mass : 0.0f;
  size_t num = 0;
  for (SoX3DParticle & particle : this->particles) {
    if (particle.age + time >= particle.lifetime) continue;
    forces.move(particle, inverse, this->random, time);
    if (is_finite(particle.position) && is_finite(particle.velocity)) this->particles[num++] = particle;
  }
  this->particles.resize(num);
}

SbBool
SoX3DParticles::advance(const Setup & setup, const double time)
{
  SoNode * geometry = setup.geometry;
  if (this->geometries.empty() ? geometry != NULL : (this->geometries.size() > 1 || this->geometries[0] != geometry)) this->updateGeometry(geometry);

  setup.emitter->prepareParticles();
  SoX3DParticleForces forces;
  for (SoX3DParticlePhysicsModelNode * model : setup.physics) {
    if (model->enabled.getValue()) model->addForces(forces, setup.emitter->surfaceArea.getValue(), this->random);
  }

  const size_t maximum = size_t(SbClamp(setup.maximum, 0, int(MAXIMUM)));
  const SbBool explosion = setup.emitter->isExplosion();
  const SbBool possible = setup.lifetime > 0.0f && maximum > 0;
  const double rate = possible && !explosion && setup.create ? double(maximum) / setup.lifetime : 0.0;
  if (rate == 0.0) this->pending = 0.0;
  const double longest = double(setup.lifetime) * (1.0 + setup.variation);

  // The wind changes, and the way of a particle is a line when looking for bounds.
  const int steps = int(SbClamp(std::ceil(time / 0.04), 1.0, 100.0));
  const double step = time / steps;
  for (int i = 0; i < steps && time > 0.0; i++) {
    this->moveAll(setup, forces, float(step));
    this->pending += rate * step;
    if (!(this->pending >= 1.0)) continue;
    double num = std::floor(this->pending);
    const double rest = this->pending - num; // since the last one
    this->pending = rest;
    // Does not try those which are gone already.
    num = SbMin(num, std::floor(longest * rate) + 1.0);
    // The first are the oldest.
    for (; num >= 1.0 && this->particles.size() < maximum; num -= 1.0) this->add(setup, forces, (num - 1.0 + rest) / rate);
  }
  if (explosion && !this->exploded && setup.create) {
    this->exploded = TRUE;
    for (size_t i = 0; possible && i < maximum; i++) this->add(setup, forces, 0.0);
  }
  return !explosion || !this->exploded || !this->particles.empty();
}

#endif // HAVE_X3D
