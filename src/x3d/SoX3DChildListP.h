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
