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
