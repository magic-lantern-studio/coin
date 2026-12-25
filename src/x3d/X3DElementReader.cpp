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

#include "x3d/SoX3DElementReaderP.h"

#include <cstring>

#include <Inventor/X3Dnodes/SoX3DDB.h>
#include <Inventor/fields/SoMFString.h>

#include "x3d/SoX3DSceneBuilderP.h"
#include "x3d/SoX3DValueParserP.h"

SoX3DElementReader::SoX3DElementReader(SoX3DSceneBuilder & scenebuilder)
  : builder(scenebuilder), line(0), failed(FALSE), hasscene(FALSE)
{
}

void
SoX3DElementReader::text(const char * text, const size_t length)
{
  if (!this->open.empty() && this->open.back().hascode) this->open.back().text.append(text, length);
}

// The spaces between the elements before it are not a part of the code.
void
SoX3DElementReader::startSection(void)
{
  if (this->open.empty()) return;
  std::string & text = this->open.back().text;
  if (text.find_first_not_of(" \t\r\n") == std::string::npos) text.clear();
}

void
SoX3DElementReader::end(void)
{
  if (!this->failed && !this->hasscene) this->builder.warning(0, "There is no Scene element.");
}

// Returns the value of an attribute, or NULL if it is not there.
static const char *
get_attribute(const char ** attributes, const char * name)
{
  for (; *attributes; attributes += 2) {
    if (strcmp(attributes[0], name) == 0) return attributes[1];
  }
  return NULL;
}

// Whether an element is one of the nodes with code in them.
static SbBool
can_have_code(const char * name)
{
  return strcmp(name, "Script") == 0 || strcmp(name, "ShaderPart") == 0 || strcmp(name, "ShaderProgram") == 0;
}

void
SoX3DElementReader::start(const int currentline, const char * name, const char ** attributes)
{
  if (this->failed) return;
  const int line = this->line = currentline;
  if (int(this->open.size()) > SoX3DDB::getLimits().depth) {
    this->builder.error(line, "Elements are nested deeper than the limit of %d.", SoX3DDB::getLimits().depth);
    this->failed = TRUE;
    return;
  }

  const char * const colon = strrchr(name, ':');
  const char * const localname = colon ? colon + 1 : name;
  if (strcmp(localname, "EncryptedData") == 0 || strcmp(localname, "Signature") == 0) {
    this->builder.error(line, "The file is encrypted or signed (element \"%s\"), which is not supported.", name);
    this->failed = TRUE;
    return;
  }

  const Element parent = this->open.empty() ? DOCUMENT : this->open.back().element;
  Open element = { EMPTY, std::string(), line, FALSE, FALSE, std::string(), std::string() };
  if (parent == DOCUMENT) {
    if (strcmp(name, "X3D") != 0) {
      this->builder.error(line, "This is not an X3D file, as the first element is \"%s\".", name);
      this->failed = TRUE;
      return;
    }
    element.element = X3D;
    const char * version = get_attribute(attributes, "version");
    const char * profile = get_attribute(attributes, "profile");
    // The version is required, but it is not a problem if it is missing.
    if (version) this->builder.setVersion(line, version);
    if (profile) this->builder.setProfile(line, profile);
    else this->builder.warning(line, "The X3D element has no profile.");
  }
  else if (parent == X3D) {
    if (strcmp(name, "head") == 0) element.element = HEAD;
    else if (strcmp(name, "Scene") == 0) {
      if (this->hasscene) this->builder.warning(line, "There is more than one Scene element.");
      this->hasscene = TRUE;
      element.element = SCENE;
    }
    else this->builder.warning(line, "The element \"%s\" can not be here, and will be ignored.", name);
  }
  else if (parent == HEAD) this->readHeadElement(name, attributes);
  else if (parent == SCENE || parent == NODE || parent == BODY || parent == VALUE || parent == DEFAULT) {
    // It is clear which field it is for in some elements.
    if (parent == VALUE || parent == DEFAULT) element.field = this->open.back().field;
    element.element = this->startNode(name, attributes, element.field);
    // The attribute is kept, as the text is after what is in it.
    element.hascode = element.element == NODE && can_have_code(name);
    element.isscript = strcmp(name, "Script") == 0;
    const char * url = element.hascode ? get_attribute(attributes, "url") : NULL;
    if (url) element.url = url;
  }
  else if (parent == PROTOTYPE && strcmp(name, "ProtoInterface") == 0) element.element = INTERFACE;
  else if (parent == PROTOTYPE && strcmp(name, "ProtoBody") == 0) {
    this->builder.beginPrototypeBody();
    element.element = BODY;
  }
  else if ((parent == INTERFACE || parent == EXTERNAL) && strcmp(name, "field") == 0) {
    element.element = this->readInterfaceField(attributes, parent == INTERFACE);
  }
  else if (parent == IS && strcmp(name, "connect") == 0) {
    const char * nodefield = get_attribute(attributes, "nodeField");
    const char * prototypefield = get_attribute(attributes, "protoField");
    if (nodefield && prototypefield) this->builder.addIS(line, nodefield, prototypefield);
    else this->builder.warning(line, "A connect element must have a nodeField and a protoField.");
  }
  else if (parent != EMPTY) {
    this->builder.warning(line, "The element \"%s\" can not be here, and will be ignored.", name);
  }
  this->open.push_back(element);
}

