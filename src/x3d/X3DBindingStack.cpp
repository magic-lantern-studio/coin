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
