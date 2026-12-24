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

#include "x3d/SoX3DWeakNodeP.h"

#include <map>
#include <set>

#include <Inventor/nodes/SoNode.h>
#include <Inventor/sensors/SoNodeSensor.h>

#include "coindefs.h"

// There is only one sensor for each node, which exists as long as that. Coin makes
// a list of the sensors when the node is destroyed, so none of them can be deleted
// by another then.
class SoX3DNodeWatcher : public SoNodeSensor {
public:
  static SoX3DNodeWatcher * get(SoNode * node) {
    if (!all) all = new std::map<const SoNode *, SoX3DNodeWatcher *>;
    SoX3DNodeWatcher * & watcher = (*all)[node];
    if (!watcher) {
      watcher = new SoX3DNodeWatcher;
      watcher->attach(node);
    }
    return watcher;
  }
  void notify(SoNotList * COIN_UNUSED_ARG(list)) override { } // changes are not interesting

  std::set<SoX3DWeakNode *> listeners;

private:
  void dyingReference(void) override {
    SoNode * node = this->getAttachedNode();
    all->erase(node);
    if (all->empty()) {
      delete all;
      all = NULL;
    }
    this->detach();
    // Each of these can remove others.
    while (!this->listeners.empty()) {
      SoX3DWeakNode * listener = *this->listeners.begin();
      this->listeners.erase(this->listeners.begin());
      listener->node = NULL;
      listener->watcher = NULL;
      const SoX3DWeakNode::Callback callback = listener->destroyed;
      if (callback) callback(node);
    }
    delete this;
  }
  static std::map<const SoNode *, SoX3DNodeWatcher *> * all;
};

std::map<const SoNode *, SoX3DNodeWatcher *> * SoX3DNodeWatcher::all = NULL;

SoX3DWeakNode::SoX3DWeakNode(SoNode * watched, const Callback & callback)
  : node(watched), watcher(watched ? SoX3DNodeWatcher::get(watched) : NULL), destroyed(callback)
{
  if (this->watcher) this->watcher->listeners.insert(this);
}

SoX3DWeakNode::~SoX3DWeakNode()
{
  if (this->watcher) this->watcher->listeners.erase(this);
}

#endif // HAVE_X3D
