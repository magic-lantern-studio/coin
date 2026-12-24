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

#include <Inventor/fields/SoMFString.h>

#include "x3d/SoX3DSceneBuilderP.h"
#include "x3d/SoX3DValueParserP.h"

// Reads the Classic VRML encoding, see ISO/IEC 19776-2. All functions return
// FALSE after an error, which has been reported then.
class SoX3DClassicReader {
public:
  SoX3DClassicReader(const std::string & text, SoX3DSceneBuilder & scenebuilder)
    : parser(text.data(), text.length(), SoX3DValueParser::CLASSIC), builder(scenebuilder), depth(0) { }

  SbBool read(const std::string & text);

private:
  SbBool fail(void) {
    this->builder.error(this->parser.getLine(), "%s.", this->parser.getError().c_str());
    return FALSE;
  }
  SbBool readId(std::string & id) { return this->parser.readId(id) || this->fail(); }
  SbBool expect(const char c);
  SbBool readHeader(const std::string & text);
  SbBool readStatement(const std::string & keyword, SbBool & found);
  SbBool readNode(const std::string & keyword, const std::string & field);
  SbBool readBody(void);
  SbBool readNodes(const SoX3DTypeInfo::FieldInfo * field);
  SbBool readDeclaration(const SoX3DTypeInfo::AccessType access);
  SbBool readIS(std::string & name, SbBool & found);
  SbBool readPrototype(void);
  SbBool readExternalPrototype(void);
  SbBool readInterface(const SbBool values);
  SbBool readName(std::string & name);
  SbBool readRoute(void);
  SbBool skipBlock(const char first, const char last);

  SoX3DValueParser parser;
  SoX3DSceneBuilder & builder;
  int depth;
};

SbBool
SoX3DClassicReader::expect(const char c)
{
  if (this->parser.skipSpace() && this->parser.peek() == c) {
    this->parser.skip();
    return TRUE;
  }
  const char found = this->parser.peek();
  if (found) this->builder.error(this->parser.getLine(), "Expected \"%c\" instead of \"%c\".", c, found);
  else this->builder.error(this->parser.getLine(), "Expected \"%c\" instead of the end of the file.", c);
  return FALSE;
}

// Skips something in braces or brackets which is not supported.
SbBool
SoX3DClassicReader::skipBlock(const char first, const char last)
{
  const int line = this->parser.getLine();
  if (!this->expect(first)) return FALSE;
  int level = 1;
  while (level > 0) {
    if (!this->parser.skipSpace()) {
      this->builder.error(line, "There is no \"%c\" for this \"%c\".", last, first);
      return FALSE;
    }
    const char c = this->parser.peek();
    if (c == '"') {
      std::string text;
      if (!this->parser.readString(text)) return this->fail();
      continue;
    }
    if (c == first) level++;
    if (c == last) level--;
    this->parser.skip();
  }
  return TRUE;
}

// The first line, such as "#X3D V3.3 utf8".
SbBool
SoX3DClassicReader::readHeader(const std::string & text)
{
  const std::string line = text.substr(0, text.find_first_of("\r\n"));
  const size_t versionend = line.find(' ', 6);
  if (line.compare(0, 6, "#X3D V") != 0 || versionend == std::string::npos ||
      line.compare(versionend, 5, " utf8") != 0) {
    this->builder.error(1, "The first line should be \"#X3D V3.3 utf8\".");
    return FALSE;
  }
  this->builder.setVersion(1, line.substr(6, versionend - 6));
  return TRUE;
}

