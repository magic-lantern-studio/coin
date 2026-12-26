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

#include "x3d/SoX3DDeformerP.h"

#include <atomic>
#include <map>
#include <mutex>

#include <Inventor/nodes/SoNode.h>

namespace {
  // Which deformers there are for a node. The first one is used.
  struct Registry {
    std::recursive_mutex mutex;
    std::multimap<const SoNode *, SoX3DDeformer *> deformers;
    std::atomic<int> num;
  };
  Registry & get_registry(void) {
    static Registry * registry = new Registry(); // nodes can be destroyed after static objects
    return *registry;
  }
}

SoX3DDeformer::SoX3DDeformer(void)
  : touching(FALSE)
{
}

SoX3DDeformer::~SoX3DDeformer()
{
  this->setNodes(NULL, NULL);
}

void
SoX3DDeformer::setNodes(SoNode * coord, SoNode * normal)
{
  Registry & registry = get_registry();
  SoNode * nodes[2] = { coord, normal };
  SbBool changed = FALSE;
  for (int i = 0; i < 2; i++) {
    SoNode * old = this->parts[i].node;
    if (nodes[i] == old) continue;
    changed = TRUE;
    {
      const std::lock_guard<std::recursive_mutex> lock(registry.mutex);
      for (auto it = registry.deformers.lower_bound(old); old && it != registry.deformers.end() && it->first == old; ++it) {
        if (it->second != this) continue;
        registry.deformers.erase(it);
        registry.num--;
        break;
      }
      this->parts[i].node = nodes[i];
      this->parts[i].valid = FALSE;
      if (nodes[i]) {
        nodes[i]->ref();
        registry.deformers.insert(std::make_pair(static_cast<const SoNode *>(nodes[i]), this));
        registry.num++;
      }
    }
    if (nodes[i]) nodes[i]->touch();
    if (old) {
      old->touch();
      old->unref();
    }
  }
  if (changed) this->invalidate();
}

void
SoX3DDeformer::invalidate(void)
{
  if (this->touching) return;
  this->touching = TRUE;
  for (int i = 0; i < 2; i++) {
    // Nothing has used it since the last change if it is not valid.
    if (!this->parts[i].valid) continue;
    this->parts[i].valid = FALSE;
    if (this->parts[i].node) this->parts[i].node->touch();
  }
  this->touching = FALSE;
}

SoX3DDeformer *
SoX3DDeformer::find(const SoNode * node, const int part)
{
  Registry & registry = get_registry();
  for (auto it = registry.deformers.lower_bound(node); it != registry.deformers.end() && it->first == node; ++it) {
    if (it->second->parts[part].node == node) return it->second;
  }
  return NULL;
}

const SbVec3f *
SoX3DDeformer::get(const int index, const SbVec3f * values, const int num)
{
  Part & part = this->parts[index];
  if (!part.valid || part.source != values || part.num != num) {
    part.source = values;
    part.num = num;
    part.valid = TRUE;
    // Another array each time, as a mesh finds out that its source has changed by that.
    Vectors moved(values, values + num);
    part.used = index == 0 ? this->deform(moved) : this->deformNormals(moved);
    if (part.used) part.values.swap(moved);
  }
  return part.used ? part.values.data() : values;
}

const SbVec3f *
SoX3DDeformer::getCoords(SoNode * node, const SbVec3f * values, const int num)
{
  Registry & registry = get_registry();
  if (registry.num == 0 || num <= 0) return values;
  const std::lock_guard<std::recursive_mutex> lock(registry.mutex);
  SoX3DDeformer * deformer = SoX3DDeformer::find(node, 0);
  return deformer ? deformer->get(0, values, num) : values;
}

const SbVec3f *
SoX3DDeformer::getNormals(SoNode * node, const SbVec3f * values, const int num)
{
  Registry & registry = get_registry();
  if (registry.num == 0 || num <= 0) return values;
  const std::lock_guard<std::recursive_mutex> lock(registry.mutex);
  SoX3DDeformer * deformer = SoX3DDeformer::find(node, 1);
  return deformer ? deformer->get(1, values, num) : values;
}

#endif // HAVE_X3D
