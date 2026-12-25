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
#include <cstdio>
#include <cstring>

#include <Inventor/SbName.h>
#include <Inventor/SbString.h>
#include <Inventor/SoInput.h>
#include <Inventor/SoType.h>
#include <Inventor/X3Dnodes/SoX3DInline.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/X3Dnodes/SoX3DScript.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/errors/SoReadError.h>
#include <Inventor/fields/SoMFNode.h>
#include <Inventor/fields/SoMFString.h>
#include <Inventor/fields/SoMField.h>
#include <Inventor/fields/SoSFNode.h>

#include "x3d/SoX3DReadersP.h"
#include "x3d/SoX3DValueParserP.h"
#include "x3d/SoX3DUserFieldsP.h"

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

SoX3DSceneBuilder::SoX3DSceneBuilder(const std::string & name, const SoX3DDB::Limits & maximum,
                                     SoX3DLibrary * destination)
  : filename(name), limits(maximum), scene(new SoX3DScene), scope(&this->root), depth(0),
    library(destination), size(0.0), failed(FALSE), instances(0.0), anglescale(1.0), numwarnings(0)
{
  this->scene->ref();
  if (const SoX3DUrl::Context * outer = SoX3DUrl::getContext()) this->context = *outer;
  this->context.directories = SoX3DUrl::getInputDirectories();
  if (!this->filename.empty()) this->context.files.push_back(this->filename);
  if (!this->context.numfiles) this->context.numfiles = std::make_shared<int>(0);
  this->root.scene = this->scene->getContext();
  this->root.scene->url = this->filename;
  this->root.scene->readcontext = this->context;

  if (this->library) {
    Recording recording;
    recording.commands = &this->ignored;
    this->recordings.push_back(recording);
  }
  else {
    this->ownlibrary = this->root.scene->library;
    this->library = this->ownlibrary.get();
  }
}

SoX3DSceneBuilder::SoX3DSceneBuilder(const std::shared_ptr<SoX3DContext> & destination)
  : filename(destination->getTop()->url), context(destination->getTop()->readcontext), limits(SoX3DDB::getLimits()),
    scene(destination->getScene()), scope(&this->root), depth(0), ownlibrary(destination->getTop()->library),
    library(ownlibrary.get()), size(0.0), failed(FALSE), instances(0.0), anglescale(1.0), numwarnings(0)
{
  this->scene->ref();
  this->root.scene = destination;
  if (!this->context.numfiles) this->context.numfiles = std::make_shared<int>(0);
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
  SbString message;
  va_list args;
  va_start(args, format);
  message.vsprintf(format, args);
  va_end(args);
  this->post(line, message.getString());
}

