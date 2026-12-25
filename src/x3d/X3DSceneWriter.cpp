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

#include "x3d/SoX3DSceneWriterP.h"

#include <algorithm>
#include <cstring>

#include <Inventor/SbName.h>
#include <Inventor/SbString.h>
#include <Inventor/X3Dnodes/SoX3DInline.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/X3Dnodes/SoX3DScript.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/fields/SoMFNode.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/lists/SoFieldList.h>
#include <Inventor/misc/SoChildList.h>

#include "x3d/SoX3DFieldValueP.h"
#include "x3d/SoX3DSceneBuilderP.h"

SoX3DSceneWriter::SoX3DSceneWriter(SoX3DEncoder & destination)
  : encoder(destination), anglescale(1.0)
{
}

SoX3DSceneWriter::~SoX3DSceneWriter()
{
  std::map<int, SoNode *>::iterator it;
  for (it = this->defaults.begin(); it != this->defaults.end(); ++it) it->second->unref();
}

void
SoX3DSceneWriter::warn(const std::string & message)
{
  if (!this->messages.insert(message).second) return;
  SoDebugError::postWarning("SoX3DWriteAction", "%s", message.c_str());
}

std::string
SoX3DSceneWriter::Names::add(const std::string & wanted)
{
  const std::string valid = SoX3DEncoder::getValidName(wanted);
  std::string result = valid;
  for (int i = 1; !this->used.insert(result).second; i++) result = valid + "_" + std::to_string(i);
  return result;
}

SbBool
SoX3DSceneWriter::isNodeField(const FieldInfo * info)
{
  return strcmp(info->type + 2, "Node") == 0;
}

static SbBool
can_be_set(const SoX3DTypeInfo::AccessType access)
{
  return access == SoX3DTypeInfo::INITIALIZE_ONLY || access == SoX3DTypeInfo::INPUT_OUTPUT;
}

SbBool
SoX3DSceneWriter::isValueField(const FieldInfo * info)
{
  return can_be_set(info->access) && !isNodeField(info);
}

static std::vector<SoNode *>
get_nodes(const SoField * field)
{
  std::vector<SoNode *> result;
  if (!field) return result;
  if (field->isOfType(SoSFNode::getClassTypeId())) result.push_back(static_cast<const SoSFNode *>(field)->getValue());
  else if (field->isOfType(SoMFNode::getClassTypeId())) {
    const SoMFNode * nodes = static_cast<const SoMFNode *>(field);
    for (int i = 0; i < nodes->getNum(); i++) result.push_back((*nodes)[i]);
  }
  result.erase(std::remove(result.begin(), result.end(), static_cast<SoNode *>(NULL)), result.end());
  return result;
}

// Returns the current value of a field of an instance, or NULL.
static const SoField *
get_value(const SoX3DInterface & links, const std::string & name)
{
  const std::map<std::string, SoX3DInterface::Field>::const_iterator it = links.fields.find(name);
  if (it == links.fields.end()) return NULL;
  if (it->second.targets.empty()) return it->second.value.get();
  return it->second.targets[0].node->getField(it->second.targets[0].field.c_str());
}

// Returns the field with its default value, or NULL if the file of the prototype has
// not been found.
static const SoX3DPrototype::Field *
get_default(const SoX3DPrototype & prototype, const std::string & name)
{
  if (!prototype.external) return prototype.findField(name);
  return prototype.actual ? prototype.actual->findField(name) : NULL;
}

static const SoX3DTypeInfo::FieldInfo *
get_children_field(void)
{
  return SoX3DTypeInfo::find("Group")->findField("children");
}

// Returns the fields with nodes which have to be written.
std::vector<SoX3DSceneWriter::NodeField>
SoX3DSceneWriter::getNodeFields(SoNode * node, const Entry & entry) const
{
  std::vector<NodeField> result;
  if (entry.scene) {
    NodeField field = { get_children_field(), FALSE, std::vector<SoNode *>() };
    const SoChildList * children = node->getChildren();
    for (int i = 0; i < children->getLength(); i++) field.nodes.push_back((*children)[i]);
    if (!field.nodes.empty()) result.push_back(field);
    return result;
  }
  if (entry.links) {
    const SoX3DPrototype & prototype = *entry.links->prototype;
    for (size_t i = 0; i < prototype.fields.size(); i++) {
      const FieldInfo & info = prototype.fields[i]->info;
      if (!isNodeField(&info) || !can_be_set(info.access) || prototype.findField(info.name) != prototype.fields[i].get()) continue;
      const SoField * value = get_value(*entry.links, info.name);
      if (!value) continue;
      const NodeField field = { &info, FALSE, get_nodes(value) };
      if (entry.links->isDefault(info.name, field.nodes)) continue;
      const SoX3DPrototype::Field * standard = get_default(prototype, info.name);
      if (field.nodes.empty() && standard && standard->nodes.empty()) continue;
      result.push_back(field);
    }
    return result;
  }
  for (int i = 0; i < entry.info->numfields; i++) {
    const FieldInfo * info = &entry.info->fields[i];
    if (!isNodeField(info) || !can_be_set(info->access)) continue;
    const NodeField field = { info, FALSE, get_nodes(node->getField(info->name)) };
    if (!field.nodes.empty()) result.push_back(field);
  }
  if (node->isOfType(SoX3DScript::getClassTypeId())) {
    const SoX3DScript * script = static_cast<const SoX3DScript *>(node);
    for (int i = 0; i < script->getNumUserFields(); i++) {
      const FieldInfo * info = script->getUserField(i);
      if (!isNodeField(info) || !can_be_set(info->access)) continue;
      const NodeField field = { info, TRUE, get_nodes(node->getField(info->name)) };
      result.push_back(field);
    }
  }
  return result;
}

