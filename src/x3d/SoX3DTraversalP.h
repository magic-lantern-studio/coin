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
