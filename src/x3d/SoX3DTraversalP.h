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

#ifndef COIN_SOX3DTRAVERSALP_H
#define COIN_SOX3DTRAVERSALP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/misc/SoChildList.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/nodes/SoNode.h>

// Things which make the traversal of large scenes faster.
namespace SoX3DTraversal {

// The number of the frame while an SoX3DScene is drawn, for the current thread. It is 0
// otherwise. A scene in another one does not change it.
class Frame {
public:
  Frame(const unsigned int number) : old(current()) { if (this->old == 0) current() = number; }
  ~Frame() { current() = this->old; }
  static unsigned int get(void) { return current(); }

private:
  Frame(const Frame &); // not implemented
  Frame & operator=(const Frame &);
  static unsigned int & current(void);
  const unsigned int old;
};

// If a node is in a scene several times, it would get its own render cache already in the
// first frame. Normally Coin does not make render caches of what contains another one, so
// the nodes above it would never get one, which is much more important. Because of this,
// such a node waits for some frames.
class Sharing {
public:
  Sharing(void) : first(0), last(0), count(0), shared(FALSE) { }

  // For each rendering. Returns TRUE if the node should be drawn without its own cache.
  SbBool isWaiting(void) {
    const unsigned int frame = Frame::get();
    if (frame == 0) return FALSE; // not in an SoX3DScene
    if (frame != this->last) {
      // It is not drawn while the nodes above it have a cache.
      if (frame != this->last + 1) this->first = frame;
      this->shared = this->count > 1;
      this->count = 0;
      this->last = frame;
    }
    this->count++;
    if (!this->shared && this->count < 2) return FALSE;
    // Something above it can be animated, and stop later. This tries again less and less often.
    static const unsigned int FRAMES = 5;
    const unsigned int age = frame - this->first;
    unsigned int start = 64;
    while (start <= age / 4) start *= 4;
    return age < FRAMES || (age >= start && age - start < FRAMES);
  }

private:
  // Several threads can draw the same node.
  std::atomic<unsigned int> first, last, count;
  std::atomic<int> shared;
};

// Whether all nodes are X3D nodes. These do not change the matrix for the nodes after them.
inline SbBool
isIndependent(const SoChildList & children)
{
  for (int i = 0; i < children.getLength(); i++) {
    // The class of an application can be different, also if it is derived from an X3D node.
    const SbName name = children[i]->getTypeId().getName();
    if (strncmp(name.getString(), "X3D", 3) != 0 || !SoX3DTypeInfo::find(name.getString() + 3)) return FALSE;
  }
  return TRUE;
}

// Goes to the next node of the path without looking at the nodes before it, which are
// independent. Returns FALSE if the action is not on the way to only one node.
inline SbBool
getMatrix(SoGetMatrixAction * action, const SoChildList & children)
{
  int num;
  const int * indices;
  if (action->getPathCode(num, indices) != SoAction::IN_PATH || num != 1 || indices[0] >= children.getLength()) return FALSE;
  SoNode * node = children[indices[0]];
  action->getState()->push();
  action->pushCurPath(indices[0], node);
  action->traverse(node);
  action->popCurPath(SoAction::IN_PATH);
  action->getState()->pop();
  return TRUE;
}

} // namespace SoX3DTraversal

#endif // !COIN_SOX3DTRAVERSALP_H
