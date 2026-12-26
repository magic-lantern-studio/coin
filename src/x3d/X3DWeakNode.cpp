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
