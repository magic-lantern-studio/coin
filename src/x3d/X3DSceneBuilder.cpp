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

#include "x3d/SoX3DSceneBuilderP.h"

#include <cstdarg>
#include <cstring>

#include <Inventor/SbName.h>
#include <Inventor/SbString.h>
#include <Inventor/SoType.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/errors/SoReadError.h>
#include <Inventor/fields/SoMFNode.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/lists/SoFieldList.h>

#include "x3d/SoX3DValueParserP.h"

typedef SoX3DTypeInfo::NodeInfo NodeInfo;
typedef SoX3DTypeInfo::FieldInfo FieldInfo;

// SoReadError::post() gets the line from the SoInput, but that has read all of
// the file already.
class SoX3DReadError : public SoReadError {
public:
  static void post(const std::string & message) {
    SoX3DReadError error;
    error.setDebugString("Coin read error: ");
    error.appendToDebugString(message.c_str());
    // SoError::handleError() does not know the handler for read errors.
    SoErrorCB * handler = SoReadError::getHandlerCallback();
    if (handler != SoError::defaultHandlerCB) handler(&error, SoReadError::getHandlerData());
    else error.handleError();
  }
};

SoX3DSceneBuilder::SoX3DSceneBuilder(const std::string & name, const SoX3DDB::Limits & maximum)
  : filename(name), directories(SoX3DUrl::getInputDirectories()), limits(maximum), scene(new SoX3DScene), instances(0.0), anglescale(1.0),
    numwarnings(0)
{
  this->scene->ref();
}

SoX3DSceneBuilder::~SoX3DSceneBuilder()
{
  if (this->scene) this->scene->unref();
  for (size_t i = 0; i < this->nodes.size(); i++) this->nodes[i]->unref();
}

std::string
SoX3DSceneBuilder::getLocation(const int line) const
{
  std::string result = this->filename.empty() ? std::string("X3D data") : this->filename;
  if (line > 0) result += ":" + std::to_string(line);
  return result + ": ";
}

void
SoX3DSceneBuilder::error(const int line, const char * format, ...)
{
  SbString message;
  va_list args;
  va_start(args, format);
  message.vsprintf(format, args);
  va_end(args);
  SoX3DReadError::post(this->getLocation(line) + message.getString());
}

void
SoX3DSceneBuilder::warning(const int line, const char * format, ...)
{
  const int MAXWARNINGS = 100;
  if (++this->numwarnings > MAXWARNINGS) return;
  SbString message;
  va_list args;
  va_start(args, format);
  message.vsprintf(format, args);
  va_end(args);
  std::string text = this->getLocation(line) + message.getString();
  if (this->numwarnings == MAXWARNINGS) text += " There may be more problems, but this is the last message.";
  SoDebugError::postWarning("SoX3DDB::readAll", "%s", text.c_str());
}

void
SoX3DSceneBuilder::unsupported(const int line, const std::string & feature)
{
  if (!this->reported.insert(feature).second) return;
  this->warning(line, "%s not supported yet, and will be ignored.", feature.c_str());
}

void
SoX3DSceneBuilder::setVersion(const int line, const std::string & version)
{
  this->scene->setVersion(version.c_str());
  if (version != "3.0" && version != "3.1" && version != "3.2" && version != "3.3") {
    this->warning(line, "The version of X3D is \"%s\", but only 3.0 to 3.3 are supported.", version.c_str());
  }
}

void
SoX3DSceneBuilder::setProfile(const int line, const std::string & profile)
{
  static const char * const profiles[] = {
    "Core", "Interchange", "CADInterchange", "Interactive", "MedicalInterchange",
    "MPEG4Interactive", "MPEG-4", "Immersive", "Full"
  };
  this->scene->setProfile(profile.c_str());
  for (size_t i = 0; i < sizeof(profiles) / sizeof(profiles[0]); i++) {
    if (profile == profiles[i]) return;
  }
  this->warning(line, "There is no profile \"%s\".", profile.c_str());
}

// Returns the class for a node type, or a bad type if there is none.
static SoType
find_class(const NodeInfo * info)
{
  const SoType type = SoType::fromName((std::string("SoX3D") + info->name).c_str());
  return type.canCreateInstance() ? type : SoType::badType();
}

