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

#ifndef COIN_SOX3DBINDINGSTACKP_H
#define COIN_SOX3DBINDINGSTACKP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <vector>

#include <Inventor/SbBasic.h>
#include <Inventor/SbTime.h>

class SoX3DBindableNode;

// The bindable nodes of one kind in a scene, with the bound one at the end. A
// node which is destroyed is removed.
class SoX3DBindingStack {
public:
  SoX3DBindingStack(void) : hascandidate(FALSE) { }
  ~SoX3DBindingStack();

  // The nodes which use this stack. The candidate is bound if there was
  // none before, and no other node is bound.
  void setNodes(const std::vector<SoX3DBindableNode *> & nodes, SoX3DBindableNode * candidate);
  void bind(SoX3DBindableNode * node, const SbBool on);
  void remove(SoX3DBindableNode * node);
  SoX3DBindableNode * getBound(void) const {
    return this->stack.empty() ? NULL : this->stack.back();
  }

private:
  std::vector<SoX3DBindableNode *> nodes;
  std::vector<SoX3DBindableNode *> stack;
  SbBool hascandidate;
};

#endif // !COIN_SOX3DBINDINGSTACKP_H
