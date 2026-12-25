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

#include "x3d/SoX3DEncoderP.h"

#include "x3d/SoX3DFieldValueP.h"

// Writes the Classic VRML encoding, see ISO/IEC 19776-2.
class SoX3DClassicEncoder : public SoX3DEncoder {
public:
  SoX3DClassicEncoder(SoX3DSink & output) : sink(output), level(0), column(0), sameline(FALSE), external(FALSE) { }

  void begin(const Header & header) override;
  void end(void) override { this->put("\n"); }
  void beginPrototype(const std::string & name) override;
  void beginBody(void) override;
  void endPrototype(void) override;
  void beginExternalPrototype(const std::string & name, const std::vector<std::string> & urls) override;
  void endExternalPrototype(void) override;
  void beginNode(const Node & node) override;
  void value(const std::string & field, const SoX3DFieldValue & value) override;
  void declare(const Declaration & field, const SoX3DFieldValue * value, const std::string & prototypefield) override;
  void beginDeclaredNodes(const Declaration & field) override;
  void connect(const std::vector<Connection> & connections) override;
  void beginNodes(const std::string & field, const SbBool multiple) override;
  void endNodes(void) override;
  void endNode(void) override;
  void useNode(const Node & node) override;
  void import(const std::string & inlinename, const std::string & exported, const std::string & name) override;
  void route(const std::string & fromnode, const std::string & fromfield,
             const std::string & tonode, const std::string & tofield) override;
  void exportNode(const std::string & name, const std::string & exported) override;

private:
  // Something with other lines in it.
  struct Block {
    SbBool brackets; // whether endNodes() has to write one
    SbBool empty;
    SbBool nodes;
  };

  void put(const std::string & text);
  void newLine(void);
  void startLine(void);
  void open(const char * bracket, const SbBool nodes);
  void close(const char * bracket);
  void startNodes(const SbBool multiple);
  void put(const SoX3DFieldValue & value);
  void put(const Declaration & field);
  static std::string getEmptyValue(const std::string & type);

  SoX3DSink & sink;
  int level;
  size_t column;
  SbBool sameline; // the node is after the name of the field
  std::vector<Block> blocks;
  std::vector<std::string> urls;
  SbBool external; // it is the interface of an external prototype
};

void
SoX3DClassicEncoder::put(const std::string & text)
{
  this->sink.write(text);
  const size_t last = text.rfind('\n');
  this->column = last == std::string::npos ? this->column + text.length() : text.length() - last - 1;
}

void
SoX3DClassicEncoder::newLine(void)
{
  this->put("\n" + std::string(this->level * 2, ' '));
}

void
SoX3DClassicEncoder::startLine(void)
{
  if (!this->blocks.empty()) this->blocks.back().empty = FALSE;
  if (this->sameline) this->sameline = FALSE;
  else this->newLine();
}

void
SoX3DClassicEncoder::open(const char * bracket, const SbBool nodes)
{
  this->put(bracket);
  const Block block = { TRUE, TRUE, nodes };
  this->blocks.push_back(block);
  this->level++;
}

void
SoX3DClassicEncoder::close(const char * bracket)
{
  const SbBool empty = this->blocks.back().empty;
  this->blocks.pop_back();
  this->level--;
  if (empty) this->put(" ");
  else this->newLine();
  this->put(bracket);
}

void
SoX3DClassicEncoder::begin(const Header & header)
{
  this->put("#X3D V" + header.version + " utf8\n");
  this->put("PROFILE " + header.profile);
  for (size_t i = 0; i < header.components.size(); i++) {
    this->put("\nCOMPONENT " + header.components[i].first + ":" + std::to_string(header.components[i].second));
  }
  for (size_t i = 0; i < header.units.size(); i++) {
    const Unit & unit = header.units[i];
    this->put("\nUNIT " + unit.category + " " + unit.name + " " + SoX3DFieldValue::toText(unit.factor, FALSE));
  }
  for (size_t i = 0; i < header.meta.size(); i++) {
    this->put("\nMETA " + SoX3DFieldValue::quote(header.meta[i].first) + " " +
              SoX3DFieldValue::quote(header.meta[i].second));
  }
  this->put("\n");
}

void
SoX3DClassicEncoder::beginPrototype(const std::string & name)
{
  this->startLine();
  this->put("PROTO " + name + " ");
  this->open("[", FALSE);
}

void
SoX3DClassicEncoder::beginBody(void)
{
  this->close("]");
  this->newLine();
  this->open("{", FALSE);
}

void
SoX3DClassicEncoder::endPrototype(void)
{
  this->close("}");
}

void
SoX3DClassicEncoder::beginExternalPrototype(const std::string & name, const std::vector<std::string> & files)
{
  this->startLine();
  this->put("EXTERNPROTO " + name + " ");
  this->open("[", FALSE);
  this->urls = files;
  this->external = TRUE;
}

void
SoX3DClassicEncoder::endExternalPrototype(void)
{
  this->close("] ");
  this->external = FALSE;
  this->put(SoX3DFieldValue(this->urls));
}

void
SoX3DClassicEncoder::beginNode(const Node & node)
{
  this->startLine();
  if (!node.name.empty()) this->put("DEF " + node.name + " ");
  this->put(node.type + " ");
  this->open("{", FALSE);
}