void
SoX3DSceneBuilder::addComponent(const int line, const std::string & name, const int level)
{
  this->scene->addComponent(name.c_str(), level);
  // The level is supported if all of its nodes are.
  SbBool found = FALSE;
  int supported = level;
  for (int i = 0; i < SoX3DTypeInfo::getNumNodes(); i++) {
    const NodeInfo * info = SoX3DTypeInfo::getNode(i);
    if (name != info->component) continue;
    found = TRUE;
    if (info->level <= supported && find_class(info).isBad()) supported = info->level - 1;
  }
  if (!found) this->warning(line, "There is no component \"%s\".", name.c_str());
  else if (supported <= 0) {
    this->warning(line, "The component %s is not supported yet. Its nodes will be ignored.", name.c_str());
  }
  else if (supported < level) {
    this->warning(line, "The component %s is only supported at level %d, but the file uses level %d. "
                  "Some nodes will be ignored.", name.c_str(), supported, level);
  }
}

void
SoX3DSceneBuilder::addUnit(const int line, const std::string & category, const std::string & name,
                           const double factor)
{
  if (category != "angle" && category != "force" && category != "length" && category != "mass") {
    this->warning(line, "There is no category \"%s\" for units.", category.c_str());
    return;
  }
  if (!(factor > 0.0)) {
    this->warning(line, "The conversion factor of the unit \"%s\" must be greater than zero.", name.c_str());
    return;
  }
  for (int i = 0; i < this->scene->getNumUnits(); i++) {
    if (this->scene->getUnitCategory(i) == category.c_str()) {
      this->warning(line, "There is already a unit for \"%s\".", category.c_str());
      return;
    }
  }
  this->scene->addUnit(category.c_str(), name.c_str(), factor);
  if (category == "angle") this->anglescale = factor;
}

void
SoX3DSceneBuilder::addMeta(const std::string & name, const std::string & content)
{
  this->scene->addMeta(name.c_str(), content.c_str());
}

void
SoX3DSceneBuilder::addPrototype(const int line, const std::string & name, const char * statement)
{
  this->unsupported(line, std::string(statement) + " is");
  this->reported.insert(name); // no message for each of its instances
}

SbBool
SoX3DSceneBuilder::beginNode(const int line, const std::string & type)
{
  OpenNode node;
  node.info = SoX3DTypeInfo::find(type.c_str());
  node.node = NULL;
  node.instances = 1.0;
  if (!node.info) {
    if (this->reported.insert(type).second) {
      this->warning(line, "There is no node type \"%s\". It will be ignored.", type.c_str());
    }
    return FALSE;
  }
  const SoType nodetype = find_class(node.info);
  if (nodetype.isBad()) {
    this->unsupported(line, "The node type " + type + " (component " + node.info->component +
                      ", level " + std::to_string(node.info->level) + ") is");
  }
  else {
    const SoX3DUrl::ReadScope scope(this->directories);
    node.node = static_cast<SoNode *>(nodetype.createInstance());
    node.node->ref();
    this->nodes.push_back(node.node);
  }
  this->open.push_back(node);
  return TRUE;
}

void
SoX3DSceneBuilder::define(const int line, const std::string & name)
{
  SbBool used = this->names.count(name) > 0;
  for (size_t i = 0; i < this->open.size(); i++) used = used || this->open[i].name == name;
  if (used) {
    this->warning(line, "The name \"%s\" is used for more than one node. It will be the last one from here on.",
                  name.c_str());
  }
  this->open.back().name = name;
  if (this->open.back().node) this->open.back().node->setName(name.c_str());
}

SbBool
SoX3DSceneBuilder::endNode(const int line, const std::string & field)
{
  const OpenNode node = this->open.back();
  this->open.pop_back();
  for (size_t i = 0; i < node.children.size(); i++) {
    const std::vector<SoNode *> & children = node.children[i].second;
    SoField * destination = node.node ? node.node->getField(node.children[i].first->name) : NULL;
    if (!destination || children.empty()) continue;
    if (destination->isOfType(SoMFNode::getClassTypeId())) {
      std::vector<const SoNode *> values(children.begin(), children.end());
      static_cast<SoMFNode *>(destination)->setValues(0, int(values.size()), &values[0]);
    }
    else if (destination->isOfType(SoSFNode::getClassTypeId())) {
      static_cast<SoSFNode *>(destination)->setValue(children.back());
    }
  }
  if (!node.name.empty()) this->names[node.name] = node;
  this->addNode(line, node, field);
  const double total = this->open.empty() ? this->instances : this->open.back().instances;
  if (total > this->limits.instances) {
    this->error(line, "The scene has more than the limit of %g nodes, as some are used many times.",
                this->limits.instances);
    return FALSE;
  }
  return TRUE;
}