// Finds a node and all nodes in it which are written.
void
SoX3DSceneWriter::find(SoNode * node)
{
  const std::map<SoNode *, Entry>::iterator it = this->entries.find(node);
  if (it != this->entries.end()) {
    it->second.count++;
    return;
  }
  Entry entry;
  entry.count = 1;
  if (node->isOfType(SoX3DScene::getClassTypeId())) {
    entry.scene = TRUE;
    entry.info = SoX3DTypeInfo::find("Group");
    this->contexts.push_back(static_cast<SoX3DScene *>(node)->getContext().get());
  }
  else {
    entry.info = SoX3DTypeInfo::find(node->getTypeId());
    entry.links = SoX3DInterface::find(node, NULL);
    if (entry.links && !entry.links->prototype) entry.links.reset();
  }
  if (!entry.info) {
    this->warn(std::string("The node type ") + node->getTypeId().getName().getString() +
               " is not one of X3D, and is not written. SoToX3DAction can convert such nodes.");
    return;
  }
  this->entries[node] = entry;
  this->order.push_back(node);
  const std::vector<NodeField> fields = this->getNodeFields(node, entry);
  for (size_t i = 0; i < fields.size(); i++) {
    for (size_t j = 0; j < fields[i].nodes.size(); j++) this->find(fields[i].nodes[j]);
  }
}

// *************************************************************************
// Routes

// Adds the routes of a scene.
void
SoX3DSceneWriter::findRoutes(const SoX3DContext & context)
{
  for (size_t i = 0; i < context.routes.size(); i++) {
    const SoX3DContext::Route & route = *context.routes[i];
    if (!route.isValid()) continue;
    const Route found = { route.source.get(), route.fields[0], route.destination.get(), route.fields[1] };
    if (!this->entries.count(found.from) || !this->entries.count(found.to)) {
      this->warn("The route from \"" + found.fromfield + "\" to \"" + found.tofield +
                 "\" is not written, as one of its nodes is not.");
      continue;
    }
    this->routes.push_back(found);
    std::vector<SoX3DInterface::Target> sources, destinations;
    std::string type;
    if (!route.nodes[0].findTargets(found.fromfield, TRUE, sources, type).empty() ||
        !route.nodes[1].findTargets(found.tofield, FALSE, destinations, type).empty()) continue;
    for (size_t j = 0; j < sources.size(); j++) {
      const SoField * source = sources[j].node->getField(sources[j].field.c_str());
      for (size_t k = 0; k < destinations.size(); k++) {
        this->connections.insert(std::make_pair(source, destinations[k].node->getField(destinations[k].field.c_str())));
      }
    }
  }
}

// Calls the function for each field which can send or receive events, with the name it
// has for a route.
template <class Function> static void
for_each_event(SoNode * node, const SoX3DTypeInfo::NodeInfo * info, const SoX3DInterface * links, const SbBool output,
               const Function & function)
{
  const auto usable = [&](const SoX3DTypeInfo::AccessType access) -> SbBool {
    return access == SoX3DTypeInfo::INPUT_OUTPUT || access == (output ? SoX3DTypeInfo::OUTPUT_ONLY : SoX3DTypeInfo::INPUT_ONLY);
  };
  if (links) {
    std::map<std::string, SoX3DInterface::Field>::const_iterator it;
    for (it = links->fields.begin(); it != links->fields.end(); ++it) {
      if (!usable(it->second.access) || !links->prototype->findField(it->first)) continue;
      for (size_t i = 0; i < it->second.targets.size(); i++) {
        SoField * field = it->second.targets[i].node->getField(it->second.targets[i].field.c_str());
        if (field) function(field, it->first);
      }
    }
    return;
  }
  for (int i = 0; i < info->numfields; i++) {
    SoField * field = usable(info->fields[i].access) ? node->getField(info->fields[i].name) : NULL;
    if (field) function(field, info->fields[i].name);
  }
  if (!node->isOfType(SoX3DScript::getClassTypeId())) return;
  const SoX3DScript * script = static_cast<const SoX3DScript *>(node);
  for (int i = 0; i < script->getNumUserFields(); i++) {
    const SoX3DTypeInfo::FieldInfo * user = script->getUserField(i);
    SoField * field = usable(user->access) ? node->getField(user->name) : NULL;
    if (field) function(field, user->name);
  }
}