void
SoX3DElementReader::finish(const int currentline)
{
  if (this->failed) return;
  this->line = currentline;
  const Open element = this->open.back();
  this->open.pop_back();
  if (element.hascode && element.text.find_first_not_of(" \t\r\n") != std::string::npos) {
    std::vector<std::string> list;
    this->readUrls(element.url.c_str(), list);
    // The code of a script starts with the name of the language.
    const std::string text = element.text.substr(element.text.find_first_not_of(" \t\r\n"));
    const SbBool isshader = !element.isscript && text.compare(0, 5, "data:") != 0;
    list.push_back(isshader ? element.text : text);
    this->builder.setURLs(list);
  }
  if (element.element == NODE && !this->builder.endNode(element.line, element.field)) this->failed = TRUE;
  else if (element.element == PROTOTYPE) this->builder.endPrototype(element.line);
  else if (element.element == EXTERNAL) this->builder.endExternalPrototype(this->urls);
  else if (element.element == DEFAULT) this->builder.endDefaultNodes();
}

// Reads the elements in the head element.
void
SoX3DElementReader::readHeadElement(const char * name, const char ** attributes)
{
  const int line = this->line;
  const char * id = get_attribute(attributes, "name");
  if (strcmp(name, "meta") == 0) {
    const char * content = get_attribute(attributes, "content");
    // It can have http-equiv instead of a name.
    if (!id) id = get_attribute(attributes, "http-equiv");
    this->builder.addMeta(id ? id : "", content ? content : "");
  }
  else if (strcmp(name, "component") == 0) {
    const char * text = get_attribute(attributes, "level");
    int64_t level = 0;
    SbBool ok = id && text;
    if (ok) {
      SoX3DValueParser value(text, strlen(text), SoX3DValueParser::XML);
      ok = value.readInteger(level) && !value.skipSpace();
    }
    if (ok) this->builder.addComponent(line, id, int(SbClamp(level, int64_t(0), int64_t(1000))));
    else this->builder.warning(line, "The component element must have a name and a level.");
  }
  else if (strcmp(name, "unit") == 0) {
    const char * category = get_attribute(attributes, "category");
    const char * text = get_attribute(attributes, "conversionFactor");
    double factor = 1.0;
    SbBool ok = category && id && text;
    if (ok) {
      SoX3DValueParser value(text, strlen(text), SoX3DValueParser::XML);
      ok = value.readDouble(factor) && !value.skipSpace();
    }
    if (ok) this->builder.addUnit(line, category, id, factor);
    else this->builder.warning(line, "The unit element must have a category, name and conversionFactor.");
  }
  else this->builder.warning(line, "The element \"%s\" can not be here, and will be ignored.", name);
}

void
SoX3DElementReader::readRoute(const char ** attributes)
{
  static const char * const names[] = { "fromNode", "fromField", "toNode", "toField" };
  std::string values[4];
  for (int i = 0; i < 4; i++) {
    const char * value = get_attribute(attributes, names[i]);
    if (!value) {
      this->builder.warning(this->line, "A ROUTE element must have the attribute \"%s\".", names[i]);
      return;
    }
    values[i] = value;
  }
  this->builder.addRoute(this->line, values[0], values[1], values[2], values[3]);
}