void
SoX3DSceneBuilder::useNode(const int line, const std::string & name, const std::string & field)
{
  for (size_t i = 0; i < this->open.size(); i++) {
    if (this->open[i].name == name) {
      // It is allowed in a script, which is not supported.
      if (!this->open[i].node) return;
      this->warning(line, "The node \"%s\" can not be used inside itself.", name.c_str());
      return;
    }
  }
  const std::map<std::string, Node>::const_iterator it = this->names.find(name);
  if (it == this->names.end()) {
    this->warning(line, "There is no node with the name \"%s\" before this.", name.c_str());
    return;
  }
  this->addNode(line, it->second, field);
}

// Whether a node can be a value of a field.
static SbBool
is_accepted(const FieldInfo * field, const NodeInfo * node)
{
  if (!field->nodetypes) return TRUE;
  const char * type = field->nodetypes;
  while (*type) {
    const char * last = strchr(type, '|');
    const std::string name = last ? std::string(type, last) : std::string(type);
    if (name == node->name || node->conformsTo(name.c_str())) return TRUE;
    if (!last) break;
    type = last + 1;
  }
  return FALSE;
}

static SbBool
is_node_field(const FieldInfo * field)
{
  return strcmp(field->type + 2, "Node") == 0;
}

static SbBool
can_be_set(const FieldInfo * field)
{
  return field->access == SoX3DTypeInfo::INITIALIZE_ONLY || field->access == SoX3DTypeInfo::INPUT_OUTPUT;
}

void
SoX3DSceneBuilder::addNode(const int line, const Node & node, const std::string & fieldname)
{
  if (this->open.empty()) {
    if (!node.info->conformsTo("X3DChildNode") && strcmp(node.info->name, "LayerSet") != 0) {
      this->warning(line, "%s can not be a root node of a scene.", node.info->name);
      return;
    }
    this->instances += node.instances;
    if (node.node) this->scene->addChild(node.node);
    return;
  }

  OpenNode & parent = this->open.back();
  const FieldInfo * field = NULL;
  if (!fieldname.empty()) {
    field = parent.info->findField(fieldname.c_str());
    if (!field && !parent.node) return; // it can be one which is declared in a script
    if (!field || !is_node_field(field) || !can_be_set(field)) {
      this->warning(line, "%s has no field \"%s\" for nodes.", parent.info->name, fieldname.c_str());
      return;
    }
  }
  else {
    field = parent.info->findField(node.info->containerfield);
    if (field && !(is_node_field(field) && can_be_set(field) && is_accepted(field, node.info))) field = NULL;
    // It is clear what is meant if there is another field for this type.
    for (int i = 0; i < parent.info->numfields && !field; i++) {
      const FieldInfo * other = &parent.info->fields[i];
      if (is_node_field(other) && can_be_set(other) && other->nodetypes &&
          strcmp(other->nodetypes, "X3DNode") != 0 && is_accepted(other, node.info)) field = other;
    }
    if (!field) {
      this->warning(line, "%s can not be in %s.", node.info->name, parent.info->name);
      return;
    }
  }
  if (!is_accepted(field, node.info)) {
    this->warning(line, "%s can not be in the field \"%s\" of %s.", node.info->name, field->name, parent.info->name);
    return;
  }

  parent.instances += node.instances;
  if (!node.node) return;
  size_t i = 0;
  while (i < parent.children.size() && parent.children[i].first != field) i++;
  if (i == parent.children.size()) {
    parent.children.push_back(std::make_pair(field, std::vector<SoNode *>()));
  }
  else if (field->type[0] == 'S') {
    this->warning(line, "The field \"%s\" of %s can only have one node.", field->name, parent.info->name);
    return;
  }
  parent.children[i].second.push_back(node.node);
}

// Returns whether the values of a field are angles.
static SbBool
is_angle(const FieldInfo * field)
{
  const char * name = field->name;
  if (strcmp(field->type + 2, "Rotation") == 0) return TRUE;
  if (strcmp(field->type + 2, "Float") != 0) return FALSE;
  return strstr(name, "Angle") || strcmp(name, "angle") == 0 || strcmp(name, "angleRate") == 0 ||
    strcmp(name, "beamWidth") == 0 || strcmp(name, "rotation") == 0 ||
    (strcmp(name, "fieldOfView") == 0 && field->type[0] == 'S');
}