// Adds routes for fields which are connected without one, as applications can do.
void
SoX3DSceneWriter::findConnections(void)
{
  std::map<const SoField *, Event> outputs;
  for (size_t i = 0; i < this->order.size(); i++) {
    const Entry & entry = this->entries[this->order[i]];
    if (entry.scene) continue;
    for_each_event(this->order[i], entry.info, entry.links.get(), TRUE, [&](SoField * field, const std::string & name) {
        outputs[field] = Event(this->order[i], name);
      });
  }
  for (size_t i = 0; i < this->order.size(); i++) {
    SoNode * node = this->order[i];
    const Entry & entry = this->entries[node];
    if (entry.scene) continue;
    for_each_event(node, entry.info, entry.links.get(), FALSE, [&](SoField * field, const std::string & name) {
        if (!field->isConnected()) return;
        SoFieldList masters;
        (void) field->getConnections(masters);
        for (int j = 0; j < masters.getLength(); j++) {
          const std::map<const SoField *, Event>::const_iterator source = outputs.find(masters[j]);
          // An instance can have connections inside it.
          if (source != outputs.end() && source->second.first == node && entry.links) continue;
          if (source == outputs.end() || masters[j]->getTypeId() != field->getTypeId()) {
            if (this->connections.count(std::make_pair(static_cast<const SoField *>(NULL), field)) == 0 && !entry.links) {
              this->warn("The field \"" + name + "\" of " + entry.info->name +
                         " is connected to something which can not have a route. The connection is not written.");
            }
          }
          else if (this->connections.insert(std::make_pair(masters[j], field)).second) {
            const Route route = { source->second.first, source->second.second, node, name };
            this->routes.push_back(route);
          }
        }
        if (field->isConnectedFromEngine()) {
          this->warn("The field \"" + name + "\" of " + entry.info->name +
                     " is connected to an engine, which X3D does not have. The connection is not written.");
        }
      });
  }
}

// *************************************************************************
// Names

void
SoX3DSceneWriter::addNames(const SoX3DContext * context)
{
  std::vector<const SoX3DContext *> all = this->contexts;
  if (context && std::find(all.begin(), all.end(), context) == all.end()) all.insert(all.begin(), context);
  for (size_t i = 0; i < all.size(); i++) {
    std::map<std::string, SoX3DContext::Name>::const_iterator it;
    for (it = all[i]->names.begin(); it != all[i]->names.end(); ++it) {
      SoNode * node = it->second.node->get();
      const std::map<SoNode *, Entry>::iterator entry = this->entries.find(node);
      if (entry != this->entries.end() && entry->second.name.empty()) entry->second.name = this->names.add(it->first);
    }
  }
  if (context) {
    std::map<std::string, SoX3DContext::Import>::const_iterator it;
    for (it = context->imports.begin(); it != context->imports.end(); ++it) {
      if (this->entries.count(it->second.inlinenode->get())) this->entries[it->second.inlinenode->get()].needsname = TRUE;
    }
  }
  for (size_t i = 0; i < this->order.size(); i++) {
    Entry & entry = this->entries[this->order[i]];
    if (!entry.name.empty()) continue;
    // The first node of an instance has its name in the prototype.
    std::string name;
    if (!entry.links && !entry.scene) name = this->order[i]->getName().getString();
    const SbBool usable = !name.empty() && !this->names.has(name) && SoX3DEncoder::getValidName(name) == name &&
      !(context && context->imports.count(name));
    if (!usable && entry.count < 2 && !entry.needsname) continue;
    if (name.empty()) name = entry.links ? this->prototypenames[entry.links->prototype.get()] : std::string(entry.info->name);
    entry.name = this->names.add(name);
  }
}

// *************************************************************************
// The scene

