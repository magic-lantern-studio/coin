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

#include "x3d/SoX3DReadersP.h"

#include <cstring>
#include <vector>

#ifdef HAVE_EXPAT
#include <expat.h>
#else // !HAVE_EXPAT
#define XML_STATIC 1
#include "../xml/expat/expat.h"
#endif // !HAVE_EXPAT

#include <Inventor/fields/SoMFString.h>

#include "coindefs.h"
#include "x3d/SoX3DSceneBuilderP.h"
#include "x3d/SoX3DValueParserP.h"

// Reads the XML encoding, see ISO/IEC 19776-1. This uses Expat and not the
// cc_xml_doc functions, as those do not tell the line of an element, and would
// have all of the file in memory once more.
class SoX3DXMLReader {
public:
  SoX3DXMLReader(SoX3DSceneBuilder & scenebuilder);
  ~SoX3DXMLReader() { XML_ParserFree(this->parser); }

  SbBool read(const std::string & text);

private:
  enum Element {
    DOCUMENT, X3D, HEAD, SCENE,
    NODE,   // a node which is ended with the element
    VALUE,  // nodes for a field of an instance
    PROTOTYPE, INTERFACE, FIELD, DEFAULT, BODY, EXTERNAL,
    IS,
    EMPTY   // everything in it is ignored
  };
  struct Open {
    Element element;
    std::string field; // containerField of a node, or the field it must have
    int line;
    SbBool hascode;    // it can have text, which is one more URL
    std::string text, url;
  };

  static void XMLCALL startCB(void * closure, const XML_Char * name, const XML_Char ** attributes) {
    static_cast<SoX3DXMLReader *>(closure)->start(name, attributes);
  }
  static void XMLCALL endCB(void * closure, const XML_Char * COIN_UNUSED_ARG(name)) {
    static_cast<SoX3DXMLReader *>(closure)->finish();
  }
  static void XMLCALL textCB(void * closure, const XML_Char * text, int length) {
    SoX3DXMLReader * thisp = static_cast<SoX3DXMLReader *>(closure);
    if (!thisp->open.empty() && thisp->open.back().hascode) thisp->open.back().text.append(text, length);
  }
  static void XMLCALL entityCB(void * closure, const XML_Char * name, int isparameter,
                               const XML_Char * value, int length, const XML_Char * base,
                               const XML_Char * systemid, const XML_Char * publicid,
                               const XML_Char * notation);

  void start(const char * name, const char ** attributes);
  void finish(void);
  Element startNode(const char * name, const char ** attributes, std::string & field);
  void readHeadElement(const char * name, const char ** attributes);
  void readRoute(const char ** attributes);
  Element readNode(const char * name, const char ** attributes, std::string & field, const SbBool instance);
  void readFields(const char ** attributes);
  Element readFieldValue(const char ** attributes, std::string & field);
  Element readInterfaceField(const char ** attributes, const SbBool value);
  Element readDeclaration(const char ** attributes, std::string & field);
  const SoX3DTypeInfo::FieldInfo * readFieldElement(const char ** attributes, const SbBool ofnode);
  void readUrls(const char * text, std::vector<std::string> & result);
  void setField(const SoX3DTypeInfo::FieldInfo * field, const char * text);
  void stop(void);
  int getLine(void) const { return int(XML_GetCurrentLineNumber(this->parser)); }

  XML_Parser parser;
  SoX3DSceneBuilder & builder;
  std::vector<Open> open;
  std::vector<std::string> urls; // of the current external prototype
  SbBool failed;
  SbBool hasscene;
};

SoX3DXMLReader::SoX3DXMLReader(SoX3DSceneBuilder & scenebuilder)
  : parser(XML_ParserCreate(NULL)), builder(scenebuilder), failed(FALSE), hasscene(FALSE)
{
  XML_SetUserData(this->parser, this);
  XML_SetElementHandler(this->parser, startCB, endCB);
  XML_SetCharacterDataHandler(this->parser, textCB);
  XML_SetEntityDeclHandler(this->parser, entityCB);
}

// Stops after an error which has been reported.
void
SoX3DXMLReader::stop(void)
{
  this->failed = TRUE;
  XML_StopParser(this->parser, XML_FALSE);
}

SbBool
SoX3DXMLReader::read(const std::string & text)
{
  const size_t BLOCKSIZE = 1 << 20; // the size is an int in Expat
  size_t pos = 0;
  do {
    const size_t length = SbMin(BLOCKSIZE, text.length() - pos);
    const SbBool last = pos + length == text.length();
    if (XML_Parse(this->parser, text.data() + pos, int(length), last) != XML_STATUS_OK) {
      if (!this->failed) {
        this->builder.error(this->getLine(), "XML error: %s.",
                            XML_ErrorString(XML_GetErrorCode(this->parser)));
      }
      return FALSE;
    }
    pos += length;
  } while (pos < text.length());
  if (!this->hasscene) this->builder.warning(0, "There is no Scene element.");
  return TRUE;
}