SbBool
SoX3DClassicReader::read(const std::string & text)
{
  if (!this->readHeader(text)) return FALSE;
  this->builder.setEncoding("VRML");

  // The statements of the header must be in this order.
  static const char * const statements[] = { "PROFILE", "COMPONENT", "UNIT", "META" };
  int position = -1;
  while (this->parser.skipSpace()) {
    const int line = this->parser.getLine();
    std::string keyword;
    if (!this->readId(keyword)) return FALSE;
    int statement = 0;
    while (statement < 4 && keyword != statements[statement]) statement++;
    if (statement < position || (statement == 0 && position == 0)) {
      this->builder.warning(line, "%s should be earlier in the file, and not more than once.", keyword.c_str());
    }
    if (position < 0 && statement > 0) this->builder.warning(line, "There is no PROFILE statement.");
    position = SbMax(position, statement);

    std::string name, value;
    if (statement == 0) {
      if (!this->readId(name)) return FALSE;
      this->builder.setProfile(line, name);
    }
    else if (statement == 1) {
      int64_t level;
      if (!this->readId(name) || !this->expect(':')) return FALSE;
      if (!this->parser.readInteger(level)) return this->fail();
      this->builder.addComponent(line, name, int(SbClamp(level, int64_t(0), int64_t(1000))));
    }
    else if (statement == 2) {
      double factor;
      if (!this->readId(name) || !this->readId(value)) return FALSE;
      if (!this->parser.readDouble(factor)) return this->fail();
      this->builder.addUnit(line, name, value, factor);
    }
    else if (statement == 3) {
      if (!this->parser.readString(name) || !this->parser.readString(value)) return this->fail();
      this->builder.addMeta(name, value);
    }
    else {
      SbBool found;
      if (!this->readStatement(keyword, found)) return FALSE;
      if (!found && !this->readNode(keyword, "")) return FALSE;
    }
  }
  if (this->parser.hasOpenComment()) {
    this->builder.error(this->parser.getLine(), "There is no \"*/#\" at the end of a comment.");
    return FALSE;
  }
  return TRUE;
}

// Statements which can also be between the fields of a node, and those which can
// be between root nodes.
SbBool
SoX3DClassicReader::readStatement(const std::string & keyword, SbBool & found)
{
  const int line = this->parser.getLine();
  std::string name;
  found = TRUE;
  if (keyword == "ROUTE") return this->readRoute();
  if (keyword == "PROTO") return this->readPrototype();
  if (keyword == "EXTERNPROTO") return this->readExternalPrototype();
  if (keyword == "IMPORT") {
    std::string inlinename;
    if (!this->readId(inlinename) || !this->expect('.') || !this->readId(name)) return FALSE;
    std::string other = name;
    if (!this->readName(other)) return FALSE;
    this->builder.addImport(line, inlinename, name, other);
    return TRUE;
  }
  if (keyword == "EXPORT") {
    if (!this->readId(name)) return FALSE;
    std::string other = name;
    if (!this->readName(other)) return FALSE;
    this->builder.addExport(line, name, other);
    return TRUE;
  }
  found = FALSE;
  return TRUE;
}

// Reads a new name after AS. It is optional in the text of the standard.
SbBool
SoX3DClassicReader::readName(std::string & name)
{
  SoX3DValueParser ahead = this->parser;
  std::string word;
  if (!ahead.readId(word) || word != "AS") return TRUE;
  this->parser = ahead;
  return this->readId(name);
}

// Reads the name of a field after IS, if that is next.
SbBool
SoX3DClassicReader::readIS(std::string & name, SbBool & found)
{
  found = FALSE;
  if (!this->parser.skipSpace() || this->parser.peek() != 'I') return TRUE;
  SoX3DValueParser ahead = this->parser;
  std::string word;
  if (!ahead.readId(word) || word != "IS") return TRUE;
  found = TRUE;
  this->parser = ahead;
  return this->readId(name);
}

SbBool
SoX3DClassicReader::readPrototype(void)
{
  const int line = this->parser.getLine();
  std::string name;
  if (++this->depth > SoX3DDB::getLimits().depth) {
    this->builder.error(line, "Prototypes are nested deeper than the limit of %d.", SoX3DDB::getLimits().depth);
    return FALSE;
  }
  if (!this->readId(name)) return FALSE;
  this->builder.beginPrototype(name);
  if (!this->readInterface(TRUE) || !this->expect('{')) return FALSE;
  this->builder.beginPrototypeBody();
  while (this->parser.skipSpace() && this->parser.peek() != '}') {
    std::string keyword;
    SbBool found;
    if (!this->readId(keyword) || !this->readStatement(keyword, found)) return FALSE;
    if (!found && !this->readNode(keyword, "")) return FALSE;
  }
  if (!this->expect('}')) return FALSE;
  this->builder.endPrototype(line);
  this->depth--;
  return TRUE;
}

SbBool
SoX3DClassicReader::readExternalPrototype(void)
{
  std::string name;
  if (!this->readId(name)) return FALSE;
  this->builder.beginPrototype(name);
  SoMFString urls;
  if (!this->readInterface(FALSE)) return FALSE;
  if (!this->parser.readField("MFString", &urls, 1.0)) return this->fail();
  std::vector<std::string> list;
  for (int i = 0; i < urls.getNum(); i++) list.push_back(urls[i].getString());
  this->builder.endExternalPrototype(list);
  return TRUE;
}