void
SoX3DSceneWriter::write(const std::vector<SoNode *> & roots, SoX3DScene * scene)
{
  const SbBool complete = scene && roots.size() == 1 && roots[0] == scene;
  std::vector<SoNode *> children = roots;
  if (complete) {
    children.clear();
    const SoChildList * list = scene->getChildren();
    for (int i = 0; i < list->getLength(); i++) children.push_back((*list)[i]);
  }
  for (size_t i = 0; i < children.size(); i++) this->find(children[i]);
  const SoX3DContext * context = scene ? scene->getContext().get() : NULL;

  // Those which are not used are also a part of the file.
  const std::set<const SoX3DPrototype *> none;
  for (size_t i = 0; complete && i < context->prototypes.size(); i++) this->addPrototype(context->prototypes[i], none);
  for (size_t i = 0; i < this->order.size(); i++) {
    const Entry & entry = this->entries[this->order[i]];
    if (entry.links) this->addPrototype(entry.links->prototype, none);
  }

  if (complete) {
    const std::vector<SoX3DImportRoute> & imports = scene->getImportRoutes();
    for (size_t i = 0; i < imports.size(); i++) {
      for (int j = 0; j < 2; j++) {
        const SoX3DImportRoute::End & end = imports[i].ends[j];
        SoNode * node = end.inlinenode ? static_cast<SoNode *>(end.inlinenode) : end.node.node;
        if (this->entries.count(node)) this->entries[node].needsname = TRUE;
      }
      // Its connections have a route, although not one to a node in this file.
      std::vector<SoX3DInterface::Target> targets;
      std::string type;
      if (imports[i].ends[1].inlinenode) continue;
      (void) imports[i].ends[1].node.findTargets(imports[i].ends[1].field, FALSE, targets, type);
      for (size_t j = 0; j < targets.size(); j++) {
        this->connections.insert(std::make_pair(static_cast<const SoField *>(NULL),
                                                targets[j].node->getField(targets[j].field.c_str())));
      }
    }
    std::map<std::string, SoX3DNodeRef>::const_iterator it;
    for (it = scene->getExports().begin(); it != scene->getExports().end(); ++it) {
      if (this->entries.count(it->second.node)) this->entries[it->second.node].needsname = TRUE;
    }
    this->findRoutes(*context);
  }
  for (size_t i = 0; i < this->contexts.size(); i++) this->findRoutes(*this->contexts[i]);
  this->findConnections();
  for (size_t i = 0; i < this->routes.size(); i++) {
    this->entries[this->routes[i].from].needsname = TRUE;
    this->entries[this->routes[i].to].needsname = TRUE;
  }
  this->addNames(context);

  this->writeHeader(scene, complete);
  for (size_t i = 0; i < this->prototypes.size(); i++) this->writePrototype(*this->prototypes[i]);
  for (size_t i = 0; i < children.size(); i++) this->writeNode(children[i], NULL, "");
  this->writeRoutes(scene, complete);
  this->encoder.end();
}

void
SoX3DSceneWriter::writeHeader(const SoX3DScene * scene, const SbBool complete)
{
  const auto clean = [&](const SbString & text) -> std::string {
    return SoX3DFieldValue::clean(text.getString(), [&](const std::string & message) { this->warn(message); });
  };
  SoX3DEncoder::Header header;
  if (scene) {
    header.version = scene->getVersion().getString();
    header.profile = scene->getProfile().getString();
    if (!header.profile.empty()) header.profile = SoX3DEncoder::getValidName(clean(scene->getProfile()));
    for (int i = 0; i < scene->getNumComponents(); i++) {
      header.components.push_back(std::make_pair(SoX3DEncoder::getValidName(clean(scene->getComponentName(i))),
                                                 scene->getComponentLevel(i)));
    }
    for (int i = 0; i < scene->getNumUnits(); i++) {
      const SoX3DEncoder::Unit unit = {
        SoX3DEncoder::getValidName(clean(scene->getUnitCategory(i))), SoX3DEncoder::getValidName(clean(scene->getUnitName(i))),
        scene->getUnitFactor(i)
      };
      header.units.push_back(unit);
      if (unit.category == "angle" && unit.factor > 0.0) this->anglescale = unit.factor;
    }
    for (int i = 0; complete && i < scene->getNumMeta(); i++) {
      header.meta.push_back(std::make_pair(clean(scene->getMetaName(i)), clean(scene->getMetaContent(i))));
    }
  }
  const SbBool known = header.version == "3.0" || header.version == "3.1" || header.version == "3.2";
  if (!known || !header.units.empty()) header.version = "3.3";

  if (header.profile.empty()) {
    // The components which are in the profile, and what is needed in addition.
    static const struct { const char * name; int level; } immersive[] = {
      { "Core", 2 }, { "EnvironmentalEffects", 2 }, { "EnvironmentalSensor", 2 }, { "EventUtilities", 1 },
      { "Geometry2D", 1 }, { "Geometry3D", 4 }, { "Grouping", 2 }, { "Interpolation", 2 }, { "KeyDeviceSensor", 2 },
      { "Lighting", 2 }, { "Navigation", 2 }, { "Networking", 3 }, { "PointingDeviceSensor", 1 }, { "Rendering", 3 },
      { "Scripting", 1 }, { "Shape", 2 }, { "Sound", 1 }, { "Text", 1 }, { "Texturing", 3 }, { "Time", 1 }
    };
    header.profile = "Immersive";
    std::map<std::string, int> levels;
    for (size_t i = 0; i < sizeof(immersive) / sizeof(immersive[0]); i++) levels[immersive[i].name] = immersive[i].level;
    for (size_t i = 0; i < header.components.size(); i++) {
      int & level = levels[header.components[i].first];
      level = SbMax(level, header.components[i].second);
    }
    std::map<std::string, int> needed;
    for (size_t i = 0; i < this->order.size(); i++) {
      const NodeInfo * info = this->entries[this->order[i]].info;
      if (info->level > levels[info->component]) {
        int & level = needed[info->component];
        level = SbMax(level, info->level);
      }
    }
    std::map<std::string, int>::const_iterator it;
    for (it = needed.begin(); it != needed.end(); ++it) header.components.push_back(*it);
  }
  this->encoder.begin(header);
}

