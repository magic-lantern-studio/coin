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

#ifndef COIN_SOX3DCONVEXP_H
#define COIN_SOX3DCONVEXP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <cmath>
#include <vector>

#include <Inventor/SbVec3d.h>

// Convex shapes, and the distance between two of them. This is the algorithm of Gilbert,
// Johnson and Keerthi, which only has to know how far a shape reaches in a direction.
class SoX3DConvex {
public:
  virtual ~SoX3DConvex() { }
  // The point of the shape which is farthest in the direction.
  virtual SbVec3d getSupport(const SbVec3d & direction) const = 0;

  // Stops when the distance is known to be more than the limit, and returns some value
  // above the limit then. In this case, the direction is that from b to a in which there is a
  // plane between them. If it is not more, it can be any value up to the limit.
  static double getDistance(const SoX3DConvex & a, const SoX3DConvex & b, const double limit, SbVec3d * direction = NULL) {
    SbVec3d simplex[4];
    int num = 0;
    SbVec3d nearest = a.getSupport(SbVec3d(1.0, 0.0, 0.0)) - b.getSupport(SbVec3d(-1.0, 0.0, 0.0));
    simplex[num++] = nearest;
    for (int i = 0; i < 100; i++) {
      const double square = nearest.dot(nearest);
      if (!(square >= 0.0)) return HUGE_VAL; // not a number
      // If the origin is on a side of the simplex, only rounding errors are left, and their direction
      // must not be used.
      double largest = 0.0;
      for (int j = 0; j < num; j++) largest = SbMax(largest, simplex[j].dot(simplex[j]));
      if (square <= 1e-26 * largest) return 0.0;
      const double length = std::sqrt(square);
      if (limit < HUGE_VAL && length <= limit) return length;
      const SbVec3d next = a.getSupport(-nearest) - b.getSupport(nearest);
      const double progress = nearest.dot(next);
      if (progress > limit * length) {
        if (direction) *direction = nearest / length;
        return progress / length;
      }
      if (square - progress <= 1e-12 * square) return length;
      for (int j = 0; j < num; j++) {
        if (simplex[j] == next) return length;
      }
      simplex[num++] = next;
      nearest = SoX3DConvex::reduce(simplex, num);
      if (num == 4) return 0.0;
    }
    return nearest.length();
  }

private:
  // Finds the point of a simplex which is nearest to the origin, and removes the corners which
  // it does not need. All four are only left if the origin is inside.
  static SbVec3d reduce(SbVec3d * simplex, int & num) {
    SbVec3d best = simplex[0];
    double smallest = HUGE_VAL;
    int bestset = 1;
    for (int set = 1; set < (1 << num); set++) {
      SbVec3d corners[4];
      int size = 0;
      for (int i = 0; i < num; i++) {
        if (set & (1 << i)) corners[size++] = simplex[i];
      }
      SbVec3d point;
      if (!SoX3DConvex::project(corners, size, point)) continue;
      const double square = point.dot(point);
      if (square < smallest) {
        smallest = square;
        best = point;
        bestset = set;
      }
    }
    int size = 0;
    for (int i = 0; i < num; i++) {
      if (bestset & (1 << i)) simplex[size++] = simplex[i];
    }
    num = size;
    return best;
  }

  // The point nearest to the origin on the plane or line of the corners. Returns FALSE if it is
  // not between them, as it is on a side then, or if they are not independent.
  static SbBool project(const SbVec3d * corners, const int size, SbVec3d & point) {
    const SbVec3d & origin = corners[0];
    if (size == 1) {
      point = origin;
      return TRUE;
    }
    const SbVec3d a = corners[1] - origin;
    if (size == 2) {
      const double square = a.dot(a), part = -origin.dot(a);
      if (!(part > 0.0 && part < square)) return FALSE;
      point = origin + a * (part / square);
      return TRUE;
    }
    const SbVec3d b = corners[2] - origin;
    const SbVec3d normal = a.cross(b);
    const double square = normal.dot(normal);
    if (size == 3) {
      if (!(square > 1e-24 * a.dot(a) * b.dot(b))) return FALSE;
      const double u = -origin.cross(b).dot(normal) / square, v = -a.cross(origin).dot(normal) / square;
      if (!(u > 0.0 && v > 0.0 && u + v < 1.0)) return FALSE;
      point = normal * (origin.dot(normal) / square);
      return TRUE;
    }
    const SbVec3d c = corners[3] - origin;
    const double volume = normal.dot(c);
    if (!(volume * volume > 1e-24 * square * c.dot(c))) return FALSE;
    const double u = -origin.dot(b.cross(c)) / volume, v = -origin.dot(c.cross(a)) / volume, w = -origin.dot(normal) / volume;
    if (!(u > 0.0 && v > 0.0 && w > 0.0 && u + v + w < 1.0)) return FALSE;
    point.setValue(0.0, 0.0, 0.0);
    return TRUE;
  }
};

// The smallest convex shape with some points, such as a triangle, a line or a box.
class SoX3DConvexPoints : public SoX3DConvex {
public:
  SoX3DConvexPoints(const SbVec3d * array, const size_t size) : points(array), num(size) { }
  SbVec3d getSupport(const SbVec3d & direction) const override {
    size_t best = 0;
    double most = -HUGE_VAL;
    for (size_t i = 0; i < this->num; i++) {
      const double value = this->points[i].dot(direction);
      if (value > most) {
        most = value;
        best = i;
      }
    }
    return this->points[best];
  }
private:
  const SbVec3d * points; // of the caller
  size_t num;
};

// The simple shapes are around the origin, and along the y axis.
class SoX3DConvexSphere : public SoX3DConvex {
public:
  SoX3DConvexSphere(const double size) : radius(size) { }
  SbVec3d getSupport(const SbVec3d & direction) const override {
    const double length = direction.length();
    return length > 0.0 ? direction * (this->radius / length) : SbVec3d(this->radius, 0.0, 0.0);
  }
private:
  double radius;
};

class SoX3DConvexCylinder : public SoX3DConvex {
public:
  SoX3DConvexCylinder(const double size, const double length) : radius(size), half(length / 2.0) { }
  SbVec3d getSupport(const SbVec3d & direction) const override {
    return this->getRim(direction, direction[1] < 0.0 ? -this->half : this->half);
  }
protected:
  SbVec3d getRim(const SbVec3d & direction, const double y) const {
    const double length = std::sqrt(direction[0] * direction[0] + direction[2] * direction[2]);
    const double factor = length > 0.0 ? this->radius / length : 0.0;
    return SbVec3d(direction[0] * factor, y, direction[2] * factor);
  }
  double radius, half;
};

class SoX3DConvexCone : public SoX3DConvexCylinder {
public:
  SoX3DConvexCone(const double size, const double length) : SoX3DConvexCylinder(size, length) { }
  SbVec3d getSupport(const SbVec3d & direction) const override {
    const SbVec3d top(0.0, this->half, 0.0), rim = this->getRim(direction, -this->half);
    return top.dot(direction) > rim.dot(direction) ? top : rim;
  }
};

#endif // !COIN_SOX3DCONVEXP_H