SbBool
SoX3DSceneBuilder::readField(SoX3DValueParser & parser, const FieldInfo * field)
{
  SoNode * node = this->open.back().node;
  return parser.readField(field->type, node ? node->getField(field->name) : NULL,
                          is_angle(field) ? this->anglescale : 1.0);
}

void
SoX3DSceneBuilder::addRoute(const int line, const std::string & fromnode, const std::string & fromfield,
                            const std::string & tonode, const std::string & tofield)
{
  const Route route = { line, fromnode, fromfield, tonode, tofield };
  // A name can be used again later for another node.
  if (this->names.count(fromnode) && this->names.count(tonode)) this->connect(route);
  else this->routes.push_back(route);
}

const FieldInfo *
SoX3DSceneBuilder::findRouteField(const Route & route, const Node & node, const std::string & name,
                                  const SbBool from)
{
  const FieldInfo * field = node.info->findField(name.c_str());
  if (!field) {
    // Fields which are inputOutput have two more names.
    const size_t length = name.length();
    if (!from && name.compare(0, 4, "set_") == 0) field = node.info->findField(name.c_str() + 4);
    if (from && length > 8 && name.compare(length - 8, 8, "_changed") == 0) {
      field = node.info->findField(name.substr(0, length - 8).c_str());
    }
    if (field && field->access != SoX3DTypeInfo::INPUT_OUTPUT) field = NULL;
  }
  if (!field && !node.node) return NULL; // it can be one which is declared in a script
  if (!field) {
    this->warning(route.line, "ROUTE: %s has no field \"%s\".", node.info->name, name.c_str());
    return NULL;
  }
  if (field->access != SoX3DTypeInfo::INPUT_OUTPUT &&
      field->access != (from ? SoX3DTypeInfo::OUTPUT_ONLY : SoX3DTypeInfo::INPUT_ONLY)) {
    this->warning(route.line, "ROUTE: The field \"%s\" of %s can not %s events.", name.c_str(),
                  node.info->name, from ? "send" : "receive");
    return NULL;
  }
  return field;
}

void
SoX3DSceneBuilder::connect(const Route & route)
{
  const std::map<std::string, Node>::const_iterator from = this->names.find(route.fromnode);
  const std::map<std::string, Node>::const_iterator to = this->names.find(route.tonode);
  if (from == this->names.end() || to == this->names.end()) {
    this->warning(route.line, "ROUTE: There is no node with the name \"%s\".",
                  (from == this->names.end() ? route.fromnode : route.tonode).c_str());
    return;
  }
  const FieldInfo * output = this->findRouteField(route, from->second, route.fromfield, TRUE);
  const FieldInfo * input = this->findRouteField(route, to->second, route.tofield, FALSE);
  if (!output || !input) return;
  if (strcmp(output->type, input->type) != 0) {
    this->warning(route.line, "ROUTE: The fields \"%s\" (%s) and \"%s\" (%s) do not have the same type.",
                  route.fromfield.c_str(), output->type, route.tofield.c_str(), input->type);
    return;
  }
  if (!from->second.node || !to->second.node) return; // not supported, which has been reported
  SoField * source = from->second.node->getField(output->name);
  SoField * destination = to->second.node->getField(input->name);
  if (!source || !destination) return;
  SoFieldList connections;
  source->getForwardConnections(connections);
  // It is allowed to have the same route again, without any effect. Nothing is
  // sent before there is an event.
  if (connections.find(destination) < 0) destination->connectFrom(source, TRUE, TRUE);
}

SoX3DScene *
SoX3DSceneBuilder::finish(void)
{
  for (size_t i = 0; i < this->routes.size(); i++) this->connect(this->routes[i]);
  std::map<std::string, Node>::const_iterator it;
  for (it = this->names.begin(); it != this->names.end(); ++it) {
    if (it->second.node) this->scene->setNamedNode(it->first.c_str(), it->second.node);
  }
  SoX3DScene * result = this->scene;
  this->scene = NULL;
  result->unrefNoDelete();
  return result;
}

#endif // HAVE_X3D