// Returns a node of the same type which has the default values.
const SoNode *
SoX3DSceneWriter::getDefault(const SoNode * node)
{
  const SoType type = node->getTypeId();
  SoNode *& result = this->defaults[type.getKey()];
  if (!result) {
    result = static_cast<SoNode *>(type.createInstance());
    result->ref();
  }
  return result;
}

SoX3DFieldValue
SoX3DSceneWriter::getValue(const FieldInfo * info, const SoField & value)
{
  return SoX3DFieldValue(value, so_x3d_is_angle(info), this->anglescale,
                         [&](const std::string & message) { this->warn(message); });
}

// Returns the name of the field a node is in, or an empty string if a reader finds it
// without that. The standard only has a default for each type of node.
std::string
SoX3DSceneWriter::getContainer(const NodeInfo * parent, const std::string & field, const NodeInfo * info,
                               const SbBool instance)
{
  if (!parent) return "";
  const FieldInfo * found = info ? so_x3d_find_container(parent, info) : NULL;
  const char * standard = instance || !info ? "children" : info->containerfield;
  return found && field == standard && field == found->name ? "" : field;
}

// There is no parent if the node is in an element for the field, or in the scene.
void
SoX3DSceneWriter::writeNode(SoNode * node, const NodeInfo * parent, const std::string & field)
{
  const std::map<SoNode *, Entry>::iterator it = this->entries.find(node);
  if (it == this->entries.end()) return;
  Entry & entry = it->second;
  SoX3DEncoder::Node result;
  result.instance = entry.links != nullptr;
  result.type = result.instance ? this->prototypenames[entry.links->prototype.get()] : std::string(entry.info->name);
  result.name = entry.name;
  result.container = getContainer(parent, field, entry.info, result.instance);
  if (entry.written) {
    this->encoder.useNode(result);
    return;
  }
  entry.written = TRUE;
  this->encoder.beginNode(result);
  this->writeFields(node, entry);
  this->encoder.endNode();
}

void
SoX3DSceneWriter::writeFields(SoNode * node, const Entry & entry)
{
  if (entry.links) {
    const SoX3DPrototype & prototype = *entry.links->prototype;
    for (size_t i = 0; i < prototype.fields.size(); i++) {
      const FieldInfo * info = &prototype.fields[i]->info;
      if (!isValueField(info) || prototype.findField(info->name) != prototype.fields[i].get()) continue;
      const SoField * value = get_value(*entry.links, info->name);
      const SoX3DPrototype::Field * standard = get_default(prototype, info->name);
      if (!value || (standard && standard->value && standard->value->isSame(*value))) continue;
      this->encoder.value(info->name, this->getValue(info, *value));
    }
  }
  else if (!entry.scene) {
    const SoNode * standard = this->getDefault(node);
    for (int i = 0; i < entry.info->numfields; i++) {
      const FieldInfo * info = &entry.info->fields[i];
      const SoField * value = isValueField(info) ? node->getField(info->name) : NULL;
      if (value && !value->isSame(*standard->getField(info->name))) this->encoder.value(info->name, this->getValue(info, *value));
    }
  }

  const std::vector<NodeField> fields = this->getNodeFields(node, entry);
  if (node->isOfType(SoX3DScript::getClassTypeId()) && !entry.links) {
    const SoX3DScript * script = static_cast<const SoX3DScript *>(node);
    for (int i = 0; i < script->getNumUserFields(); i++) {
      const FieldInfo * info = script->getUserField(i);
      const SoX3DEncoder::Declaration declaration = { info->access, info->type, info->name };
      const SoField * value = isValueField(info) ? node->getField(info->name) : NULL;
      if (value) {
        const SoX3DFieldValue text = this->getValue(info, *value);
        this->encoder.declare(declaration, &text, "");
        continue;
      }
      size_t j = 0;
      while (j < fields.size() && fields[j].info != info) j++;
      if (j == fields.size()) {
        this->encoder.declare(declaration, NULL, "");
        continue;
      }
      this->encoder.beginDeclaredNodes(declaration);
      for (size_t k = 0; k < fields[j].nodes.size(); k++) this->writeNode(fields[j].nodes[k], NULL, "");
      this->encoder.endNodes();
    }
  }
  for (size_t i = 0; i < fields.size(); i++) {
    if (fields[i].declared) continue;
    const std::string name = fields[i].info->name;
    this->encoder.beginNodes(name, fields[i].info->type[0] == 'M');
    for (size_t j = 0; j < fields[i].nodes.size(); j++) {
      this->writeNode(fields[i].nodes[j], entry.links ? NULL : entry.info, name);
    }
    this->encoder.endNodes();
  }
}

