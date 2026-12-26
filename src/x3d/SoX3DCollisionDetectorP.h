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

#ifndef COIN_SOX3DCOLLISIONDETECTORP_H
#define COIN_SOX3DCOLLISIONDETECTORP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <map>
#include <set>
#include <utility>
#include <vector>

#include <Inventor/SbDPRotation.h>
#include <Inventor/SbVec3d.h>

class SoNode;
class SoX3DCollisionCollection;
class SoX3DNBodyCollidableNode;

// Where something is, without scaling.
class SoX3DPlace {
public:
  SoX3DPlace(void) : position(0.0, 0.0, 0.0), rotation(SbDPRotation::identity()) { }
  SoX3DPlace(const SbVec3d & where, const SbDPRotation & how) : position(where), rotation(how) { }

  // The result for something which has the other place relative to this one.
  SoX3DPlace combine(const SoX3DPlace & inner) const {
    return SoX3DPlace(this->move(inner.position), inner.rotation * this->rotation);
  }
  SbVec3d move(const SbVec3d & point) const {
    SbVec3d moved;
    this->rotation.multVec(point, moved);
    return moved + this->position;
  }

  SbVec3d position;
  SbDPRotation rotation;
};

// A contact.
struct SoX3DTouch {
  SoX3DNBodyCollidableNode * nodes[2];
  int bodies[2]; // or -1
  int indices[2]; // of the items
  SbVec3d position, normal; // from the first one to the second one
  double depth;
};

// Finds where the objects in a CollisionCollection touch each other. Without the library, it finds nothing.
class SoX3DCollisionDetector {
public:
  SoX3DCollisionDetector(void);
  ~SoX3DCollisionDetector();

  // Uses the objects which are in the collection now, at the places in their fields.
  void update(const SoX3DCollisionCollection * collection);

  class Shape;
  struct Item {
    SoX3DNBodyCollidableNode * node; // the one in the collection
    SoX3DPlace place;                // of this node
    int body;                        // or -1. Those of the same body do not touch
    SbBool moving;
    SoX3DPlace offset;               // of the geometry
    Shape * shape;
  };
  // The places and bodies can be changed after an update.
  std::vector<Item> items;

  // Numbers of bodies, the lower one first.
  typedef std::set<std::pair<int, int> > Pairs;

  // The pairs are ignored. Optionally also those which do not move.
  void find(std::vector<SoX3DTouch> & touches, const SbBool movingonly, const Pairs & ignored);

  // There can not be more than this.
  static const int MAXIMUM = 20000;

private:
  SoX3DCollisionDetector(const SoX3DCollisionDetector &); // not implemented
  SoX3DCollisionDetector & operator=(const SoX3DCollisionDetector &);

  void collect(SoNode * node, const SbBool exact, std::set<const SoNode *> & done);
  void abandon(void);

  class Engine;
  Engine * engine;
  std::map<const SoNode *, Shape *> shapes; // for the nodes in the collection
  SbBool failed;
};

#endif // !COIN_SOX3DCOLLISIONDETECTORP_H
