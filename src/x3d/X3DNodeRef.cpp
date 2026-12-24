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

#include <Inventor/SbName.h>
#include <Inventor/fields/SoField.h>
#include <Inventor/lists/SoFieldList.h>
#include <Inventor/nodes/SoNode.h>

SoX3DInterface::~SoX3DInterface()
{
  std::map<std::string, Field>::iterator it;
  for (it = this->fields.begin(); it != this->fields.end(); ++it) {
    for (size_t i = 0; i < it->second.targets.size(); i++) it->second.targets[i].node->unref();
  }
}

void
SoX3DInterface::addTarget(const std::string & name, const Target & target)
{
  target.node->ref();
  this->fields[name].targets.push_back(target);
}

// Finds the fields for one end of a route.
static std::string
find_targets(const SoX3DNodeRef & ref, const std::string & name, const SbBool output,
             std::vector<SoX3DInterface::Target> & targets, std::string & type)
{
  typedef SoX3DTypeInfo Info;
  Info::AccessType access;
  if (ref.links) {
    const SoX3DInterface & links = *ref.links;
    const SoX3DInterface::Field * field = so_x3d_find_event(name, output,
      [&](const std::string & other, const SbBool both) -> const SoX3DInterface::Field * {
        const std::map<std::string, SoX3DInterface::Field>::const_iterator it = links.fields.find(other);
        if (it == links.fields.end() || (both && it->second.access != Info::INPUT_OUTPUT)) return NULL;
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
        const Info::FieldInfo * found = ref.info->findField(other.c_str());
        return found && both && found->access != Info::INPUT_OUTPUT ? NULL : found;
      });
    if (!field && !ref.node) return ""; // it can be one which is declared in a script
    if (!field) return std::string(ref.info->name) + " has no field \"" + name + "\".";
    access = field->access;
    type = field->type;
    const SoX3DInterface::Target target = { ref.node, field->name };
    if (ref.node) targets.push_back(target);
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
  std::string problem = find_targets(from, fromfield, TRUE, sources, sourcetype);
  if (problem.empty()) problem = find_targets(to, tofield, FALSE, destinations, destinationtype);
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
  if (!find_targets(from, fromfield, TRUE, sources, type).empty() ||
      !find_targets(to, tofield, FALSE, destinations, type).empty()) return;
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
SoX3DNodeRef::copy(const std::function<SoNode * (const SoNode *)> & find) const
{
  SoX3DNodeRef result = *this;
  if (this->node) result.node = find(this->node);
  if (!this->links) return result;
  const std::shared_ptr<SoX3DInterface> links(new SoX3DInterface);
  std::map<std::string, SoX3DInterface::Field>::const_iterator it;
  for (it = this->links->fields.begin(); it != this->links->fields.end(); ++it) {
    SoX3DInterface::Field & field = links->fields[it->first];
    field.type = it->second.type;
    field.access = it->second.access;
    for (size_t i = 0; i < it->second.targets.size(); i++) {
      const SoX3DInterface::Target target = { find(it->second.targets[i].node), it->second.targets[i].field };
      if (target.node) links->addTarget(it->first, target);
    }
  }
  result.links = links;
  return result;
}

#endif // HAVE_X3D