// Writes what comes after the nodes.
void
SoX3DSceneWriter::writeRoutes(const SoX3DScene * scene, const SbBool complete)
{
  const auto getname = [&](SoNode * node) -> std::string {
    const std::map<SoNode *, Entry>::const_iterator it = this->entries.find(node);
    return it == this->entries.end() ? std::string() : it->second.name;
  };
  typedef std::pair<SoNode *, std::string> Imported; // the name in the other file
  std::map<Imported, std::string> imported;
  std::vector<Imported> list;
  const auto import = [&](SoNode * inlinenode, const std::string & exported, const std::string & name) -> std::string {
    std::string & result = imported[Imported(inlinenode, exported)];
    if (result.empty() || !name.empty()) {
      result = this->names.add(name.empty() ? exported : name);
      this->encoder.import(getname(inlinenode), SoX3DEncoder::getValidName(exported), result);
    }
    return result;
  };
  if (complete) {
    const SoX3DContext & context = *scene->getContext();
    std::map<std::string, SoX3DContext::Import>::const_iterator it;
    for (it = context.imports.begin(); it != context.imports.end(); ++it) {
      SoNode * node = it->second.inlinenode->get();
      if (!getname(node).empty()) (void) import(node, it->second.exported, it->first);
    }
  }
  for (size_t i = 0; i < this->routes.size(); i++) {
    const Route & route = this->routes[i];
    this->encoder.route(getname(route.from), route.fromfield, getname(route.to), route.tofield);
  }
  if (!complete) return;
  const std::vector<SoX3DImportRoute> & importroutes = scene->getImportRoutes();
  for (size_t i = 0; i < importroutes.size(); i++) {
    std::string ends[2];
    for (int j = 0; j < 2; j++) {
      const SoX3DImportRoute::End & end = importroutes[i].ends[j];
      if (!end.inlinenode) ends[j] = getname(end.node.node);
      else if (!getname(end.inlinenode).empty()) ends[j] = import(end.inlinenode, end.exported, "");
    }
    if (ends[0].empty() || ends[1].empty()) continue;
    this->encoder.route(ends[0], importroutes[i].ends[0].field, ends[1], importroutes[i].ends[1].field);
  }
  std::map<std::string, SoX3DNodeRef>::const_iterator it;
  for (it = scene->getExports().begin(); it != scene->getExports().end(); ++it) {
    const std::string name = getname(it->second.node);
    if (name.empty()) this->warn("The exported node \"" + it->first + "\" is not in the scene, and is not written.");
    else this->encoder.exportNode(name, SoX3DEncoder::getValidName(it->first));
  }
}

// *************************************************************************
// Prototypes

// Those which are used in a prototype have to be before it, unless they are in it.
void
SoX3DSceneWriter::addPrototype(const PrototypePtr & prototype, const std::set<const SoX3DPrototype *> & visible)
{
  if (visible.count(prototype.get()) || !this->added.insert(prototype.get()).second) return;
  this->addPrototypesOf(*prototype, visible);
  this->setName(prototype.get());
  this->prototypes.push_back(prototype);
}

void
SoX3DSceneWriter::addPrototypes(const Commands & commands, const std::set<const SoX3DPrototype *> & visible)
{
  for (size_t i = 0; i < commands.size(); i++) {
    if (commands[i].prototype) this->addPrototype(commands[i].prototype, visible);
  }
}

void
SoX3DSceneWriter::addPrototypesOf(const SoX3DPrototype & prototype, std::set<const SoX3DPrototype *> visible)
{
  for (size_t i = 0; i < prototype.prototypes.size(); i++) visible.insert(prototype.prototypes[i].get());
  for (size_t i = 0; i < prototype.prototypes.size(); i++) {
    this->addPrototypesOf(*prototype.prototypes[i], visible);
    this->setName(prototype.prototypes[i].get());
  }
  for (size_t i = 0; i < prototype.fields.size(); i++) this->addPrototypes(prototype.fields[i]->nodes, visible);
  this->addPrototypes(prototype.body, visible);
}

// It can not have the name of a type of node, as that would be another node then.
void
SoX3DSceneWriter::setName(const SoX3DPrototype * prototype)
{
  std::string & name = this->prototypenames[prototype];
  if (!name.empty()) return;
  if (SoX3DTypeInfo::find(prototype->name.c_str())) (void) this->usedprototypes.add(prototype->name);
  name = this->usedprototypes.add(prototype->name);
}

const SoX3DTypeInfo::NodeInfo *
SoX3DSceneWriter::getType(const SoX3DPrototype & prototype)
{
  const SoX3DPrototype * current = &prototype;
  for (int i = 0; current && i < 1000; i++) {
    if (current->external) current = current->actual.get();
    const SoX3DPrototype * next = NULL;
    for (size_t j = 0; current && j < current->body.size(); j++) {
      if (current->body[j].type != SoX3DCommand::BEGIN) continue;
      if (current->body[j].info) return current->body[j].info;
      next = current->body[j].prototype.get();
      break;
    }
    current = next;
  }
  return NULL;
}

const SoX3DTypeInfo::FieldInfo *
SoX3DSceneWriter::TreeNode::findField(const std::string & fieldname) const
{
  if (this->prototype) {
    const SoX3DPrototype::Field * field = this->prototype->findField(fieldname);
    return field ? &field->info : NULL;
  }
  for (size_t i = 0; i < this->fields.size(); i++) {
    if (this->fields[i]->name == fieldname) return &this->fields[i]->info;
  }
  return this->info->findField(fieldname.c_str());
}

