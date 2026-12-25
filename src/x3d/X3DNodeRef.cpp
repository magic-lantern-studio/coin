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

#include "x3d/SoX3DNodeRefP.h"

#include <Inventor/C/tidbits.h>
#include <Inventor/SbName.h>
#include <Inventor/X3Dnodes/SoX3DScript.h>
#include <Inventor/fields/SoField.h>
#include <Inventor/lists/SoFieldList.h>
#include <Inventor/nodes/SoNode.h>

#include "tidbitsp.h"
#include "x3d/SoX3DContextP.h"
#include "x3d/SoX3DWeakNodeP.h"

// The instances of prototypes, by their first node. Those which contain others
// are after them.
struct SoX3DInstances {
  std::unique_ptr<SoX3DWeakNode> node;
  std::vector<std::shared_ptr<const SoX3DInterface> > interfaces;
};
static std::map<const SoNode *, SoX3DInstances> * instances = NULL;

static void
cleanup(void)
{
  delete instances;
  instances = NULL;
}

SoX3DInterface::~SoX3DInterface()
{
}

void
SoX3DInterface::addField(const std::string & fieldname, const std::string & type,
                         const SoX3DTypeInfo::AccessType access)
{
  const Field field = { type, access, std::vector<Target>(), std::shared_ptr<SoField>() };
  if (this->fields.insert(std::make_pair(fieldname, field)).second) this->order.push_back(fieldname);
}

void
SoX3DInterface::addTarget(const std::string & fieldname, const Target & target)
{
  this->fields[fieldname].targets.push_back(target);
  std::unique_ptr<SoX3DWeakNode> & node = this->nodes[target.node];
  if (!node) node.reset(new SoX3DWeakNode(target.node, [this](SoNode * destroyed) { this->removeTargets(destroyed); }));
}

void
SoX3DInterface::setValue(const std::string & fieldname, const SoField & value)
{
  Field & field = this->fields[fieldname];
  if (!field.targets.empty()) return;
  field.value.reset(static_cast<SoField *>(value.getTypeId().createInstance()));
  field.value->copyFrom(value);
}

void
SoX3DInterface::removeTargets(const SoNode * node)
{
  std::map<std::string, Field>::iterator it;
  for (it = this->fields.begin(); it != this->fields.end(); ++it) {
    std::vector<Target> & targets = it->second.targets;
    for (size_t i = targets.size(); i > 0; i--) {
      if (targets[i - 1].node == node) targets.erase(targets.begin() + (i - 1));
    }
  }
  this->nodes.erase(node);
}

void
SoX3DInterface::setDefaultNodes(const std::string & fieldname, const std::vector<SoNode *> & values)
{
  std::vector<std::shared_ptr<SoX3DWeakNode> > & list = this->defaults[fieldname];
  list.clear();
  for (size_t i = 0; i < values.size(); i++) list.push_back(std::make_shared<SoX3DWeakNode>(values[i]));
}

SbBool
SoX3DInterface::isDefault(const std::string & fieldname, const std::vector<SoNode *> & values) const
{
  const std::map<std::string, std::vector<std::shared_ptr<SoX3DWeakNode> > >::const_iterator it = this->defaults.find(fieldname);
  if (it == this->defaults.end() || it->second.size() != values.size()) return FALSE;
  for (size_t i = 0; i < values.size(); i++) {
    if (it->second[i]->get() != values[i]) return FALSE;
  }
  return TRUE;
}

void
SoX3DInterface::add(SoNode * node, const std::shared_ptr<const SoX3DInterface> & interface)
{
  if (!instances) {
    instances = new std::map<const SoNode *, SoX3DInstances>;
    coin_atexit(static_cast<coin_atexit_f *>(cleanup), CC_ATEXIT_NORMAL);
  }
  SoX3DInstances & entry = (*instances)[node];
  if (!entry.node) {
    entry.node.reset(new SoX3DWeakNode(node, [](SoNode * destroyed) {
      if (!instances) return;
      // What is in it can be destroyed later than the entry.
      const std::map<const SoNode *, SoX3DInstances>::iterator it = instances->find(destroyed);
      if (it == instances->end()) return;
      const SoX3DInstances removed = std::move(it->second);
      instances->erase(it);
    }));
  }
  entry.interfaces.push_back(interface);
}