void
SoX3DClassicEncoder::endNode(void)
{
  this->close("}");
}

void
SoX3DClassicEncoder::useNode(const Node & node)
{
  this->startLine();
  this->put("USE " + node.name);
}

void
SoX3DClassicEncoder::put(const SoX3DFieldValue & value)
{
  const size_t MAXCOLUMN = 78;
  const size_t size = value.getSize();
  if (value.multiple) this->put("[");
  this->level++;
  for (size_t i = 0; i < size; ) {
    std::string text;
    if (value.type == SoX3DFieldValue::STRINGS) text = SoX3DFieldValue::quote(value.strings[i++]);
    else if (value.type == SoX3DFieldValue::BOOLEANS) text = value.numbers[i++] ? "TRUE" : "FALSE";
    else {
      // An image can be on several lines, and other values are not.
      const size_t width = value.image ? 1 : value.width;
      for (const size_t last = i + width; i < last; i++) {
        if (!text.empty()) text += ' ';
        text += value.getNumber(i);
      }
      if (width > 1 && i < size) text += ',';
    }
    if (this->column + text.length() + 1 > MAXCOLUMN && size > value.width) this->newLine();
    else this->put(" ");
    this->put(text);
  }
  this->level--;
  if (value.multiple) this->put(" ]");
}

void
SoX3DClassicEncoder::value(const std::string & field, const SoX3DFieldValue & value)
{
  this->startLine();
  this->put(getValidName(field));
  if (value.multiple) this->put(" ");
  this->put(value);
}

void
SoX3DClassicEncoder::put(const Declaration & field)
{
  this->startLine();
  this->put(std::string(getAccess(field.access)) + " " + field.type + " " + getValidName(field.name));
}

void
SoX3DClassicEncoder::declare(const Declaration & field, const SoX3DFieldValue * value, const std::string & prototypefield)
{
  this->put(field);
  if (!prototypefield.empty()) this->put(" IS " + getValidName(prototypefield));
  else if (value) {
    if (value->multiple) this->put(" ");
    this->put(*value);
  }
  else if (!this->external && field.access != SoX3DTypeInfo::INPUT_ONLY && field.access != SoX3DTypeInfo::OUTPUT_ONLY) {
    this->put(" " + getEmptyValue(field.type));
  }
}

// Fields must have a value in this encoding, but not in the others.
std::string
SoX3DClassicEncoder::getEmptyValue(const std::string & type)
{
  if (type[0] == 'M') return "[ ]";
  const std::string name = type.substr(2);
  if (name == "Bool") return "FALSE";
  if (name == "String") return "\"\"";
  if (name == "Node") return "NULL";
  if (name == "Rotation") return "0 0 1 0";
  int num = 1;
  if (name == "Color" || name == "Image") num = 3;
  else if (name == "ColorRGBA") num = 4;
  else if (name.compare(0, 3, "Vec") == 0) num = name[3] - '0';
  else if (name.compare(0, 6, "Matrix") == 0) num = (name[6] - '0') * (name[6] - '0');
  std::string result = "0";
  for (int i = 1; i < num; i++) result += " 0";
  return result;
}

void
SoX3DClassicEncoder::startNodes(const SbBool multiple)
{
  this->put(" ");
  if (multiple) this->open("[", TRUE);
  else {
    const Block block = { FALSE, TRUE, TRUE };
    this->blocks.push_back(block);
    this->sameline = TRUE;
  }
}

void
SoX3DClassicEncoder::beginDeclaredNodes(const Declaration & field)
{
  this->put(field);
  this->startNodes(field.type[0] == 'M');
}

void
SoX3DClassicEncoder::beginNodes(const std::string & field, const SbBool multiple)
{
  this->startLine();
  this->put(getValidName(field));
  this->startNodes(multiple);
}

void
SoX3DClassicEncoder::endNodes(void)
{
  if (this->blocks.back().brackets) {
    this->close("]");
    return;
  }
  if (this->blocks.back().empty) this->put("NULL");
  this->blocks.pop_back();
  this->sameline = FALSE;
}

void
SoX3DClassicEncoder::connect(const std::vector<Connection> & connections)
{
  for (size_t i = 0; i < connections.size(); i++) {
    if (connections[i].declared) continue;
    this->startLine();
    this->put(getValidName(connections[i].field) + " IS " + getValidName(connections[i].prototypefield));
  }
}

void
SoX3DClassicEncoder::import(const std::string & inlinename, const std::string & exported, const std::string & name)
{
  this->startLine();
  this->put("IMPORT " + inlinename + "." + exported + " AS " + name);
}

void
SoX3DClassicEncoder::route(const std::string & fromnode, const std::string & fromfield,
                           const std::string & tonode, const std::string & tofield)
{
  this->startLine();
  this->put("ROUTE " + fromnode + "." + getValidName(fromfield) + " TO " + tonode + "." + getValidName(tofield));
}

void
SoX3DClassicEncoder::exportNode(const std::string & name, const std::string & exported)
{
  this->startLine();
  this->put("EXPORT " + name + " AS " + exported);
}

std::unique_ptr<SoX3DEncoder>
so_x3d_create_classic_encoder(SoX3DSink & sink)
{
  return std::unique_ptr<SoX3DEncoder>(new SoX3DClassicEncoder(sink));
}

#endif // HAVE_X3D