SbBool
SoX3DClassicReader::readRoute(void)
{
  const int line = this->parser.getLine();
  std::string fromnode, fromfield, to, tonode, tofield;
  if (!this->readId(fromnode) || !this->expect('.') || !this->readId(fromfield) || !this->readId(to)) return FALSE;
  if (to != "TO") {
    this->builder.error(this->parser.getLine(), "Expected \"TO\" instead of \"%s\".", to.c_str());
    return FALSE;
  }
  if (!this->readId(tonode) || !this->expect('.') || !this->readId(tofield)) return FALSE;
  this->builder.addRoute(line, fromnode, fromfield, tonode, tofield);
  return TRUE;
}

// Reads a node after its first word, which can also be DEF or USE.
SbBool
SoX3DClassicReader::readNode(const std::string & keyword, const std::string & field)
{
  const int line = this->parser.getLine();
  std::string name, type = keyword;
  if (keyword == "USE") {
    if (!this->readId(name)) return FALSE;
    this->builder.useNode(line, name, field);
    return TRUE;
  }
  if (keyword == "DEF" && (!this->readId(name) || !this->readId(type))) return FALSE;

  if (!this->builder.beginNode(line, type)) return this->skipBlock('{', '}');
  if (!name.empty()) this->builder.define(line, name);
  if (++this->depth > SoX3DDB::getLimits().depth) {
    this->builder.error(line, "Nodes are nested deeper than the limit of %d.", SoX3DDB::getLimits().depth);
    return FALSE;
  }
  if (!this->expect('{') || !this->readBody()) return FALSE;
  this->depth--;
  return this->builder.endNode(line, field);
}

static SbBool
can_have_declarations(const std::string & type)
{
  return type == "Script" || type == "ComposedShader" || type == "PackagedShader" || type == "ShaderProgram";
}

static SbBool
is_field_type(const std::string & type)
{
  static const char * const types[] = {
    "Bool", "Color", "ColorRGBA", "Double", "Float", "Image", "Int32", "Matrix3d", "Matrix3f", "Matrix4d",
    "Matrix4f", "Node", "Rotation", "String", "Time", "Vec2d", "Vec2f", "Vec3d", "Vec3f", "Vec4d", "Vec4f"
  };
  if (type.compare(0, 2, "SF") != 0 && type.compare(0, 2, "MF") != 0) return FALSE;
  for (size_t i = 0; i < sizeof(types) / sizeof(types[0]); i++) {
    if (type.compare(2, std::string::npos, types[i]) == 0) return TRUE;
  }
  return FALSE;
}

// The access types also have the names from VRML97.
static SbBool
get_access(const std::string & name, SoX3DTypeInfo::AccessType & access)
{
  if (name == "inputOnly" || name == "eventIn") access = SoX3DTypeInfo::INPUT_ONLY;
  else if (name == "outputOnly" || name == "eventOut") access = SoX3DTypeInfo::OUTPUT_ONLY;
  else if (name == "inputOutput" || name == "exposedField") access = SoX3DTypeInfo::INPUT_OUTPUT;
  else if (name == "initializeOnly" || name == "field") access = SoX3DTypeInfo::INITIALIZE_ONLY;
  else return FALSE;
  return TRUE;
}

// Reads the fields of a prototype, which have values if it is not in another file.
SbBool
SoX3DClassicReader::readInterface(const SbBool values)
{
  if (!this->expect('[')) return FALSE;
  while (this->parser.skipSpace() && this->parser.peek() != ']') {
    const int line = this->parser.getLine();
    std::string word, type, name;
    SoX3DTypeInfo::AccessType access;
    if (!this->readId(word)) return FALSE;
    if (!get_access(word, access)) {
      this->builder.error(line, "Expected the access type of a field instead of \"%s\".", word.c_str());
      return FALSE;
    }
    if (!this->readId(type)) return FALSE;
    const SbBool known = is_field_type(type);
    if (known && !this->readId(name)) return FALSE;
    const SoX3DTypeInfo::FieldInfo * field = known ? this->builder.addInterfaceField(line, access, type, name) : NULL;
    if (!field) {
      this->builder.error(line, "\"%s\" is not a type of field.", type.c_str());
      return FALSE;
    }
    if (!values || access == SoX3DTypeInfo::INPUT_ONLY || access == SoX3DTypeInfo::OUTPUT_ONLY) continue;
    if (type.compare(2, std::string::npos, "Node") == 0) {
      this->builder.beginDefaultNodes();
      if (!this->readNodes(field)) return FALSE;
      this->builder.endDefaultNodes();
    }
    else if (!this->builder.readDefault(this->parser)) return this->fail();
  }
  return this->expect(']');
}

