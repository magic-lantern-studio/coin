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

#ifndef COIN_SOX3DCHILDLISTP_H
#define COIN_SOX3DCHILDLISTP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <atomic>
#include <vector>

#include <Inventor/misc/SoChildList.h>
#include <Inventor/nodes/SoInfo.h>
#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

// Changes whenever the children of any X3D grouping node change.
extern std::atomic<unsigned int> so_x3d_structure_version;

// Keeps the child list of a node equal to the nodes in its fields. A node
// field can contain NULL. To keep the traversal code simple, and the indices
// equal, the child list then has an SoInfo node in that position.
class SoX3DChildList {
public:
  SoX3DChildList(void) : valid(FALSE), updating(FALSE) { }

  SbBool isValid(void) const { return this->valid; }
  SbBool isUpdating(void) const { return this->updating; }
  void invalidate(void) { this->valid = FALSE; }

  void update(SoChildList & list, const std::vector<SoNode *> & nodes) {
#ifdef COIN_THREADSAFE
    this->mutex.lock();
#endif // COIN_THREADSAFE
    if (!this->valid) {
      this->updating = TRUE;
      SoX3DChildList::synchronize(list, nodes);
      this->updating = FALSE;
      this->valid = TRUE;
    }
#ifdef COIN_THREADSAFE
    this->mutex.unlock();
#endif // COIN_THREADSAFE
  }

private:
  static SbBool same(SoNode * node, SoNode * listed) {
    return node ? node == listed : listed->getTypeId() == SoInfo::getClassTypeId();
  }

  // Only touches the children which differ, since removing a node from an
  // SoChildList truncates all paths which go through it.
  static void synchronize(SoChildList & list, const std::vector<SoNode *> & nodes) {
    const int num = int(nodes.size());
    int first = 0;
    while (first < num && first < list.getLength() &&
           same(nodes[first], list[first])) first++;
    int last = 0; // equal nodes at the end
    while (last < num - first && last < list.getLength() - first &&
           same(nodes[num - 1 - last], list[list.getLength() - 1 - last])) last++;

    while (list.getLength() > first + last) list.remove(list.getLength() - 1 - last);
    for (int i = first; i < num - last; i++) {
      SoNode * node = nodes[i] ? nodes[i] : new SoInfo;
      if (i == list.getLength()) list.append(node);
      else list.insert(node, i);
    }
  }

  SbBool valid;
  SbBool updating;
#ifdef COIN_THREADSAFE
  SbMutex mutex;
#endif // COIN_THREADSAFE
};

#endif // !COIN_SOX3DCHILDLISTP_H