// Reads an element of the scene. The fields are its attributes.
SoX3DElementReader::Element
SoX3DElementReader::startNode(const char * name, const char ** attributes, std::string & field)
{
  const int line = this->line;
  if (strcmp(name, "ROUTE") == 0) {
    this->readRoute(attributes);
    return EMPTY;
  }
  const char * id = get_attribute(attributes, "name");
  if (strcmp(name, "ProtoDeclare") == 0 || strcmp(name, "ExternProtoDeclare") == 0 || strcmp(name, "ProtoInstance") == 0) {
    if (!id) {
      this->builder.warning(line, "A %s element must have a name.", name);
      return EMPTY;
    }
    if (strcmp(name, "ProtoInstance") == 0) return this->readNode(id, attributes, field, TRUE);
    this->builder.beginPrototype(id);
    if (strcmp(name, "ProtoDeclare") == 0) return PROTOTYPE;
    const char * url = get_attribute(attributes, "url");
    this->readUrls(url ? url : "", this->urls);
    return EXTERNAL;
  }
  if (strcmp(name, "IMPORT") == 0 || strcmp(name, "EXPORT") == 0) {
    const SbBool import = strcmp(name, "IMPORT") == 0;
    const char * inlinename = get_attribute(attributes, "inlineDEF");
    const char * node = get_attribute(attributes, import ? "importedDEF" : "localDEF");
    if (import && !node) node = get_attribute(attributes, "exportedDEF"); // from an earlier version
    const char * other = get_attribute(attributes, "AS");
    if (!node || (import && !inlinename)) {
      this->builder.warning(line, "The attributes of the %s element are not complete.", name);
    }
    else if (import) this->builder.addImport(line, inlinename, node, other ? other : node);
    else this->builder.addExport(line, node, other ? other : node);
    return EMPTY;
  }
  const Element parent = this->open.back().element;
  if (parent == NODE && strcmp(name, "IS") == 0) return IS;
  if (parent == NODE && strcmp(name, "fieldValue") == 0) return this->readFieldValue(attributes, field);
  if (parent == NODE && strcmp(name, "field") == 0) return this->readDeclaration(attributes, field);
  return this->readNode(name, attributes, field, FALSE);
}

SoX3DElementReader::Element
SoX3DElementReader::readNode(const char * name, const char ** attributes, std::string & field, const SbBool instance)
{
  const int line = this->line;
  const char * container = get_attribute(attributes, "containerField");
  if (container && field.empty()) field = container;
  const char * use = get_attribute(attributes, "USE");
  if (use) {
    this->builder.useNode(line, use, field);
    return EMPTY;
  }
  if (!this->builder.beginNode(line, name, instance)) return EMPTY;
  const char * def = get_attribute(attributes, "DEF");
  if (def && *def) this->builder.define(line, def);
  if (!instance) this->readFields(attributes);
  return NODE;
}

// Sets a field of the current node.
void
SoX3DElementReader::setField(const SoX3DTypeInfo::FieldInfo * field, const char * text)
{
  const int line = this->line;
  const std::string type = this->builder.getNodeType();
  if (field->access == SoX3DTypeInfo::INPUT_ONLY || field->access == SoX3DTypeInfo::OUTPUT_ONLY) {
    this->builder.warning(line, "The field \"%s\" of %s is for events, and can not have a value.",
                          field->name, type.c_str());
    return;
  }
  if (strcmp(field->type + 2, "Node") == 0) {
    this->builder.warning(line, "The nodes for the field \"%s\" of %s must be elements in it.",
                          field->name, type.c_str());
    return;
  }
  SoX3DValueParser value(text, strlen(text), SoX3DValueParser::XML);
  if (!this->builder.readField(value, field)) {
    this->builder.warning(line, "%s, in the field \"%s\" of %s. It is not set.",
                          value.getError().c_str(), field->name, type.c_str());
  }
  else if (value.skipSpace()) {
    this->builder.warning(line, "There is something after the value of the field \"%s\" of %s.",
                          field->name, type.c_str());
  }
}

void
SoX3DElementReader::readFields(const char ** attributes)
{
  for (const char ** attribute = attributes; *attribute; attribute += 2) {
    static const char * const others[] = { "DEF", "USE", "containerField", "class", "id", "style" };
    SbBool other = strchr(attribute[0], ':') != NULL || strcmp(attribute[0], "xmlns") == 0;
    const SoX3DTypeInfo::FieldInfo * field = this->builder.findField(attribute[0]);
    for (size_t i = 0; i < sizeof(others) / sizeof(others[0]) && !field; i++) {
      if (strcmp(attribute[0], others[i]) == 0) other = TRUE;
    }
    if (other) continue;
    if (field) this->setField(field, attribute[1]);
    else {
      this->builder.warning(this->line, "%s has no field \"%s\".", this->builder.getNodeType().c_str(), attribute[0]);
    }
  }
}