// Reads the declaration of a field in a script or shader.
SbBool
SoX3DClassicReader::readDeclaration(const SoX3DTypeInfo::AccessType access)
{
  std::string type, name;
  if (!this->readId(type)) return FALSE;
  if (!is_field_type(type)) {
    this->builder.error(this->parser.getLine(), "\"%s\" is not a type of field.", type.c_str());
    return FALSE;
  }
  const int line = this->parser.getLine();
  if (!this->readId(name)) return FALSE;
  const SoX3DTypeInfo::FieldInfo * field = this->builder.addField(line, access, type, name);
  if (!field) {
    this->builder.error(line, "\"%s\" is not a type of field.", type.c_str());
    return FALSE;
  }
  SbBool found;
  std::string prototypefield;
  if (!this->readIS(prototypefield, found)) return FALSE;
  if (found) {
    if (*field->name) this->builder.addIS(line, name, prototypefield);
    return TRUE;
  }
  if (access == SoX3DTypeInfo::INPUT_ONLY || access == SoX3DTypeInfo::OUTPUT_ONLY) return TRUE;
  if (type.compare(2, std::string::npos, "Node") == 0) {
    this->builder.beginNodes(field);
    return this->readNodes(field);
  }
  return this->builder.readField(this->parser, field) || this->fail();
}

// Reads the fields of the current node and the brace after them.
SbBool
SoX3DClassicReader::readBody(void)
{
  while (this->parser.skipSpace() && this->parser.peek() != '}') {
    const int line = this->parser.getLine();
    std::string name;
    if (!this->readId(name)) return FALSE;
    SbBool found;
    if (!this->readStatement(name, found)) return FALSE;
    if (found) continue;

    std::string prototypefield;
    if (!this->readIS(prototypefield, found)) return FALSE;
    if (found) {
      this->builder.addIS(line, name, prototypefield);
      continue;
    }
    const std::string type = this->builder.getNodeType();
    const SoX3DTypeInfo::FieldInfo * field = this->builder.findField(name);
    SoX3DTypeInfo::AccessType access;
    if (!field && can_have_declarations(type) && get_access(name, access)) {
      if (!this->readDeclaration(access)) return FALSE;
      continue;
    }
    if (!field) {
      this->builder.error(line, "%s has no field \"%s\".", type.c_str(), name.c_str());
      return FALSE;
    }
    if (field->access == SoX3DTypeInfo::INPUT_ONLY || field->access == SoX3DTypeInfo::OUTPUT_ONLY) {
      this->builder.error(line, "The field \"%s\" of %s is for events, and can not have a value.",
                          name.c_str(), type.c_str());
      return FALSE;
    }
    if (strcmp(field->type + 2, "Node") == 0) {
      this->builder.beginNodes(field);
      if (!this->readNodes(field)) return FALSE;
    }
    else if (!this->builder.readField(this->parser, field)) {
      this->builder.error(this->parser.getLine(), "%s, in the field \"%s\" of %s.",
                          this->parser.getError().c_str(), field->name, type.c_str());
      return FALSE;
    }
  }
  return this->expect('}');
}

// Reads the value of a field which has nodes.
SbBool
SoX3DClassicReader::readNodes(const SoX3DTypeInfo::FieldInfo * field)
{
  std::string keyword;
  (void) this->parser.skipSpace();
  if (field->type[0] == 'M' && this->parser.peek() == '[') {
    this->parser.skip();
    while (this->parser.skipSpace() && this->parser.peek() != ']') {
      // Statements are not in the grammar here, but there are files which have them.
      SbBool found;
      if (!this->readId(keyword) || !this->readStatement(keyword, found)) return FALSE;
      if (!found && !this->readNode(keyword, field->name)) return FALSE;
    }
    return this->expect(']');
  }
  if (!this->readId(keyword)) return FALSE;
  return keyword == "NULL" || this->readNode(keyword, field->name);
}

SbBool
so_x3d_read_classic(const std::string & text, SoX3DSceneBuilder & builder)
{
  SoX3DClassicReader reader(text, builder);
  return reader.read(text);
}

#endif // HAVE_X3D
