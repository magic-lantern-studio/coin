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
    EMPTY   // everything in it is ignored
  };
  struct Open {
    Element element;
    std::string field; // containerField of a node
    int line;
  };

  static void XMLCALL startCB(void * closure, const XML_Char * name, const XML_Char ** attributes) {
    static_cast<SoX3DXMLReader *>(closure)->start(name, attributes);
  }
  static void XMLCALL endCB(void * closure, const XML_Char * COIN_UNUSED_ARG(name)) {
    static_cast<SoX3DXMLReader *>(closure)->finish();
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
  void stop(void);
  int getLine(void) const { return int(XML_GetCurrentLineNumber(this->parser)); }

  XML_Parser parser;
  SoX3DSceneBuilder & builder;
  std::vector<Open> open;
  SbBool failed;
  SbBool hasscene;
};

SoX3DXMLReader::SoX3DXMLReader(SoX3DSceneBuilder & scenebuilder)
  : parser(XML_ParserCreate(NULL)), builder(scenebuilder), failed(FALSE), hasscene(FALSE)
{
  XML_SetUserData(this->parser, this);
  XML_SetElementHandler(this->parser, startCB, endCB);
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
  Open element = { EMPTY, std::string(), line };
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
  else if (parent == SCENE || parent == NODE) {
    element.element = this->startNode(name, attributes, element.field);
  }
  this->open.push_back(element);
}

void
SoX3DXMLReader::finish(void)
{
  if (this->failed) return;
  const Open element = this->open.back();
  this->open.pop_back();
  if (element.element == NODE && !this->builder.endNode(element.line, element.field)) this->stop();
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
  static const char * const statements[] = {
    "ProtoDeclare", "ExternProtoDeclare", "ProtoInstance", "IMPORT", "EXPORT"
  };
  for (size_t i = 0; i < sizeof(statements) / sizeof(statements[0]); i++) {
    if (strcmp(name, statements[i]) == 0) {
      this->builder.unsupported(line, std::string("The element ") + name + " is");
      return EMPTY;
    }
  }
  // Those are parts of scripts, shaders and prototypes, which are not supported.
  if (strcmp(name, "field") == 0 || strcmp(name, "fieldValue") == 0 || strcmp(name, "IS") == 0) return EMPTY;

  const char * container = get_attribute(attributes, "containerField");
  if (container) field = container;
  const char * use = get_attribute(attributes, "USE");
  if (use) {
    this->builder.useNode(line, use, field);
    return EMPTY;
  }
  if (!this->builder.beginNode(line, name)) return EMPTY;
  const char * def = get_attribute(attributes, "DEF");
  if (def && *def) this->builder.define(line, def);

  const SoX3DTypeInfo::NodeInfo * info = this->builder.getNodeInfo();
  for (const char ** attribute = attributes; *attribute; attribute += 2) {
    static const char * const others[] = { "DEF", "USE", "containerField", "class", "id", "style" };
    SbBool other = strchr(attribute[0], ':') != NULL || strcmp(attribute[0], "xmlns") == 0;
    const SoX3DTypeInfo::FieldInfo * fieldinfo = info->findField(attribute[0]);
    for (size_t i = 0; i < sizeof(others) / sizeof(others[0]) && !fieldinfo; i++) {
      if (strcmp(attribute[0], others[i]) == 0) other = TRUE;
    }
    if (other) continue;
    if (!fieldinfo) {
      this->builder.warning(line, "%s has no field \"%s\".", name, attribute[0]);
      continue;
    }
    if (fieldinfo->access == SoX3DTypeInfo::INPUT_ONLY || fieldinfo->access == SoX3DTypeInfo::OUTPUT_ONLY) {
      this->builder.warning(line, "The field \"%s\" of %s is for events, and can not have a value.",
                            attribute[0], name);
      continue;
    }
    if (strcmp(fieldinfo->type + 2, "Node") == 0) {
      this->builder.warning(line, "The nodes for the field \"%s\" of %s must be elements in it.",
                            attribute[0], name);
      continue;
    }
    SoX3DValueParser value(attribute[1], strlen(attribute[1]), SoX3DValueParser::XML);
    if (!this->builder.readField(value, fieldinfo)) {
      this->builder.warning(line, "%s, in the field \"%s\" of %s. It is not set.",
                            value.getError().c_str(), attribute[0], name);
    }
    else if (value.skipSpace()) {
      this->builder.warning(line, "There is something after the value of the field \"%s\" of %s.",
                            attribute[0], name);
    }
  }
  return NODE;
}

SbBool
so_x3d_read_xml(const std::string & text, SoX3DSceneBuilder & builder)
{
  SoX3DXMLReader reader(builder);
  return reader.read(text);
}

#endif // HAVE_X3D