// Reads a fieldValue element. The value is an attribute, or the nodes in it.
SoX3DElementReader::Element
SoX3DElementReader::readFieldValue(const char ** attributes, std::string & field)
{
  const int line = this->line;
  const char * name = get_attribute(attributes, "name");
  const char * value = get_attribute(attributes, "value");
  const SoX3DTypeInfo::FieldInfo * info = name ? this->builder.findField(name) : NULL;
  if (!info) {
    this->builder.warning(line, "%s has no field \"%s\".", this->builder.getNodeType().c_str(), name ? name : "");
    return EMPTY;
  }
  if (value) {
    this->setField(info, value);
    return EMPTY;
  }
  if (strcmp(info->type + 2, "Node") != 0) {
    this->builder.warning(line, "The fieldValue element for \"%s\" has no value.", name);
    return EMPTY;
  }
  this->builder.beginNodes(info);
  field = name;
  return VALUE;
}

// Reads a field element in a prototype or in a node.
const SoX3DTypeInfo::FieldInfo *
SoX3DElementReader::readFieldElement(const char ** attributes, const SbBool ofnode)
{
  const int line = this->line;
  const char * name = get_attribute(attributes, "name");
  const char * type = get_attribute(attributes, "type");
  const char * accesstype = get_attribute(attributes, "accessType");
  static const char * const names[] = { "initializeOnly", "inputOnly", "outputOnly", "inputOutput" };
  static const SoX3DTypeInfo::AccessType accesses[] = {
    SoX3DTypeInfo::INITIALIZE_ONLY, SoX3DTypeInfo::INPUT_ONLY, SoX3DTypeInfo::OUTPUT_ONLY, SoX3DTypeInfo::INPUT_OUTPUT
  };
  const SoX3DTypeInfo::FieldInfo * field = NULL;
  for (int i = 0; i < 4 && name && type && accesstype; i++) {
    if (strcmp(accesstype, names[i]) != 0) continue;
    field = ofnode ? this->builder.addField(line, accesses[i], type, name) :
      this->builder.addInterfaceField(line, accesses[i], type, name);
  }
  if (!field) {
    this->builder.warning(line, "A field element must have a name, and a type and accessType which exist.");
  }
  return field;
}

// Reads the declaration of a field in a script or shader.
SoX3DElementReader::Element
SoX3DElementReader::readDeclaration(const char ** attributes, std::string & field)
{
  const std::string node = this->builder.getNodeType();
  if (node != "Script" && node != "ComposedShader" && node != "PackagedShader" && node != "ShaderProgram") {
    this->builder.warning(this->line, "%s can not have other fields.", node.c_str());
    return EMPTY;
  }
  const SoX3DTypeInfo::FieldInfo * info = this->readFieldElement(attributes, TRUE);
  if (!info || info->access == SoX3DTypeInfo::INPUT_ONLY || info->access == SoX3DTypeInfo::OUTPUT_ONLY) return EMPTY;
  if (strcmp(info->type + 2, "Node") == 0) {
    if (!*info->name) return EMPTY;
    this->builder.beginNodes(info);
    field = info->name;
    return VALUE;
  }
  if (const char * value = get_attribute(attributes, "value")) this->setField(info, value);
  return EMPTY;
}

// Reads the declaration of a field in a prototype.
SoX3DElementReader::Element
SoX3DElementReader::readInterfaceField(const char ** attributes, const SbBool usevalue)
{
  const char * text = get_attribute(attributes, "value");
  const SoX3DTypeInfo::FieldInfo * field = this->readFieldElement(attributes, FALSE);
  if (!field) return EMPTY;
  if (!usevalue || field->access == SoX3DTypeInfo::INPUT_ONLY || field->access == SoX3DTypeInfo::OUTPUT_ONLY) return EMPTY;
  if (strcmp(field->type + 2, "Node") == 0) {
    this->builder.beginDefaultNodes();
    return DEFAULT;
  }
  if (text) {
    SoX3DValueParser value(text, strlen(text), SoX3DValueParser::XML);
    if (!this->builder.readDefault(value)) {
      this->builder.warning(this->line, "%s, in the field \"%s\". It is not set.", value.getError().c_str(), field->name);
    }
  }
  return EMPTY;
}

void
SoX3DElementReader::readUrls(const char * text, std::vector<std::string> & result)
{
  SoMFString value;
  SoX3DValueParser list(text, strlen(text), SoX3DValueParser::XML);
  result.clear();
  if (!list.readField("MFString", &value, 1.0)) {
    this->builder.warning(this->line, "%s, in a URL.", list.getError().c_str());
    return;
  }
  for (int i = 0; i < value.getNum(); i++) result.push_back(value[i].getString());
}

#endif // HAVE_X3D