void
SoX3DSceneBuilder::post(const int line, const std::string & message)
{
  const int MAXWARNINGS = 100;
  std::string text = this->getLocation(line) + message;
  // There can be many instances of the same prototype.
  if (this->numwarnings >= MAXWARNINGS || !this->messages.insert(text).second) return;
  this->numwarnings++;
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
SoX3DSceneBuilder::setEncoding(const char * encoding)
{
  this->root.scene->encoding = encoding;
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

// Returns whether the values of a field are angles.
SbBool
so_x3d_is_angle(const FieldInfo * field)
{
  const char * name = field->name;
  if (strcmp(field->type + 2, "Rotation") == 0) return TRUE;
  if (strcmp(field->type + 2, "Float") != 0) return FALSE;
  return strstr(name, "Angle") || strcmp(name, "angle") == 0 || strcmp(name, "angleRate") == 0 ||
    strcmp(name, "beamWidth") == 0 || strcmp(name, "rotation") == 0 ||
    (strcmp(name, "fieldOfView") == 0 && field->type[0] == 'S');
}

// Returns the class for a type of field, or a bad type if there is none.
static SoType
find_field_class(const std::string & type)
{
  if (type == "SFMatrix4f") return SoType::fromName("SFMatrix");
  if (type == "MFMatrix4f") return SoType::fromName("MFMatrix");
  const SoType result = SoType::fromName(type.c_str());
  return !result.isBad() && result.isDerivedFrom(SoField::getClassTypeId()) && result.canCreateInstance() ? result : SoType::badType();
}

// *************************************************************************
// Declarations of prototypes

// While a declaration is read, calls are stored in it instead of being done. This
// returns NULL if they should be done now.
SoX3DCommand *
SoX3DSceneBuilder::record(const SoX3DCommand::Type type, const int line)
{
  if (this->recordings.empty()) return NULL;
  Recording & recording = this->recordings.back();
  if (!recording.prototype) recording.commands->clear();
  recording.commands->push_back(SoX3DCommand(type, line));
  return &recording.commands->back();
}

void
SoX3DSceneBuilder::beginPrototype(const std::string & name)
{
  Recording recording;
  recording.prototype.reset(new SoX3DPrototype(name, this->context));
  recording.commands = &recording.prototype->body;
  this->recordings.push_back(recording);
}

const FieldInfo *
SoX3DSceneBuilder::addInterfaceField(const int line, const SoX3DTypeInfo::AccessType access,
                                     const std::string & type, const std::string & name)
{
  if (find_field_class(type).isBad()) return NULL;
  SoX3DPrototype * prototype = this->recordings.back().prototype.get();
  if (prototype->findField(name)) {
    this->warning(line, "The prototype %s has more than one field \"%s\". The first one is used.",
                  prototype->name.c_str(), name.c_str());
  }
  prototype->fields.push_back(std::make_shared<SoX3DPrototype::Field>(name, type, access));
  return &prototype->fields.back()->info;
}

SbBool
SoX3DSceneBuilder::readDefault(SoX3DValueParser & parser)
{
  SoX3DPrototype::Field * field = this->recordings.back().prototype->fields.back().get();
  SbBool ok;
  const FieldPtr value = this->parseField(parser, &field->info, ok);
  if (ok) field->value = value;
  return ok;
}

void
SoX3DSceneBuilder::beginDefaultNodes(void)
{
  Recording & recording = this->recordings.back();
  recording.commands = &recording.prototype->fields.back()->nodes;
}

void
SoX3DSceneBuilder::endDefaultNodes(void)
{
  this->beginPrototypeBody();
}

void
SoX3DSceneBuilder::beginPrototypeBody(void)
{
  Recording & recording = this->recordings.back();
  recording.commands = &recording.prototype->body;
}

void
SoX3DSceneBuilder::endPrototype(const int line)
{
  const PrototypePtr prototype = this->recordings.back().prototype;
  prototype->prototypes = this->recordings.back().prototypes;
  this->recordings.pop_back();
  SbBool empty = TRUE;
  for (size_t i = 0; i < prototype->body.size(); i++) {
    if (prototype->body[i].type == SoX3DCommand::BEGIN) empty = FALSE;
  }
  if (empty) this->warning(line, "There is no node in the prototype %s.", prototype->name.c_str());
  this->addPrototype(line, prototype);
}

void
SoX3DSceneBuilder::endExternalPrototype(const std::vector<std::string> & urls)
{
  const PrototypePtr prototype = this->recordings.back().prototype;
  this->recordings.pop_back();
  prototype->external = TRUE;
  prototype->urls = urls;
  this->addPrototype(0, prototype);
}

void
SoX3DSceneBuilder::addPrototype(const int line, const PrototypePtr & prototype)
{
  // Those which are declared in another one are only for the body of that.
  const SbBool inner = !this->recordings.empty() && this->recordings.back().prototype;
  std::vector<PrototypePtr> & destination = inner ? this->recordings.back().prototypes : this->prototypes;
  for (size_t i = 0; i < destination.size(); i++) {
    if (destination[i]->name != prototype->name) continue;
    this->warning(line, "There is already a prototype %s. The last one is used from here on.", prototype->name.c_str());
    break;
  }
  destination.push_back(prototype);
}

SoX3DSceneBuilder::PrototypePtr
SoX3DSceneBuilder::findPrototype(const std::string & name) const
{
  for (size_t i = this->recordings.size(); i > 0; i--) {
    const std::vector<PrototypePtr> & inner = this->recordings[i - 1].prototypes;
    for (size_t j = inner.size(); j > 0; j--) {
      if (inner[j - 1]->name == name) return inner[j - 1];
    }
  }
  for (size_t i = this->prototypes.size(); i > 0; i--) {
    if (this->prototypes[i - 1]->name == name) return this->prototypes[i - 1];
  }
  return PrototypePtr();
}

// Reads the prototypes in a file.
const SoX3DLibrary::Prototypes &
SoX3DSceneBuilder::load(const std::string & file)
{
  const std::map<std::string, SoX3DLibrary::Prototypes>::const_iterator it = this->library->files.find(file);
  if (it != this->library->files.end()) return it->second;
  SoX3DLibrary::Prototypes & result = this->library->files[file];
  SoInput in;
  if (!in.openFile(file.c_str())) return result;
  SoX3DSceneBuilder builder(file, this->limits, this->library);
  if (!so_x3d_read(&in, builder)) return result;
  result = builder.prototypes;
  return result;
}

// Returns the declaration with the body, or NULL if it can not be found.
SoX3DSceneBuilder::PrototypePtr
SoX3DSceneBuilder::resolve(const int line, const PrototypePtr & prototype)
{
  if (!prototype->external) return prototype;
  if (prototype->searched) return prototype->actual;
  prototype->searched = TRUE;
  this->library->external.push_back(prototype);
  for (size_t i = 0; i < prototype->urls.size() && !prototype->actual; i++) {
    const std::string & url = prototype->urls[i];
    const size_t end = url.find('#');
    const std::string name = end == std::string::npos ? "" : url.substr(end + 1);
    const SbString file = SoX3DUrl::findFile(url.substr(0, end).c_str(), prototype->context.directories);
    if (file.getLength() == 0) continue;
    const SoX3DLibrary::Prototypes found = this->load(file.getString());
    for (size_t j = 0; j < found.size() && !prototype->actual; j++) {
      // The first one is used if there is no name.
      if (name.empty() || found[j]->name == name) prototype->actual = this->resolve(line, found[j]);
    }
  }
  if (!prototype->actual) {
    this->warning(line, "The prototype %s could not be found. Its instances will be ignored.", prototype->name.c_str());
    return prototype->actual;
  }
  for (size_t i = 0; i < prototype->fields.size(); i++) {
    const SoX3DPrototype::Field * declared = prototype->fields[i].get();
    const SoX3DPrototype::Field * field = prototype->actual->findField(declared->name);
    if (!field || field->type != declared->type || field->info.access != declared->info.access) {
      this->warning(line, "The field \"%s\" of the prototype %s is not the same as in its file.",
                    declared->name.c_str(), prototype->name.c_str());
    }
  }
  return prototype->actual;
}

// The type of an instance is that of the first node in it.
const NodeInfo *
SoX3DSceneBuilder::getType(const int line, const PrototypePtr & prototype)
{
  PrototypePtr current = prototype;
  for (int i = 0; current && i <= this->limits.depth; i++) {
    const PrototypePtr actual = this->resolve(line, current);
    current.reset();
    for (size_t j = 0; actual && j < actual->body.size(); j++) {
      if (actual->body[j].type != SoX3DCommand::BEGIN) continue;
      if (actual->body[j].info) return actual->body[j].info;
      current = actual->body[j].prototype;
      break;
    }
  }
  return NULL;
}

// *************************************************************************
// Nodes

const FieldInfo *
SoX3DSceneBuilder::findField(const OpenNode & node, const std::string & name)
{
  if (!node.prototype) {
    for (size_t i = 0; i < node.fields.size(); i++) {
      if (node.fields[i]->name == name) return &node.fields[i]->info;
    }
    return node.info->findField(name.c_str());
  }
  const SoX3DPrototype::Field * field = node.prototype->findField(name);
  return field ? &field->info : NULL;
}

std::string
SoX3DSceneBuilder::getType(const OpenNode & node)
{
  return node.prototype ? node.prototype->name : std::string(node.info->name);
}

const FieldInfo *
SoX3DSceneBuilder::findField(const std::string & name) const
{
  if (this->recordings.empty()) return findField(this->scope->open.back(), name);
  return findField(this->recordings.back().open.back(), name);
}

std::string
SoX3DSceneBuilder::getNodeType(void) const
{
  if (this->recordings.empty()) return getType(this->scope->open.back());
  return getType(this->recordings.back().open.back());
}

SbBool
SoX3DSceneBuilder::beginNode(const int line, const std::string & type, const SbBool instance)
{
  const PrototypePtr prototype = this->findPrototype(type);
  const NodeInfo * info = prototype || instance ? NULL : SoX3DTypeInfo::find(type.c_str());
  if (!info && !prototype) {
    // The scene in a file with prototypes is not used.
    const SbBool used = this->recordings.empty() || this->recordings.back().prototype;
    if (used && this->reported.insert(type).second) {
      this->warning(line, "There is no %s \"%s\". It will be ignored.", instance ? "prototype" : "node type", type.c_str());
    }
    return FALSE;
  }
  if (SoX3DCommand * command = this->record(SoX3DCommand::BEGIN, line)) {
    command->info = info;
    command->prototype = prototype;
    OpenNode node;
    node.info = info;
    node.prototype = prototype;
    this->recordings.back().open.push_back(node);
  }
  else this->begin(line, info, prototype);
  return TRUE;
}

void
SoX3DSceneBuilder::begin(const int line, const NodeInfo * info, const PrototypePtr & prototype)
{
  OpenNode node;
  node.info = info;
  node.prototype = prototype;
  node.instances = 1.0;
  if (this->depth > 0 || prototype) this->size += 1.0;
  const SoType nodetype = info ? find_class(info) : SoType::badType();
  if (prototype) node.info = this->getType(line, prototype);
  else if (nodetype.isBad()) {
    this->unsupported(line, std::string("The node type ") + info->name + " (component " + info->component +
                      ", level " + std::to_string(info->level) + ") is");
  }
  else {
    // URLs in a prototype are relative to the file that is in.
    const SoX3DUrl::ReadScope readscope(this->scope->prototype ? this->scope->context : this->context);
    if (strcmp(info->component, "Geospatial") == 0) this->checkGeospatial(line, info);
    node.node = static_cast<SoNode *>(nodetype.createInstance());
    node.node->ref();
    this->nodes.push_back(node.node);
    if (node.node->isOfType(SoX3DScript::getClassTypeId())) {
      this->scene->addScript(static_cast<SoX3DScript *>(node.node), this->scope->scene);
      this->scope->hasscripts = TRUE;
    }
  }
  this->scope->open.push_back(node);
}

// These are only warnings, as there are many files with the first of them.
void
SoX3DSceneBuilder::checkGeospatial(const int line, const NodeInfo * info)
{
  int major = 0, minor = 0;
  if (strcmp(info->name, "GeoOrigin") == 0 && sscanf(this->scene->getVersion().getString(), "%d.%d", &major, &minor) == 2 &&
      (major > 3 || (major == 3 && minor >= 3)) && this->reported.insert("GeoOrigin").second) {
    this->warning(line, "GeoOrigin is not allowed in X3D 3.3. It is used here.");
  }
  for (int i = 0; i < this->scene->getNumUnits(); i++) {
    const SbString & category = this->scene->getUnitCategory(i);
    if ((category == "angle" || category == "length") && this->reported.insert("units").second) {
      this->warning(line, "Units are not used for geographic coordinates. They are in degrees and meters.");
    }
  }
}

const FieldInfo *
SoX3DSceneBuilder::addField(const int line, const SoX3DTypeInfo::AccessType access,
                            const std::string & type, const std::string & name)
{
  if (find_field_class(type).isBad()) return NULL;
  // It has no name if it can not be used, but its value still has to be read.
  const SbBool used = this->findField(name) == NULL;
  const std::shared_ptr<const SoX3DDeclaration> field = std::make_shared<SoX3DDeclaration>(used ? name : "", type, access);
  if (!used) {
    this->warning(line, "%s already has a field \"%s\". The first one is used.", this->getNodeType().c_str(), name.c_str());
  }
  if (SoX3DCommand * command = this->record(SoX3DCommand::FIELD, line)) {
    command->field = field;
    this->recordings.back().open.back().fields.push_back(field);
  }
  else this->declare(field);
  return &field->info;
}

void
SoX3DSceneBuilder::declare(const std::shared_ptr<const SoX3DDeclaration> & field)
{
  OpenNode & node = this->scope->open.back();
  node.fields.push_back(field);
  SoX3DUserFields * declared = node.node && !field->name.empty() ? SoX3DUserFields::get(node.node) : NULL;
  if (declared) (void) declared->add(field->info.access, field->info.type, field->info.name);
}

void
SoX3DSceneBuilder::setURLs(const std::vector<std::string> & urls)
{
  const std::shared_ptr<SoMFString> value(new SoMFString);
  for (size_t i = 0; i < urls.size(); i++) value->set1Value(int(i), urls[i].c_str());
  if (SoX3DCommand * command = this->record(SoX3DCommand::VALUE, 0)) {
    command->names[0] = "url";
    command->value = value;
  }
  else this->setValue(this->findField("url"), value);
}

void
SoX3DSceneBuilder::define(const int line, const std::string & name)
{
  if (SoX3DCommand * command = this->record(SoX3DCommand::DEFINE, line)) {
    command->names[0] = name;
    return;
  }
  SbBool used = this->scope->names.count(name) > 0;
  for (size_t i = 0; i < this->scope->open.size(); i++) used = used || this->scope->open[i].name == name;
  if (used) {
    this->warning(line, "The name \"%s\" is used for more than one node. It will be the last one from here on.",
                  name.c_str());
  }
  this->scope->open.back().name = name;
}

SbBool
SoX3DSceneBuilder::endNode(const int line, const std::string & field)
{
  if (SoX3DCommand * command = this->record(SoX3DCommand::END, line)) {
    command->names[0] = field;
    this->recordings.back().open.pop_back();
    return TRUE;
  }
  const OpenNode node = this->scope->open.back();
  this->scope->open.pop_back();
  SoX3DNodeRef result = node;
  if (node.prototype) {
    if (!this->instantiate(line, node, result)) return FALSE;
  }
  else {
    for (size_t i = 0; i < node.children.size(); i++) {
      SoField * destination = node.node ? node.node->getField(node.children[i].first->name) : NULL;
      std::vector<const SoNode *> values;
      for (size_t j = 0; j < node.children[i].second.size(); j++) {
        if (node.children[i].second[j].node) values.push_back(node.children[i].second[j].node);
      }
      if (!destination || values.empty()) continue;
      if (destination->isOfType(SoMFNode::getClassTypeId())) {
        static_cast<SoMFNode *>(destination)->setValues(0, int(values.size()), &values[0]);
      }
      else if (destination->isOfType(SoSFNode::getClassTypeId())) {
        static_cast<SoSFNode *>(destination)->setValue(const_cast<SoNode *>(values.back()));
      }
    }
  }

  // The fields which are fields of the prototype this is in.
  for (size_t i = 0; i < node.is.size(); i++) {
    SoX3DInterface & links = *this->scope->links;
    if (result.links) {
      const std::map<std::string, SoX3DInterface::Field>::const_iterator it =
        result.links->fields.find(node.is[i].first);
      if (it == result.links->fields.end()) continue;
      const std::vector<SoX3DInterface::Target> targets = it->second.targets;
      for (size_t j = 0; j < targets.size(); j++) links.addTarget(node.is[i].second, targets[j]);
    }
    else if (result.node) {
      const SoX3DInterface::Target target = { result.node, node.is[i].first };
      links.addTarget(node.is[i].second, target);
    }
  }

  if (!node.name.empty()) {
    this->scope->names[node.name] = result;
    if (result.node) result.node->setName(node.name.c_str());
  }
  if (result.info) this->addNode(line, result, field);
  return this->checkLimits(line);
}

SbBool
SoX3DSceneBuilder::checkLimits(const int line)
{
  if (this->failed) return FALSE;
  const double total = this->scope->open.empty() ? this->instances : this->scope->open.back().instances;
  if (total > this->limits.instances) {
    this->error(line, "The scene has more than the limit of %g nodes, as some are used many times.",
                this->limits.instances);
    this->failed = TRUE;
  }
  else if (this->size > this->limits.prototypesize) {
    this->error(line, "What is made from prototypes is larger than the limit of %g.", this->limits.prototypesize);
    this->failed = TRUE;
  }
  return !this->failed;
}

void
SoX3DSceneBuilder::useNode(const int line, const std::string & name, const std::string & field)
{
  if (SoX3DCommand * command = this->record(SoX3DCommand::USE, line)) {
    command->names[0] = name;
    command->names[1] = field;
    return;
  }
  const std::vector<OpenNode> & open = this->scope->open;
  for (size_t i = 0; i < open.size(); i++) {
    if (open[i].name == name) {
      // A script can have itself or a node it is in.
      if (open[i].node && open.back().node && open.back().node->isOfType(SoX3DScript::getClassTypeId())) {
        SoX3DNodeRef node = open[i];
        node.instances = 0.0;
        this->addNode(line, node, field);
        return;
      }
      if (!open[i].node && !open[i].prototype) return; // it is not supported
      this->warning(line, "The node \"%s\" can not be used inside itself.", name.c_str());
      return;
    }
  }
  const std::map<std::string, SoX3DNodeRef>::const_iterator it = this->scope->names.find(name);
  if (it == this->scope->names.end()) {
    if (this->imports.count(name) && this->scope == &this->root) {
      this->warning(line, "The node \"%s\" is imported, and can not be used with USE.", name.c_str());
    }
    else this->warning(line, "There is no node with the name \"%s\" before this.", name.c_str());
    return;
  }
  if (it->second.info) this->addNode(line, it->second, field);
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

const FieldInfo *
so_x3d_find_container(const NodeInfo * parent, const NodeInfo * node)
{
  const FieldInfo * field = parent->findField(node->containerfield);
  if (field && is_node_field(field) && can_be_set(field) && is_accepted(field, node)) return field;
  // It is clear what is meant if there is another field for this type.
  for (int i = 0; i < parent->numfields; i++) {
    const FieldInfo * other = &parent->fields[i];
    if (is_node_field(other) && can_be_set(other) && other->nodetypes &&
        strcmp(other->nodetypes, "X3DNode") != 0 && is_accepted(other, node)) return other;
  }
  return NULL;
}

void
SoX3DSceneBuilder::addNode(const int line, const SoX3DNodeRef & node, const std::string & fieldname)
{
  if (this->scope->open.empty()) {
    if (this->scope->prototype) {
      this->scope->roots.push_back(node);
      return;
    }
    if (!node.info->conformsTo("X3DChildNode") && strcmp(node.info->name, "LayerSet") != 0) {
      this->warning(line, "%s can not be a root node of a scene.", node.info->name);
      return;
    }
    this->instances += node.instances;
    if (node.node) this->scene->addChild(node.node);
    return;
  }

  OpenNode & parent = this->scope->open.back();
  const std::string type = getType(parent);
  const FieldInfo * field = NULL;
  if (!fieldname.empty() || parent.prototype) {
    field = findField(parent, fieldname);
    if (!field && !parent.node && !parent.prototype) return; // it is not supported
    if (!field || !is_node_field(field) || !can_be_set(field)) {
      this->warning(line, "%s has no field \"%s\" for nodes.", type.c_str(), fieldname.c_str());
      return;
    }
  }
  else {
    field = so_x3d_find_container(parent.info, node.info);
    if (!field) {
      this->warning(line, "%s can not be in %s.", node.info->name, type.c_str());
      return;
    }
  }
  if (!is_accepted(field, node.info)) {
    this->warning(line, "%s can not be in the field \"%s\" of %s.", node.info->name, field->name, type.c_str());
    return;
  }

  // For an instance, this depends on what it does with the nodes.
  if (!parent.prototype) parent.instances += node.instances;
  size_t i = 0;
  while (i < parent.children.size() && parent.children[i].first != field) i++;
  if (i == parent.children.size()) {
    parent.children.push_back(std::make_pair(field, std::vector<SoX3DNodeRef>()));
  }
  else if (field->type[0] == 'S' && !parent.children[i].second.empty()) {
    this->warning(line, "The field \"%s\" of %s can only have one node.", field->name, type.c_str());
    return;
  }
  if (node.node || parent.prototype) parent.children[i].second.push_back(node);
}

void
SoX3DSceneBuilder::beginNodes(const FieldInfo * field)
{
  if (SoX3DCommand * command = this->record(SoX3DCommand::NODES, 0)) {
    command->names[0] = field->name;
    return;
  }
  // It replaces the default value, also if there are no nodes.
  OpenNode & node = this->scope->open.back();
  if (!node.prototype) return;
  for (size_t i = 0; i < node.children.size(); i++) {
    if (node.children[i].first == field) return;
  }
  node.children.push_back(std::make_pair(field, std::vector<SoX3DNodeRef>()));
}

// *************************************************************************
// Values

// Returns NULL if there is no value, or no class for it.
SoX3DSceneBuilder::FieldPtr
SoX3DSceneBuilder::parseField(SoX3DValueParser & parser, const FieldInfo * info, SbBool & ok)
{
  const SoType type = find_field_class(info->type);
  std::shared_ptr<SoField> field;
  if (!type.isBad()) field.reset(static_cast<SoField *>(type.createInstance()));
  ok = parser.readField(info->type, field.get(), so_x3d_is_angle(info) ? this->anglescale : 1.0);
  return field;
}

SbBool
SoX3DSceneBuilder::readField(SoX3DValueParser & parser, const FieldInfo * field)
{
  if (!this->recordings.empty() || this->scope->open.back().prototype) {
    SbBool ok;
    const FieldPtr value = this->parseField(parser, field, ok);
    if (!ok || !value) return ok;
    if (SoX3DCommand * command = this->record(SoX3DCommand::VALUE, 0)) {
      command->names[0] = field->name;
      command->value = value;
    }
    else this->setValue(field, value);
    return TRUE;
  }
  SoNode * node = this->scope->open.back().node;
  return parser.readField(field->type, node ? node->getField(field->name) : NULL,
                          so_x3d_is_angle(field) ? this->anglescale : 1.0);
}

void
SoX3DSceneBuilder::setValue(const FieldInfo * field, const FieldPtr & value)
{
  OpenNode & node = this->scope->open.back();
  if (node.prototype) {
    node.values[field->name] = value;
    return;
  }
  SoField * destination = node.node ? node.node->getField(field->name) : NULL;
  if (!destination || !value || destination->getTypeId() != value->getTypeId()) return;
  if (value->isOfType(SoMField::getClassTypeId())) {
    this->size += static_cast<const SoMField *>(value.get())->getNum() / 100.0;
    if (this->size > this->limits.prototypesize) return; // endNode() has the error
  }
  destination->copyFrom(*value);
}

// *************************************************************************
// Instances of prototypes

void
SoX3DSceneBuilder::addIS(const int line, const std::string & fieldname, const std::string & prototypefield)
{
  if (SoX3DCommand * command = this->record(SoX3DCommand::IS, line)) {
    command->names[0] = fieldname;
    command->names[1] = prototypefield;
    return;
  }
  if (!this->scope->prototype) {
    this->warning(line, "IS can only be used in a prototype.");
    return;
  }
  const SoX3DPrototype::Field * outer = this->scope->prototype->findField(prototypefield);
  if (!outer) {
    this->warning(line, "The prototype %s has no field \"%s\".", this->scope->prototype->name.c_str(), prototypefield.c_str());
    return;
  }
  OpenNode & node = this->scope->open.back();
  if (!node.info) return; // it has been reported
  const auto find = [&](const std::string & name, const SbBool both) -> const FieldInfo * {
    const FieldInfo * found = findField(node, name);
    return found && both && found->access != SoX3DTypeInfo::INPUT_OUTPUT ? NULL : found;
  };
  const SoX3DTypeInfo::AccessType access = outer->info.access;
  const FieldInfo * field = so_x3d_find_event(fieldname, access == SoX3DTypeInfo::OUTPUT_ONLY, find);
  if (!field && !node.node && !node.prototype) return; // it is not supported
  if (!field) {
    this->warning(line, "%s has no field \"%s\".", getType(node).c_str(), fieldname.c_str());
    return;
  }
  if (outer->type != field->type) {
    this->warning(line, "IS: The fields \"%s\" (%s) and \"%s\" (%s) do not have the same type.",
                  fieldname.c_str(), field->type, prototypefield.c_str(), outer->type.c_str());
    return;
  }
  if (field->access != access && field->access != SoX3DTypeInfo::INPUT_OUTPUT) {
    this->warning(line, "IS: The fields \"%s\" and \"%s\" do not have access types which fit.",
                  fieldname.c_str(), prototypefield.c_str());
  }
  else node.is.push_back(std::make_pair(std::string(field->name), prototypefield));
  // It is clear what the value should be, also if the access types are wrong.
  if (!can_be_set(&outer->info) || !can_be_set(field)) return;

  if (is_node_field(field)) {
    std::vector<SoX3DNodeRef> values;
    if (!this->getNodes(outer, values)) return;
    this->beginNodes(field);
    for (size_t i = 0; i < values.size(); i++) {
      if (values[i].info) this->addNode(line, values[i], field->name);
    }
    return;
  }
  const std::map<std::string, FieldPtr> & values = this->scope->instance->values;
  const std::map<std::string, FieldPtr>::const_iterator it = values.find(prototypefield);
  const FieldPtr value = it == values.end() ? outer->value : it->second;
  if (value) this->setValue(field, value);
}

// Returns the nodes in a field of the prototype for the current instance. All uses
// of a field in it have the same nodes.
SbBool
SoX3DSceneBuilder::getNodes(const SoX3DPrototype::Field * field, std::vector<SoX3DNodeRef> & result)
{
  const OpenNode & instance = *this->scope->instance;
  for (size_t i = 0; i < instance.children.size(); i++) {
    if (field->name == instance.children[i].first->name) {
      result = instance.children[i].second;
      return TRUE;
    }
  }
  const std::map<std::string, std::vector<SoX3DNodeRef> >::const_iterator it = this->scope->defaults.find(field->name);
  if (it != this->scope->defaults.end()) {
    result = it->second;
    return TRUE;
  }
  // They are made as if they are not in the nodes which are open now.
  std::vector<OpenNode> open;
  std::vector<SoX3DNodeRef> roots;
  open.swap(this->scope->open);
  roots.swap(this->scope->roots);
  const SbBool ok = this->replay(field->nodes);
  open.swap(this->scope->open);
  roots.swap(this->scope->roots);
  this->scope->defaults[field->name] = roots;
  result = roots;
  return ok;
}

SbBool
SoX3DSceneBuilder::replay(const Commands & commands)
{
  this->size += commands.size() / 10.0;
  for (size_t i = 0; i < commands.size() && !this->failed; i++) {
    const SoX3DCommand & command = commands[i];
    switch (command.type) {
    case SoX3DCommand::BEGIN:
      this->begin(command.line, command.info, command.prototype);
      break;
    case SoX3DCommand::FIELD:
      this->declare(command.field);
      break;
    case SoX3DCommand::DEFINE:
      this->define(command.line, command.names[0]);
      break;
    case SoX3DCommand::VALUE:
      this->setValue(this->findField(command.names[0]), command.value);
      break;
    case SoX3DCommand::NODES:
      this->beginNodes(this->findField(command.names[0]));
      break;
    case SoX3DCommand::IS:
      this->addIS(command.line, command.names[0], command.names[1]);
      break;
    case SoX3DCommand::END:
      (void) this->endNode(command.line, command.names[0]);
      break;
    case SoX3DCommand::USE:
      this->useNode(command.line, command.names[0], command.names[1]);
      break;
    case SoX3DCommand::ROUTE:
      this->addRoute(command.line, command.names[0], command.names[1], command.names[2], command.names[3]);
      break;
    }
  }
  return !this->failed;
}

// Makes the nodes for an instance. The result is the first of them, which is what
// is used in the scene.
SbBool
SoX3DSceneBuilder::instantiate(const int line, const OpenNode & instance, SoX3DNodeRef & result)
{
  result = SoX3DNodeRef();
  const PrototypePtr prototype = this->resolve(line, instance.prototype);
  if (!prototype) return TRUE;
  if (prototype->active) {
    this->warning(line, "The prototype %s can not be used inside itself.", prototype->name.c_str());
    return TRUE;
  }
  if (this->depth >= this->limits.depth) {
    this->error(line, "Prototypes are nested deeper than the limit of %d.", this->limits.depth);
    this->failed = TRUE;
    return FALSE;
  }

  Scope inner;
  inner.prototype = prototype.get();
  inner.instance = &instance;
  // Those which are values from the instance can be relative to this file.
  inner.context = prototype->context;
  inner.context.directories.insert(inner.context.directories.end(), this->context.directories.begin(),
                                   this->context.directories.end());
  inner.links.reset(new SoX3DInterface);
  for (size_t i = 0; i < prototype->fields.size(); i++) {
    const SoX3DPrototype::Field * field = prototype->fields[i].get();
    inner.links->addField(field->name, field->type, field->info.access);
  }
  inner.links->name = instance.prototype->name;
  inner.links->prototype = instance.prototype;
  inner.links->top = this->root.scene->getTop();
  inner.scene.reset(new SoX3DContext);
  inner.scene->parent = this->scope->scene;
  inner.scene->instance = inner.links.get();

  Scope * outer = this->scope;
  this->scope = &inner;
  this->depth++;
  prototype->active = TRUE;
  const SbBool ok = this->replay(prototype->body);
  for (size_t i = 0; ok && i < inner.routes.size(); i++) this->connect(inner.routes[i]);
  prototype->active = FALSE;
  this->depth--;
  this->scope = outer;
  if (!ok) return FALSE;

  for (size_t i = 0; i < prototype->fields.size(); i++) {
    const SoX3DPrototype::Field * field = prototype->fields[i].get();
    if (field->info.access == SoX3DTypeInfo::INPUT_ONLY || field->info.access == SoX3DTypeInfo::OUTPUT_ONLY ||
        is_node_field(&field->info)) continue;
    const std::map<std::string, FieldPtr>::const_iterator value = instance.values.find(field->name);
    if (value != instance.values.end() && value->second) inner.links->setValue(field->name, *value->second);
    else if (field->value) inner.links->setValue(field->name, *field->value);
  }

  std::map<std::string, std::vector<SoX3DNodeRef> >::const_iterator defaults;
  for (defaults = inner.defaults.begin(); defaults != inner.defaults.end(); ++defaults) {
    std::vector<SoNode *> values;
    for (size_t i = 0; i < defaults->second.size(); i++) {
      if (defaults->second[i].node) values.push_back(defaults->second[i].node);
    }
    inner.links->setDefaultNodes(defaults->first, values);
  }

  if (!inner.roots.empty()) result = inner.roots[0];
  // The others are not seen, but still get and send events.
  for (size_t i = 1; i < inner.roots.size(); i++) {
    if (inner.roots[i].node) this->scene->keepNode(inner.roots[i].node);
  }
  result.links = inner.links;
  if (result.node) SoX3DInterface::add(result.node, inner.links);
  // This is only needed for scripts.
  if (inner.hasscripts) {
    std::map<std::string, SoX3DNodeRef>::const_iterator it;
    for (it = inner.names.begin(); it != inner.names.end(); ++it) inner.scene->setName(it->first, it->second);
    inner.scene->routes = inner.connected;
    inner.scene->prototypes = prototype->prototypes;
  }
  return TRUE;
}

// *************************************************************************
// Routes

void
SoX3DSceneBuilder::addRoute(const int line, const std::string & fromnode, const std::string & fromfield,
                            const std::string & tonode, const std::string & tofield)
{
  if (SoX3DCommand * command = this->record(SoX3DCommand::ROUTE, line)) {
    const std::string names[] = { fromnode, fromfield, tonode, tofield };
    for (int i = 0; i < 4; i++) command->names[i] = names[i];
    return;
  }
  const Route route = { line, fromnode, fromfield, tonode, tofield };
  // A name can be used again later for another node.
  if (this->scope->names.count(fromnode) && this->scope->names.count(tonode)) this->connect(route);
  else this->scope->routes.push_back(route);
}

void
SoX3DSceneBuilder::connect(const Route & route)
{
  const std::string * names[] = { &route.fromnode, &route.tonode };
  const std::string * fields[] = { &route.fromfield, &route.tofield };
  SoX3DImportRoute imported;
  for (int i = 0; i < 2; i++) {
    const std::map<std::string, SoX3DNodeRef>::const_iterator node = this->scope->names.find(*names[i]);
    const std::map<std::string, Import>::const_iterator import = this->imports.find(*names[i]);
    imported.ends[i].field = *fields[i];
    if (node != this->scope->names.end()) imported.ends[i].node = node->second;
    else if (import != this->imports.end() && this->scope == &this->root) {
      const std::map<std::string, SoX3DNodeRef>::const_iterator source = this->root.names.find(import->second.inlinename);
      if (source == this->root.names.end() || !source->second.node ||
          !source->second.node->isOfType(SoX3DInline::getClassTypeId())) return; // finish() has the message
      imported.ends[i].inlinenode = static_cast<SoX3DInline *>(source->second.node);
      imported.ends[i].exported = import->second.exported;
    }
    else {
      this->warning(route.line, "ROUTE: There is no node with the name \"%s\".", names[i]->c_str());
      return;
    }
  }
  if (imported.ends[0].inlinenode || imported.ends[1].inlinenode) {
    imported.location = this->getLocation(route.line);
    this->scene->addImportRoute(imported);
    return;
  }
  const std::string problem = SoX3DNodeRef::connect(imported.ends[0].node, route.fromfield, imported.ends[1].node, route.tofield);
  if (!problem.empty()) this->post(route.line, "ROUTE: " + problem);
  else if (imported.ends[0].node.node && imported.ends[1].node.node) {
    this->scope->connected.push_back(std::make_shared<SoX3DContext::Route>(imported.ends[0].node, route.fromfield,
                                                                           imported.ends[1].node, route.tofield));
  }
}

void
SoX3DSceneBuilder::addImport(const int line, const std::string & inlinename, const std::string & exported,
                             const std::string & name)
{
  if (!this->recordings.empty()) {
    if (this->recordings.back().prototype) this->unsupported(line, "IMPORT in a prototype is");
    return;
  }
  if (this->imports.count(name)) this->warning(line, "The name \"%s\" is imported more than once.", name.c_str());
  const Import import = { line, inlinename, exported };
  this->imports[name] = import;
}

void
SoX3DSceneBuilder::addExport(const int line, const std::string & name, const std::string & exported)
{
  if (!this->recordings.empty()) {
    if (this->recordings.back().prototype) this->warning(line, "EXPORT can not be used in a prototype.");
    return;
  }
  this->exports.push_back(std::make_pair(line, std::make_pair(name, exported)));
}

SoX3DScene *
SoX3DSceneBuilder::finish(void)
{
  std::map<std::string, Import>::const_iterator import;
  for (import = this->imports.begin(); import != this->imports.end(); ++import) {
    const std::map<std::string, SoX3DNodeRef>::const_iterator node = this->root.names.find(import->second.inlinename);
    if (node == this->root.names.end() || !node->second.info || strcmp(node->second.info->name, "Inline") != 0) {
      this->warning(import->second.line, "IMPORT: There is no Inline node with the name \"%s\".",
                    import->second.inlinename.c_str());
    }
    if (this->root.names.count(import->first)) {
      this->warning(import->second.line, "IMPORT: There is already a node with the name \"%s\".", import->first.c_str());
    }
  }
  for (size_t i = 0; i < this->root.routes.size(); i++) this->connect(this->root.routes[i]);

  std::map<std::string, SoX3DNodeRef>::const_iterator it;
  for (it = this->root.names.begin(); it != this->root.names.end(); ++it) {
    if (it->second.node) this->scene->setNamedNode(it->first, it->second);
  }
  for (import = this->imports.begin(); import != this->imports.end(); ++import) {
    it = this->root.names.find(import->second.inlinename);
    if (it == this->root.names.end() || !it->second.node || !it->second.node->isOfType(SoX3DInline::getClassTypeId())) continue;
    this->root.scene->setImport(import->first, it->second.node, import->second.exported);
  }
  this->root.scene->routes = this->root.connected;
  this->root.scene->prototypes = this->prototypes;
  for (size_t i = 0; i < this->exports.size(); i++) {
    const std::string & name = this->exports[i].second.first;
    it = this->root.names.find(name);
    if (it != this->root.names.end()) this->scene->setExport(this->exports[i].second.second, it->second);
    else if (this->imports.count(name)) {
      this->warning(this->exports[i].first, "EXPORT: The node \"%s\" is imported, and can not be exported.", name.c_str());
    }
    else this->warning(this->exports[i].first, "EXPORT: There is no node with the name \"%s\".", name.c_str());
  }
  this->finishNodes();
  this->scene->connectImports();

  SoX3DScene * result = this->scene;
  this->scene = NULL;
  result->unrefNoDelete();
  return result;
}

void
SoX3DSceneBuilder::finishNodes(void)
{
  // All other files are read now, so that the scene is complete.
  for (size_t i = 0; i < this->nodes.size(); i++) {
    if (this->nodes[i]->isOfType(SoX3DInline::getClassTypeId())) static_cast<SoX3DInline *>(this->nodes[i])->update();
  }
  for (size_t i = 0; i < this->nodes.size(); i++) {
    if (this->nodes[i]->isOfType(SoX3DScript::getClassTypeId())) static_cast<SoX3DScript *>(this->nodes[i])->activate();
  }
}

// *************************************************************************
// Adding to a scene

// Returns a node which is used after this object has been destroyed.
SoNode *
SoX3DSceneBuilder::release(SoNode * node)
{
  if (!node) return NULL;
  node->ref();
  for (size_t i = 0; i < this->nodes.size(); i++) this->nodes[i]->unref();
  this->nodes.clear();
  node->unrefNoDelete();
  return node;
}

SoNode *
SoX3DSceneBuilder::createNode(const std::string & type)
{
  const NodeInfo * info = SoX3DTypeInfo::find(type.c_str());
  if (!info || find_class(info).isBad()) return NULL;
  this->begin(0, info, PrototypePtr());
  // A script is not active before it has its fields.
  return this->release(this->root.open.back().node);
}

SoNode *
SoX3DSceneBuilder::createInstance(const PrototypePtr & prototype)
{
  this->begin(0, NULL, prototype);
  const OpenNode node = this->root.open.back();
  this->root.open.clear();
  SoX3DNodeRef result;
  if (!this->instantiate(0, node, result) || !this->checkLimits(0)) return NULL;
  this->finishNodes();
  return this->release(result.node);
}

SbBool
SoX3DSceneBuilder::loadPrototype(const PrototypePtr & prototype)
{
  return this->resolve(0, prototype) != nullptr;
}

#endif // HAVE_X3D