// Entities can be used to make a small file very large. They are not needed for
// X3D. Those which are only used in the document type are never expanded.
void XMLCALL
SoX3DXMLReader::entityCB(void * closure, const XML_Char * name, int isparameter,
                         const XML_Char * COIN_UNUSED_ARG(value), int COIN_UNUSED_ARG(length),
                         const XML_Char * COIN_UNUSED_ARG(base), const XML_Char * COIN_UNUSED_ARG(systemid),
                         const XML_Char * COIN_UNUSED_ARG(publicid), const XML_Char * COIN_UNUSED_ARG(notation))
{
  SoX3DXMLReader * thisp = static_cast<SoX3DXMLReader *>(closure);
  if (isparameter || thisp->failed) return;
  thisp->builder.error(thisp->getLine(), "The entity \"%s\" is declared, which is not supported.", name);
  thisp->stop();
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
SoX3DXMLReader::start(const char * name, const char ** attributes)
{
  if (this->failed) return;
  const int line = this->getLine();
  if (int(this->open.size()) > SoX3DDB::getLimits().depth) {
    this->builder.error(line, "Elements are nested deeper than the limit of %d.", SoX3DDB::getLimits().depth);
    this->stop();
    return;
  }

  const Element parent = this->open.empty() ? DOCUMENT : this->open.back().element;
  Open element = { EMPTY, std::string(), line, FALSE, std::string() };
  if (parent == DOCUMENT) {
    if (strcmp(name, "X3D") != 0) {
      this->builder.error(line, "This is not an X3D file, as the first element is \"%s\".", name);
      this->stop();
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
SoX3DXMLReader::finish(void)
{
  if (this->failed) return;
  const Open element = this->open.back();
  this->open.pop_back();
  if (element.hascode && element.text.find_first_not_of(" \t\r\n") != std::string::npos) {
    std::vector<std::string> list;
    this->readUrls(element.url.c_str(), list);
    list.push_back(element.text.substr(element.text.find_first_not_of(" \t\r\n")));
    this->builder.setURLs(list);
  }
  if (element.element == NODE && !this->builder.endNode(element.line, element.field)) this->stop();
  else if (element.element == PROTOTYPE) this->builder.endPrototype(element.line);
  else if (element.element == EXTERNAL) this->builder.endExternalPrototype(this->urls);
  else if (element.element == DEFAULT) this->builder.endDefaultNodes();
}

// Reads the elements in the head element.
void
SoX3DXMLReader::readHeadElement(const char * name, const char ** attributes)
{
  const int line = this->getLine();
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
SoX3DXMLReader::readRoute(const char ** attributes)
{
  static const char * const names[] = { "fromNode", "fromField", "toNode", "toField" };
  std::string values[4];
  for (int i = 0; i < 4; i++) {
    const char * value = get_attribute(attributes, names[i]);
    if (!value) {
      this->builder.warning(this->getLine(), "A ROUTE element must have the attribute \"%s\".", names[i]);
      return;
    }
    values[i] = value;
  }
  this->builder.addRoute(this->getLine(), values[0], values[1], values[2], values[3]);
}

// Reads an element of the scene. The fields are its attributes.
SoX3DXMLReader::Element
SoX3DXMLReader::startNode(const char * name, const char ** attributes, std::string & field)
{
  const int line = this->getLine();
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

SoX3DXMLReader::Element
SoX3DXMLReader::readNode(const char * name, const char ** attributes, std::string & field, const SbBool instance)
{
  const int line = this->getLine();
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
SoX3DXMLReader::setField(const SoX3DTypeInfo::FieldInfo * field, const char * text)
{
  const int line = this->getLine();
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
SoX3DXMLReader::readFields(const char ** attributes)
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
      this->builder.warning(this->getLine(), "%s has no field \"%s\".", this->builder.getNodeType().c_str(), attribute[0]);
    }
  }
}

// Reads a fieldValue element. The value is an attribute, or the nodes in it.
SoX3DXMLReader::Element
SoX3DXMLReader::readFieldValue(const char ** attributes, std::string & field)
{
  const int line = this->getLine();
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
SoX3DXMLReader::readFieldElement(const char ** attributes, const SbBool ofnode)
{
  const int line = this->getLine();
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
SoX3DXMLReader::Element
SoX3DXMLReader::readDeclaration(const char ** attributes, std::string & field)
{
  const std::string node = this->builder.getNodeType();
  if (node != "Script" && node != "ComposedShader" && node != "PackagedShader" && node != "ShaderProgram") {
    this->builder.warning(this->getLine(), "%s can not have other fields.", node.c_str());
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
SoX3DXMLReader::Element
SoX3DXMLReader::readInterfaceField(const char ** attributes, const SbBool usevalue)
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
      this->builder.warning(this->getLine(), "%s, in the field \"%s\". It is not set.", value.getError().c_str(), field->name);
    }
  }
  return EMPTY;
}

void
SoX3DXMLReader::readUrls(const char * text, std::vector<std::string> & result)
{
  SoMFString value;
  SoX3DValueParser list(text, strlen(text), SoX3DValueParser::XML);
  result.clear();
  if (!list.readField("MFString", &value, 1.0)) {
    this->builder.warning(this->getLine(), "%s, in a URL.", list.getError().c_str());
    return;
  }
  for (int i = 0; i < value.getNum(); i++) result.push_back(value[i].getString());
}

SbBool
so_x3d_read_xml(const std::string & text, SoX3DSceneBuilder & builder)
{
  builder.setEncoding("XML");
  SoX3DXMLReader reader(builder);
  return reader.read(text);
}

#endif // HAVE_X3D