// Adds a node to another one, or to the roots, in the same way as SoX3DSceneBuilder.
void
SoX3DSceneWriter::addToTree(Tree & tree, TreeNode * parent, const std::string & name, TreeNode * node) const
{
  if (!parent) {
    tree.roots.push_back(node);
    return;
  }
  const FieldInfo * field = NULL;
  if (!name.empty() || parent->prototype) field = parent->findField(name);
  else {
    const NodeInfo * type = node->prototype ? getType(*node->prototype) : node->info;
    // The file of the prototype may not have been found.
    field = type ? so_x3d_find_container(parent->info, type) : parent->info->findField("children");
  }
  if (!field || !isNodeField(field) || !can_be_set(field->access)) return;
  size_t i = 0;
  while (i < parent->children.size() && parent->children[i].first != field->name) i++;
  if (i == parent->children.size()) parent->children.push_back(std::make_pair(field->name, std::vector<TreeNode *>()));
  // Only the first one is used if there can not be more.
  if (node && (field->type[0] == 'M' || parent->children[i].second.empty())) parent->children[i].second.push_back(node);
}

// Finds the nodes the commands of a prototype make. The names are the same, unless one
// is used for several nodes, as those with a name can be in another order later.
void
SoX3DSceneWriter::makeTree(const Commands & commands, const SoX3DPrototype & prototype, Tree & tree) const
{
  std::vector<TreeNode *> open;
  std::vector<std::vector<std::string> > later;
  const auto resolve = [&](const std::vector<std::string> & route) -> std::vector<std::string> {
    std::vector<std::string> result = route;
    for (int i = 0; i < 4; i += 2) {
      if (tree.last.count(route[i])) result[i] = tree.last[route[i]]->name;
    }
    return result;
  };
  for (size_t i = 0; i < commands.size(); i++) {
    const SoX3DCommand & command = commands[i];
    TreeNode * current = open.empty() ? NULL : open.back();
    switch (command.type) {
    case SoX3DCommand::BEGIN:
      tree.nodes.push_back(TreeNode());
      open.push_back(&tree.nodes.back());
      open.back()->info = command.info;
      open.back()->prototype = command.prototype;
      break;
    case SoX3DCommand::FIELD:
      if (!command.field->name.empty()) current->fields.push_back(command.field);
      break;
    case SoX3DCommand::DEFINE:
      current->name = tree.names.add(command.names[0]);
      tree.last[command.names[0]] = current;
      break;
    case SoX3DCommand::VALUE:
      if (!command.value || !current->findField(command.names[0])) break;
      current->values.push_back(std::make_pair(command.names[0], command.value));
      break;
    case SoX3DCommand::NODES:
      this->addToTree(tree, current, command.names[0], NULL);
      break;
    case SoX3DCommand::IS:
      current->is.push_back(std::make_pair(command.names[0], command.names[1]));
      break;
    case SoX3DCommand::END:
      open.pop_back();
      this->addToTree(tree, open.empty() ? NULL : open.back(), command.names[0], current);
      break;
    case SoX3DCommand::USE:
      if (tree.last.count(command.names[0])) this->addToTree(tree, current, command.names[1], tree.last[command.names[0]]);
      break;
    case SoX3DCommand::ROUTE: {
      const std::vector<std::string> route(command.names, command.names + 4);
      // A name can be used again later for another node.
      if (tree.last.count(route[0]) && tree.last.count(route[2])) tree.routes.push_back(resolve(route));
      else later.push_back(route);
      break;
    }
    }
  }
  for (size_t i = 0; i < later.size(); i++) tree.routes.push_back(resolve(later[i]));

  // The values of fields which get them from the prototype are not used.
  for (size_t i = 0; i < tree.nodes.size(); i++) {
    TreeNode & node = tree.nodes[i];
    for (size_t j = 0; j < node.is.size(); j++) {
      const SoX3DPrototype::Field * field = prototype.findField(node.is[j].second);
      if (!field || !can_be_set(field->info.access)) continue;
      const std::string & name = node.is[j].first;
      for (size_t k = node.values.size(); k > 0; k--) {
        if (node.values[k - 1].first == name) node.values.erase(node.values.begin() + (k - 1));
      }
      for (size_t k = node.children.size(); k > 0; k--) {
        if (node.children[k - 1].first == name) node.children.erase(node.children.begin() + (k - 1));
      }
    }
  }
}

