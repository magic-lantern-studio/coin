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

#ifndef COIN_SOX3DPARTICLESP_H
#define COIN_SOX3DPARTICLESP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <cmath>
#include <random>
#include <vector>

#include <Inventor/SbBox3f.h>
#include <Inventor/SbVec2f.h>
#include <Inventor/SbVec3f.h>

class SoNode;
class SoX3DMesh;
class SoX3DParticleEmitterNode;
class SoX3DParticlePhysicsModelNode;

class SoX3DRandom {
public:
  SoX3DRandom(const unsigned int seed) : engine(seed) { }

  // From 0 to 1, but never 1.
  float get(void) { return float(this->engine() >> 8) / 16777216.0f; }
  // The variation is a proportion of the value. The result is not negative.
  float vary(const float value, const float variation) {
    const float low = SbMax(value * (1.0f - variation), 0.0f);
    return low + (value * (1.0f + variation) - low) * this->get();
  }
  SbVec3f getDirection(void) { return this->getDirection(SbVec3f(0.0f, 0.0f, 1.0f), float(M_PI)); }
  // At most the angle away from the axis, with the same probability for each solid angle. Any direction
  // if the axis has no length.
  SbVec3f getDirection(const SbVec3f & axis, const float angle);

private:
  std::mt19937 engine;
};

struct SoX3DParticle {
  SbVec3f position, velocity;
  SbVec2f size;
  float age, lifetime;
  int geometry; // index for SoX3DParticles
};

// The triangles of a geometry node.
class SoX3DSurface {
public:
  SoX3DSurface(void) : node(NULL), nodeid(0), solid(TRUE) { }

  // Does nothing if the node has not changed.
  void set(SoNode * geometry);
  void set(const SoX3DMesh & mesh);

  SbBool isEmpty(void) const { return this->triangles.empty(); }
  SbBool isSolid(void) const { return this->solid; }

  struct Hit {
    double fraction; // of the way
    SbVec3f point;
    SbVec3f normal, face; // the second one is that of the triangle. Both are for the side which was hit.
  };
  // Returns FALSE if nothing is between the points.
  SbBool findHit(const SbVec3f & from, const SbVec3f & to, Hit & hit) const;

  // Both return FALSE if there is none.
  SbBool getPointOn(SoX3DRandom & random, SbVec3f & point, SbVec3f & normal) const;
  SbBool getPointInside(SoX3DRandom & random, SbVec3f & point) const;

private:
  struct Triangle {
    SbVec3f points[3], normals[3];
    SbVec3f face;
  };
  struct Branch {
    SbBox3f box;
    int first, num; // triangles, or 0 if there are other branches
    int second;     // the first one is next
  };
  void finish(void);
  int build(const int first, const int num);
  static SbBool isCrossed(const SbBox3f & box, const SbVec3f & from, const SbVec3f & way, const double end);
  static double cross(const Triangle & triangle, const SbVec3f & from, const SbVec3f & way, const double tolerance, double * u, double * v);

  SoNode * node;
  SbUniqueId nodeid;
  SbBool solid;
  std::vector<Triangle> triangles;
  std::vector<Branch> branches;
  std::vector<double> areas; // sums
};

// What the physics models do to the particles.
class SoX3DParticleForces {
public:
  SoX3DParticleForces(void) : force(0.0f, 0.0f, 0.0f) { }

  void addForce(const SbVec3f & more) { this->force += more; }
  void addWind(const SbVec3f & direction, const float strength, const float turbulence);
  void addBounds(const SoX3DSurface * surface) { this->bounds.push_back(surface); }

  SbBool hasBounds(void) const { return !this->bounds.empty(); }
  void move(SoX3DParticle & particle, const float inversemass, SoX3DRandom & random, const float time) const;

private:
  struct Wind {
    SbVec3f direction;
    float strength, angle;
  };
  SbVec3f force;
  std::vector<Wind> winds;
  std::vector<const SoX3DSurface *> bounds;
};

// The particles of a system.
class SoX3DParticles {
public:
  SoX3DParticles(void);
  ~SoX3DParticles();

  struct Setup {
    SoX3DParticleEmitterNode * emitter;
    std::vector<SoX3DParticlePhysicsModelNode *> physics;
    SoNode * geometry;
    SbVec2f size;
    float lifetime, variation;
    int maximum;
    SbBool create;
  };
  void clear(void);
  // Returns FALSE if there are none, and there will not be any more.
  SbBool advance(const Setup & setup, const double time);

  std::vector<SoX3DParticle> particles;
  std::vector<SoNode *> geometries;

  // There can not be more than this.
  static const int MAXIMUM = 100000;

private:
  SoX3DParticles(const SoX3DParticles &); // not implemented
  SoX3DParticles & operator=(const SoX3DParticles &);

  void add(const Setup & setup, const SoX3DParticleForces & forces, const double time);
  void moveAll(const Setup & setup, const SoX3DParticleForces & forces, const float time);
  void updateGeometry(SoNode * geometry);

  SoX3DRandom random;
  double pending; // particles to add
  SbBool exploded;
};

#endif // !COIN_SOX3DPARTICLESP_H
