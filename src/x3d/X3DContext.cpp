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

#include "x3d/SoX3DContextP.h"

#include <deque>
#include <set>

#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/fields/SoField.h>
#include <Inventor/fields/SoFieldContainer.h>
#include <Inventor/lists/SoAuditorList.h>

SoX3DScene *
SoX3DContext::getScene(void) const
{
  return this->getTop()->scene;
}

const SoX3DContext *
SoX3DContext::getTop(void) const
{
  const SoX3DContext * context = this;
  while (context->parent) context = context->parent.get();
  return context;
}

SbBool
SoX3DContext::isInside(const SoX3DInterface * other) const
{
  for (const SoX3DContext * context = this; context; context = context->parent.get()) {
    if (context->instance == other) return TRUE;
  }
  return FALSE;
}

void
SoX3DContext::setName(const std::string & name, const SoX3DNodeRef & ref)
{
  if (!ref.node) {
    this->names.erase(name);
    return;
  }
  Name entry;
  entry.ref = ref;
  entry.node = std::make_shared<SoX3DWeakNode>(ref.node);
  this->names[name] = entry;
}

const SoX3DNodeRef *
SoX3DContext::findName(const std::string & name) const
{
  const std::map<std::string, Name>::const_iterator it = this->names.find(name);
  return it != this->names.end() && it->second.node->get() ? &it->second.ref : NULL;
}

SoX3DNodeRef
SoX3DContext::getRef(SoNode * node, const SoX3DContext * viewer)
{
  SoX3DNodeRef result;
  if (!node) return result;
  result.node = node;
  result.info = SoX3DTypeInfo::find(node->getTypeId());
  result.instances = 1.0;
  result.links = SoX3DInterface::find(node, viewer);
  return result;
}

// Names are found in the scene or instance, and then in what that is in.
std::shared_ptr<SoX3DPrototype>
SoX3DContext::findPrototype(const std::string & name, const SbBool external) const
{
  for (const SoX3DContext * context = this; context; context = context->parent.get()) {
    for (size_t i = context->prototypes.size(); i > 0; i--) {
      const std::shared_ptr<SoX3DPrototype> & prototype = context->prototypes[i - 1];
      if (prototype->name == name && prototype->external == external) return prototype;
    }
  }
  return std::shared_ptr<SoX3DPrototype>();
}

void
SoX3DContext::removeInvalidRoutes(void)
{
  Routes valid;
  for (size_t i = 0; i < this->routes.size(); i++) {
    if (this->routes[i]->isValid()) valid.push_back(this->routes[i]);
  }
  if (valid.size() < this->routes.size()) this->routes.swap(valid);
}

void
SoX3DContext::setImport(const std::string & name, SoNode * inlinenode, const std::string & exported)
{
  const Import import = { std::make_shared<SoX3DWeakNode>(inlinenode), exported };
  this->imports[name] = import;
}

void
SoX3DContext::addLibrary(const std::shared_ptr<SoX3DLibrary> & other) const
{
  if (!other || other == this->library) return;
  for (size_t i = 0; i < this->library->others.size(); i++) {
    if (this->library->others[i] == other) return;
  }
  this->library->others.push_back(other);
}

SbBool
SoX3DContext::findAbove(const SoBase * node, const std::function<SbBool (const SoBase *)> & found,
                        const SoBase * last)
{
  std::set<const SoBase *> visited;
  std::deque<const SoBase *> nodes(1, node);
  while (!nodes.empty()) {
    const SoBase * current = nodes.front();
    nodes.pop_front();
    if (!visited.insert(current).second) continue;
    if (found(current)) return TRUE;
    if (current == last) continue;
    const SoAuditorList & auditors = current->getAuditors();
    for (int i = 0; i < auditors.getLength(); i++) {
      if (auditors.getType(i) == SoNotRec::PARENT) nodes.push_back(static_cast<SoBase *>(auditors.getObject(i)));
      else if (auditors.getType(i) == SoNotRec::FIELD) {
        const SoFieldContainer * container = static_cast<SoField *>(auditors.getObject(i))->getContainer();
        if (container) nodes.push_back(container);
      }
    }
  }
  return FALSE;
}

void
SoX3DContext::copy(const SoX3DContext & from, SoX3DInterfaceCopies & copies)
{
  this->instance = copies.get(from.instance);
  this->prototypes = from.prototypes;
  this->library = from.library;
  this->encoding = from.encoding;
  this->url = from.url;
  this->readcontext = from.readcontext;
  std::map<std::string, Name>::const_iterator it;
  for (it = from.names.begin(); it != from.names.end(); ++it) {
    if (it->second.node->get()) this->setName(it->first, it->second.ref.copy(copies));
  }
  std::map<std::string, Import>::const_iterator import;
  for (import = from.imports.begin(); import != from.imports.end(); ++import) {
    SoNode * node = import->second.inlinenode->get();
    if (node && (node = copies.find(node)) != NULL) this->setImport(import->first, node, import->second.exported);
  }
  for (size_t i = 0; i < from.routes.size(); i++) {
    const Route & route = *from.routes[i];
    if (!route.isValid()) continue;
    const SoX3DNodeRef source = route.nodes[0].copy(copies), destination = route.nodes[1].copy(copies);
    if (!source.node || !destination.node) continue;
    this->routes.push_back(std::make_shared<Route>(source, route.fields[0], destination, route.fields[1]));
  }
}

#endif // HAVE_X3D