void
SoX3DSceneWriter::writePrototype(const SoX3DPrototype & prototype)
{
  const std::string name = this->prototypenames[&prototype];
  if (prototype.external) {
    std::vector<std::string> urls;
    for (size_t i = 0; i < prototype.urls.size(); i++) {
      urls.push_back(SoX3DFieldValue::clean(prototype.urls[i], [&](const std::string & message) { this->warn(message); }));
    }
    this->encoder.beginExternalPrototype(name, urls);
  }
  else this->encoder.beginPrototype(name);
  for (size_t i = 0; i < prototype.fields.size(); i++) {
    const SoX3DPrototype::Field & field = *prototype.fields[i];
    const SoX3DEncoder::Declaration declaration = { field.info.access, field.type, field.name };
    if (prototype.external || !can_be_set(field.info.access) || (!isNodeField(&field.info) && !field.value)) {
      this->encoder.declare(declaration, NULL, "");
    }
    else if (!isNodeField(&field.info)) {
      const SoX3DFieldValue value = this->getValue(&field.info, *field.value);
      this->encoder.declare(declaration, &value, "");
    }
    else {
      Tree tree;
      this->makeTree(field.nodes, prototype, tree);
      this->encoder.beginDeclaredNodes(declaration);
      for (size_t j = 0; j < tree.roots.size(); j++) this->writeTree(*tree.roots[j], NULL, "");
      this->encoder.endNodes();
    }
  }
  if (prototype.external) {
    this->encoder.endExternalPrototype();
    return;
  }
  this->encoder.beginBody();
  for (size_t i = 0; i < prototype.prototypes.size(); i++) this->writePrototype(*prototype.prototypes[i]);
  Tree tree;
  this->makeTree(prototype.body, prototype, tree);
  for (size_t i = 0; i < tree.roots.size(); i++) this->writeTree(*tree.roots[i], NULL, "");
  for (size_t i = 0; i < tree.routes.size(); i++) {
    const std::vector<std::string> & route = tree.routes[i];
    this->encoder.route(route[0], route[1], route[2], route[3]);
  }
  this->encoder.endPrototype();
}

void
SoX3DSceneWriter::writeTree(TreeNode & node, const NodeInfo * parent, const std::string & fieldname)
{
  SoX3DEncoder::Node result;
  result.instance = node.prototype != nullptr;
  result.type = result.instance ? this->prototypenames[node.prototype.get()] : std::string(node.info->name);
  result.name = node.name;
  result.container = getContainer(parent, fieldname, result.instance ? getType(*node.prototype) : node.info, result.instance);
  if (node.written) {
    this->encoder.useNode(result);
    return;
  }
  node.written = TRUE;
  this->encoder.beginNode(result);

  std::map<std::string, const SoField *> values; // of the fields which are declared
  std::map<std::string, size_t> last; // which is the one that is used
  for (size_t i = 0; i < node.values.size(); i++) last[node.values[i].first] = i;
  for (size_t i = 0; i < node.values.size(); i++) {
    const std::string & name = node.values[i].first;
    if (last[name] != i) continue;
    const FieldInfo * info = node.findField(name);
    SbBool declared = FALSE;
    for (size_t j = 0; j < node.fields.size(); j++) declared = declared || &node.fields[j]->info == info;
    if (declared) values[name] = node.values[i].second.get();
    else if (isValueField(info)) this->encoder.value(name, this->getValue(info, *node.values[i].second));
  }

  std::vector<SoX3DEncoder::Connection> connections;
  for (size_t i = 0; i < node.is.size(); i++) {
    const SoX3DEncoder::Connection connection = { node.is[i].first, node.is[i].second, FALSE };
    connections.push_back(connection);
  }
  for (size_t i = 0; i < node.fields.size(); i++) {
    const SoX3DDeclaration & field = *node.fields[i];
    const SoX3DEncoder::Declaration declaration = { field.info.access, field.type, field.name };
    std::string is;
    for (size_t j = 0; j < connections.size() && is.empty(); j++) {
      if (connections[j].field != field.name) continue;
      is = connections[j].prototypefield;
      connections[j].declared = TRUE;
    }
    size_t child = 0;
    while (child < node.children.size() && node.children[child].first != field.name) child++;
    if (is.empty() && child < node.children.size()) {
      this->encoder.beginDeclaredNodes(declaration);
      for (size_t j = 0; j < node.children[child].second.size(); j++) this->writeTree(*node.children[child].second[j], NULL, "");
      this->encoder.endNodes();
    }
    else if (is.empty() && values.count(field.name)) {
      const SoX3DFieldValue value = this->getValue(&field.info, *values[field.name]);
      this->encoder.declare(declaration, &value, is);
    }
    else this->encoder.declare(declaration, NULL, is);
  }
  this->encoder.connect(connections);
  for (size_t i = 0; i < node.children.size(); i++) {
    const std::string & name = node.children[i].first;
    SbBool declared = FALSE;
    for (size_t j = 0; j < node.fields.size(); j++) declared = declared || node.fields[j]->name == name;
    if (declared) continue;
    if (node.children[i].second.empty() && !node.prototype) continue;
    this->encoder.beginNodes(name, node.findField(name)->type[0] == 'M');
    for (size_t j = 0; j < node.children[i].second.size(); j++) {
      this->writeTree(*node.children[i].second[j], node.prototype ? NULL : node.info, name);
    }
    this->encoder.endNodes();
  }
  this->encoder.endNode();
}

#endif // HAVE_X3D
