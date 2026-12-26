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
