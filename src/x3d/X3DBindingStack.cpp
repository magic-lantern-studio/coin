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

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif // HAVE_CONFIG_H

#ifdef HAVE_X3D

#include "x3d/SoX3DBindingStackP.h"

#include <algorithm>

#include <Inventor/X3Dnodes/SoX3DBindableNode.h>

#include "x3d/SoX3DEventsP.h"

SoX3DBindingStack::~SoX3DBindingStack()
{
  for (size_t i = 0; i < this->nodes.size(); i++) this->nodes[i]->stack = NULL;
}

void
SoX3DBindingStack::setNodes(const std::vector<SoX3DBindableNode *> & newnodes, SoX3DBindableNode * candidate)
{
  const SbBool first = !this->hascandidate;
  this->hascandidate = candidate != NULL;
  const std::vector<SoX3DBindableNode *> old = this->nodes;
  for (size_t i = 0; i < old.size(); i++) {
    if (std::find(newnodes.begin(), newnodes.end(), old[i]) == newnodes.end()) this->remove(old[i]);
  }
  for (size_t i = 0; i < newnodes.size(); i++) {
    // A node can only be in one scene at a time.
    if (newnodes[i]->stack == this) continue;
    if (newnodes[i]->stack) newnodes[i]->stack->remove(newnodes[i]);
    newnodes[i]->stack = this;
    this->nodes.push_back(newnodes[i]);
  }
  // One which was bound by an event stays.
  if (first && candidate && this->stack.empty()) this->bind(candidate, TRUE);
}

void
SoX3DBindingStack::bind(SoX3DBindableNode * node, const SbBool on)
{
  SoX3DBindableNode * bound = this->getBound();
  if (on ? node == bound : std::find(this->stack.begin(), this->stack.end(), node) == this->stack.end()) {
    return;
  }
  this->stack.erase(std::remove(this->stack.begin(), this->stack.end(), node), this->stack.end());
  if (on) this->stack.push_back(node);
  SoX3DBindableNode * newbound = this->getBound();
  if (newbound == bound) return;

  // Both events have the same time. They may cause changes to the scene, and so
  // to the stack.
  const SbTime now = SoX3DEvents::getTime();
  if (bound) bound->setBound(FALSE, now);
  if (newbound && newbound == this->getBound()) newbound->setBound(TRUE, now);
}

void
SoX3DBindingStack::remove(SoX3DBindableNode * node)
{
  this->nodes.erase(std::remove(this->nodes.begin(), this->nodes.end(), node), this->nodes.end());
  node->stack = NULL;
  this->bind(node, FALSE);
}

#endif // HAVE_X3D
