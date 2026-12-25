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

#ifndef COIN_SOX3DPICKERP_H
#define COIN_SOX3DPICKERP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <functional>
#include <map>
#include <memory>
#include <set>
#include <vector>

#include <Inventor/SbBox3f.h>
#include <Inventor/SbMatrix.h>
#include <Inventor/SbVec3d.h>
#include <Inventor/SbVec3f.h>
#include <Inventor/SbVec4f.h>

class SoCallbackAction;
class SoNode;
class SoPrimitiveVertex;
class SoX3DConvex;
class SoX3DPickableGroup;

// Finds what the geometry of a pick sensor touches. All of it is computed in the coordinate
// system of the sensor, as each primitive has a simple shape there. Distances are those in the
// scene.
class SoX3DPicker {
public:
  struct Vertex {
    SbVec3f point, normal;
    SbVec4f texcoord;
  };
  // What a shape consists of, in its own coordinate system.
  struct Mesh {
    std::vector<Vertex> triangles, lines; // three and two for each
    std::vector<Vertex> points;
  };
  // A shape at a place in the scene.
  struct Object {
    SoNode * shape;
    SoNode * reported; // the shape, or an Inline or prototype it is in
    SbMatrix matrix;   // to the scene
    SbBox3f box;       // in its own coordinate system
  };
  typedef std::vector<Object> Objects;
  struct Hit {
    SoNode * node;
    double distance;
    SbVec3f point, normal, texcoord;
  };
  typedef std::vector<Hit> Hits;
  typedef std::function<SbBool (const SoX3DPickableGroup *)> Filter;

  // Adds the shapes in a node which is at a place in the scene. Those which contain
  // the sensor are not reported instead of what is in them.
  void addObjects(SoNode * target, const SbMatrix & matrix, const Filter & filter, const std::set<const SoNode *> & above, Objects & objects);

  // These add what is touched. The matrix is that of the sensor.
  void pickLines(const Objects & objects, SoNode * geometry, const SbMatrix & sensor, const SbBool bounds, Hits & hits);
  void pickPoints(const Objects & objects, SoNode * geometry, const SbMatrix & sensor, const SbBool bounds, Hits & hits);
  // The distances are those to the center, which is in the coordinate system of the sensor.
  void pickConvex(const Objects & objects, const SoX3DConvex & convex, const SbBox3f & box, const SbVec3f & center, const SbMatrix & sensor,
                  const SbBool bounds, Hits & hits);
  void pickVolume(const Objects & objects, SoNode * geometry, const SbMatrix & sensor, const SbBool bounds, Hits & hits);

  // Forgets the shapes which have not been used since the last call.
  void removeUnused(void);

private:
  struct Entry {
    Entry(void) : id(0), hasbox(FALSE), used(FALSE) { }
    SbUniqueId id; // of the node when this was computed
    SbBool hasbox;
    SbBox3f box;
    std::shared_ptr<const Mesh> mesh;
    SbBool used;
  };
  class Collector;
  class Placed;

  Entry & getEntry(SoNode * node);
  const SbBox3f & getBox(SoNode * node);
  const Mesh & getMesh(SoNode * node);

  std::map<const SoNode *, Entry> entries;
};

#endif // !COIN_SOX3DPICKERP_H