std::shared_ptr<const SoX3DInterface>
SoX3DInterface::find(const SoNode * node, const SoX3DContext * viewer)
{
  if (instances) {
    const std::map<const SoNode *, SoX3DInstances>::const_iterator it = instances->find(node);
    for (size_t i = it == instances->end() ? 0 : it->second.interfaces.size(); i > 0; i--) {
      const std::shared_ptr<const SoX3DInterface> & interface = it->second.interfaces[i - 1];
      if (!viewer || !viewer->isInside(interface.get())) return interface;
    }
  }
  return std::shared_ptr<const SoX3DInterface>();
}

const SoX3DTypeInfo::FieldInfo *
SoX3DNodeRef::findField(const std::string & name) const
{
  const SoX3DTypeInfo::FieldInfo * field = this->info ? this->info->findField(name.c_str()) : NULL;
  if (!field && this->node && this->node->isOfType(SoX3DScript::getClassTypeId())) {
    field = static_cast<const SoX3DScript *>(this->node)->findUserField(name.c_str());
  }
  return field;
}

std::string
SoX3DNodeRef::findTargets(const std::string & name, const SbBool output,
                          std::vector<SoX3DInterface::Target> & targets, std::string & type) const
{
  typedef SoX3DTypeInfo Info;
  Info::AccessType access;
  if (this->links) {
    const SoX3DInterface & interface = *this->links;
    const SoX3DInterface::Field * field = so_x3d_find_event(name, output,
      [&](const std::string & other, const SbBool both) -> const SoX3DInterface::Field * {
        const std::map<std::string, SoX3DInterface::Field>::const_iterator it = interface.fields.find(other);
        if (it == interface.fields.end() || (both && it->second.access != Info::INPUT_OUTPUT)) return NULL;
        return &it->second;
      });
    if (!field) return "The prototype has no field \"" + name + "\".";
    access = field->access;
    type = field->type;
    targets = field->targets;
  }
  else {
    const Info::FieldInfo * field = so_x3d_find_event(name, output,
      [&](const std::string & other, const SbBool both) -> const Info::FieldInfo * {
        const Info::FieldInfo * found = this->findField(other);
        return found && both && found->access != Info::INPUT_OUTPUT ? NULL : found;
      });
    if (!field && !this->node) return ""; // it can be one which is declared in a shader
    if (!field) return std::string(this->info->name) + " has no field \"" + name + "\".";
    access = field->access;
    type = field->type;
    const SoX3DInterface::Target target = { this->node, field->name };
    if (this->node) targets.push_back(target);
  }
  if (access != Info::INPUT_OUTPUT && access != (output ? Info::OUTPUT_ONLY : Info::INPUT_ONLY)) {
    return "The field \"" + name + "\" can not " + (output ? "send" : "receive") + " events.";
  }
  return "";
}

std::string
SoX3DNodeRef::connect(const SoX3DNodeRef & from, const std::string & fromfield,
                      const SoX3DNodeRef & to, const std::string & tofield)
{
  // This has been reported already.
  if ((!from.info && !from.links) || (!to.info && !to.links)) return "";

  std::vector<SoX3DInterface::Target> sources, destinations;
  std::string sourcetype, destinationtype;
  std::string problem = from.findTargets(fromfield, TRUE, sources, sourcetype);
  if (problem.empty()) problem = to.findTargets(tofield, FALSE, destinations, destinationtype);
  if (!problem.empty()) return problem;
  if (sourcetype.empty() || destinationtype.empty()) return "";
  if (sourcetype != destinationtype) {
    return "The fields \"" + fromfield + "\" (" + sourcetype + ") and \"" + tofield + "\" (" +
      destinationtype + ") do not have the same type.";
  }
  for (size_t i = 0; i < sources.size(); i++) {
    SoField * source = sources[i].node->getField(sources[i].field.c_str());
    if (!source) continue;
    SoFieldList connections;
    source->getForwardConnections(connections);
    for (size_t j = 0; j < destinations.size(); j++) {
      SoField * destination = destinations[j].node->getField(destinations[j].field.c_str());
      // It is allowed to have the same route again, without any effect. Nothing is
      // sent before there is an event.
      if (destination && connections.find(destination) < 0) destination->connectFrom(source, TRUE, TRUE);
    }
  }
  return "";
}

void
SoX3DNodeRef::disconnect(const SoX3DNodeRef & from, const std::string & fromfield,
                         const SoX3DNodeRef & to, const std::string & tofield)
{
  if ((!from.info && !from.links) || (!to.info && !to.links)) return;
  std::vector<SoX3DInterface::Target> sources, destinations;
  std::string type;
  if (!from.findTargets(fromfield, TRUE, sources, type).empty() ||
      !to.findTargets(tofield, FALSE, destinations, type).empty()) return;
  for (size_t i = 0; i < sources.size(); i++) {
    SoField * source = sources[i].node->getField(sources[i].field.c_str());
    for (size_t j = 0; j < destinations.size() && source; j++) {
      SoField * destination = destinations[j].node->getField(destinations[j].field.c_str());
      SoFieldList connections;
      source->getForwardConnections(connections);
      if (destination && connections.find(destination) >= 0) destination->disconnect(source);
    }
  }
}

SoX3DNodeRef
SoX3DNodeRef::copy(SoX3DInterfaceCopies & copies) const
{
  SoX3DNodeRef result = *this;
  if (this->node) result.node = copies.find(this->node);
  if (this->links) result.links = copies.get(this->links, this->node);
  return result;
}

SoX3DInterface::List
SoX3DInterface::findAll(const SoX3DContext * top)
{
  List result;
  if (!instances) return result;
  std::map<const SoNode *, SoX3DInstances>::const_iterator it;
  for (it = instances->begin(); it != instances->end(); ++it) {
    for (size_t i = 0; i < it->second.interfaces.size(); i++) {
      if (it->second.interfaces[i]->top == top) result.push_back(std::make_pair(it->first, it->second.interfaces[i]));
    }
  }
  return result;
}

SoX3DInterfaceCopies::SoX3DInterfaceCopies(const SoX3DContext * from, const SoX3DContext * to, const Find & find)
  : top(to), findnode(find)
{
  const SoX3DInterface::List all = SoX3DInterface::findAll(from);
  for (size_t i = 0; i < all.size(); i++) {
    if (this->find(all[i].first)) (void) this->get(all[i].second, all[i].first);
  }
}

std::shared_ptr<const SoX3DInterface>
SoX3DInterfaceCopies::get(const std::shared_ptr<const SoX3DInterface> & interface, const SoNode * node)
{
  const std::map<const SoX3DInterface *, std::shared_ptr<const SoX3DInterface> >::const_iterator found =
    this->copies.find(interface.get());
  if (found != this->copies.end()) return found->second;
  const std::shared_ptr<SoX3DInterface> links(new SoX3DInterface);
  links->name = interface->name;
  links->prototype = interface->prototype;
  links->top = this->top;
  for (size_t i = 0; i < interface->order.size(); i++) {
    const std::string & name = interface->order[i];
    const SoX3DInterface::Field & field = interface->fields.find(name)->second;
    links->addField(name, field.type, field.access);
    if (field.value) links->setValue(name, *field.value);
    for (size_t j = 0; j < field.targets.size(); j++) {
      const SoX3DInterface::Target target = { this->find(field.targets[j].node), field.targets[j].field };
      if (target.node) links->addTarget(name, target);
    }
  }
  std::map<std::string, std::vector<std::shared_ptr<SoX3DWeakNode> > >::const_iterator it;
  for (it = interface->defaults.begin(); it != interface->defaults.end(); ++it) {
    std::vector<SoNode *> nodes;
    for (size_t i = 0; i < it->second.size(); i++) {
      SoNode * copy = it->second[i]->get() ? this->find(it->second[i]->get()) : NULL;
      if (copy) nodes.push_back(copy);
    }
    if (nodes.size() == it->second.size()) links->setDefaultNodes(it->first, nodes);
  }
  this->copies[interface.get()] = links;
  SoNode * copy = node ? this->find(node) : NULL;
  if (copy) SoX3DInterface::add(copy, links);
  return links;
}

const SoX3DInterface *
SoX3DInterfaceCopies::get(const SoX3DInterface * interface) const
{
  const std::map<const SoX3DInterface *, std::shared_ptr<const SoX3DInterface> >::const_iterator found =
    this->copies.find(interface);
  return found == this->copies.end() ? NULL : found->second.get();
}

#endif // HAVE_X3D
