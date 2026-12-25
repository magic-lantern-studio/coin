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

#include <cstdint>
#include <cstring>
#include <vector>

#include <Inventor/X3Dnodes/SoX3DDB.h>

#include "x3d/SoX3DElementReaderP.h"
#include "x3d/SoX3DFastInfosetP.h"
#include "x3d/SoX3DFieldValueP.h"
#include "x3d/SoX3DSceneBuilderP.h"

namespace {
// Stops reading, with the reason. It does not leave this file.
struct Failure {
  Failure(const std::string & text) : message(text) { }
  std::string message;
};
}

// Reads the binary encoding, see ISO/IEC 19776-3 and ITU-T Rec. X.891. The numbers
// of the clauses are those of X.891.
class SoX3DBinaryReader {
public:
  SoX3DBinaryReader(const std::string & bytes, SoX3DSceneBuilder & scenebuilder);
  SbBool read(void);

private:
  typedef std::vector<std::string> Table;
  typedef std::pair<std::string, std::string> Attribute;

  unsigned char getByte(void);
  std::string getBytes(const size_t length);
  size_t getSize(const int numbytes);
  // The number tells at which bit of the first byte it starts.
  std::string readString2(const unsigned char first);
  std::string readString5(const unsigned char first);
  std::string readString7(const unsigned char first);
  size_t readIndex2(const unsigned char first);
  size_t readIndex3(const unsigned char first);
  size_t readIndex4(const unsigned char first);
  size_t readCount(void);

  void skipDeclaration(void);
  void readStart(void);
  void readVocabulary(void);
  void readNames(Table & table);
  void readTexts(Table & table);
  void readSurrogates(Table & table);
  void readContent(void);
  void readElement(const unsigned char first);
  void readDocumentType(void);
  std::string readIdentifier(Table & table);
  std::string readName(const unsigned char first, Table & table);
  std::string readText1(Table & table);
  std::string readText3(const unsigned char first, Table & table);
  std::string getText(const int format, const int index, const std::string & bytes);
  std::string getRestricted(const int index, const std::string & bytes) const;
  std::string getAttributeName(const size_t index);
  const std::string & get(const Table & table, const size_t index);
  void add(Table & table, const std::string & text) const;
  const std::string & count(const std::string & text);
  void findNumbering(void);
  void finish(void);

  const std::string & bytes;
  SoX3DSceneBuilder & builder;
  SoX3DElementReader elements;
  size_t pos;
  size_t total; // how much text there was, as an index makes it again
  int depth;

  struct Names {
    SoX3DFastInfoset::Vocabulary vocabulary;
    Table prefixes, namespaces, localnames;
  };
  Names names;
  Table alphabets, othernames, uris, chunks, otherstrings;

  SbBool old;           // the vocabulary is the one of version 3.2
  size_t numattributes; // in the vocabulary, if the file has the numbering of Xj3D
};

SoX3DBinaryReader::SoX3DBinaryReader(const std::string & file, SoX3DSceneBuilder & scenebuilder)
  : bytes(file), builder(scenebuilder), elements(scenebuilder), pos(0), total(0), depth(0),
    old(FALSE), numattributes(0)
{
  this->names.prefixes.push_back("xml");
  this->names.namespaces.push_back("http://www.w3.org/XML/1998/namespace");
}

SbBool
SoX3DBinaryReader::read(void)
{
  try {
    this->skipDeclaration();
    this->readStart();
    this->readContent();
  }
  catch (const Failure & failure) {
    this->builder.error(0, "%s, at byte %.0f.", failure.message.c_str(), double(this->pos));
    return FALSE;
  }
  if (this->elements.hasFailed()) return FALSE;
  this->elements.end();
  return TRUE;
}

unsigned char
SoX3DBinaryReader::getByte(void)
{
  if (this->pos >= this->bytes.length()) throw Failure("The end of the file is missing");
  return static_cast<unsigned char>(this->bytes[this->pos++]);
}

std::string
SoX3DBinaryReader::getBytes(const size_t length)
{
  if (length > this->bytes.length() - this->pos) throw Failure("The end of the file is missing");
  this->pos += length;
  return this->bytes.substr(this->pos - length, length);
}

size_t
SoX3DBinaryReader::getSize(const int numbytes)
{
  uint64_t value = 0;
  for (int i = 0; i < numbytes; i++) value = value << 8 | this->getByte();
  // There can not be so much in the file.
  return size_t(SbMin(value, uint64_t(this->bytes.length())));
}

// Strings of bytes, C.22.
std::string
SoX3DBinaryReader::readString2(const unsigned char first)
{
  if (!(first & 0x40)) return this->getBytes((first & 0x3f) + 1);
  return this->getBytes(first & 0x20 ? this->getSize(4) + 321 : this->getSize(1) + 65);
}

// C.23
std::string
SoX3DBinaryReader::readString5(const unsigned char first)
{
  if (!(first & 0x08)) return this->getBytes((first & 0x07) + 1);
  return this->getBytes(first & 0x04 ? this->getSize(4) + 265 : this->getSize(1) + 9);
}

// C.24
std::string
SoX3DBinaryReader::readString7(const unsigned char first)
{
  if (!(first & 0x02)) return this->getBytes((first & 0x01) + 1);
  return this->getBytes(first & 0x01 ? this->getSize(4) + 259 : this->getSize(1) + 3);
}

// Indices of tables, which start with 1, C.25.
size_t
SoX3DBinaryReader::readIndex2(const unsigned char first)
{
  if (!(first & 0x40)) return (first & 0x3f) + 1;
  size_t value = first & (first & 0x20 ? 0x0f : 0x1f);
  value = value << 8 | this->getByte();
  return first & 0x20 ? (value << 8 | this->getByte()) + 8257 : value + 65;
}

// C.27
size_t
SoX3DBinaryReader::readIndex3(const unsigned char first)
{
  if (!(first & 0x20)) return (first & 0x1f) + 1;
  size_t value = first & 0x07;
  if (first & 0x10) value = this->getByte() & 0x0f;
  value = value << 8 | this->getByte();
  if (!(first & 0x18)) return value + 33;
  return (value << 8 | this->getByte()) + (first & 0x10 ? 526369 : 2081);
}

// C.28
size_t
SoX3DBinaryReader::readIndex4(const unsigned char first)
{
  if (!(first & 0x10)) return (first & 0x0f) + 1;
  size_t value = first & 0x03;
  if (first & 0x08) value = this->getByte() & 0x0f;
  value = value << 8 | this->getByte();
  if (!(first & 0x0c)) return value + 17;
  return (value << 8 | this->getByte()) + (first & 0x08 ? 263185 : 1041);
}

// How many items there are, C.21.
size_t
SoX3DBinaryReader::readCount(void)
{
  const unsigned char first = this->getByte();
  if (!(first & 0x80)) return first + 1;
  const size_t value = size_t(first & 0x0f) << 8 | this->getByte();
  return (value << 8 | this->getByte()) + 129;
}

const std::string &
SoX3DBinaryReader::get(const Table & table, const size_t index)
{
  if (index > table.size()) throw Failure("An index is not in its table");
  return this->count(table[index - 1]);
}

// A small file can use a long text many times.
const std::string &
SoX3DBinaryReader::count(const std::string & text)
{
  this->total += text.length();
  if (this->total > SoX3DDB::getLimits().bytes) {
    throw Failure("The contents are larger than the limit for the size of files");
  }
  return text;
}

void
SoX3DBinaryReader::add(Table & table, const std::string & text) const
{
  if (table.size() < SoX3DFastInfoset::MAX_TABLE_SIZE) table.push_back(text);
}

// There can be an XML declaration first, 12.3.
void
SoX3DBinaryReader::skipDeclaration(void)
{
  if (this->bytes.compare(0, 5, "<?xml") == 0) {
    const size_t end = this->bytes.find("?>");
    if (end == std::string::npos) throw Failure("The XML declaration has no end");
    this->pos = end + 2;
  }
  if (this->bytes.compare(this->pos, 4, std::string(SoX3DFastInfoset::MAGIC, 4)) != 0) {
    throw Failure("This is not a Fast Infoset file of version 1");
  }
  this->pos += 4;
}

// C.2
void
SoX3DBinaryReader::readStart(void)
{
  const unsigned char flags = this->getByte();
  if (flags & 0x40) throw Failure("The file has additional data, which is not supported");
  if (flags & 0x20) this->readVocabulary();
  if (flags & 0x18) throw Failure("The file has notations or entities, which are not supported");
  if (flags & 0x04) (void) this->readString2(this->getByte());
  if (flags & 0x02) (void) this->getByte();
  if (flags & 0x01) (void) this->readText1(this->otherstrings);
}

// C.2.5
void
SoX3DBinaryReader::readVocabulary(void)
{
  const size_t first = this->getByte();
  const size_t flags = first << 8 | this->getByte();
  if (flags & 0x1000) {
    const std::string uri = this->readString2(this->getByte());
    if (!SoX3DFastInfoset::getVocabulary(uri, this->names.vocabulary, this->old)) {
      throw Failure("The vocabulary \"" + SoX3DFieldValue::clean(uri, [](const std::string &) { }) +
                    "\" is not known");
    }
  }
  Table * const tables[] = {
    &this->alphabets, &this->names.vocabulary.algorithms, &this->names.prefixes, &this->names.namespaces,
    &this->names.localnames, &this->othernames, &this->uris
  };
  for (int i = 0; i < 7; i++) {
    if (flags & (0x800 >> i)) this->readNames(*tables[i]);
  }
  if (flags & 0x10) this->readTexts(this->names.vocabulary.values);
  if (flags & 0x08) this->readTexts(this->chunks);
  if (flags & 0x04) this->readTexts(this->otherstrings);
  if (flags & 0x02) this->readSurrogates(this->names.vocabulary.elements);
  if (flags & 0x01) this->readSurrogates(this->names.vocabulary.attributes);
}

void
SoX3DBinaryReader::readNames(Table & table)
{
  for (size_t i = this->readCount(); i > 0; i--) this->add(table, this->readString2(this->getByte()));
}

void
SoX3DBinaryReader::readTexts(Table & table)
{
  for (size_t i = this->readCount(); i > 0; i--) {
    const unsigned char first = this->getByte();
    this->pos--;
    // The bits which are not used here are for an index and for adding it.
    if (first & 0xc0) throw Failure("The vocabulary is not valid");
    this->add(table, this->readText1(table));
  }
}

// Names which are made of others, C.16.
void
SoX3DBinaryReader::readSurrogates(Table & table)
{
  for (size_t i = this->readCount(); i > 0; i--) {
    const unsigned char flags = this->getByte();
    std::string name;
    if (flags & 0x02) name = this->get(this->names.prefixes, this->readIndex2(this->getByte())) + ":";
    if (flags & 0x01) (void) this->get(this->names.namespaces, this->readIndex2(this->getByte()));
    this->add(table, name + this->get(this->names.localnames, this->readIndex2(this->getByte())));
  }
}

// Reads what is in the document and in all elements.
void
SoX3DBinaryReader::readContent(void)
{
  while (!this->elements.hasFailed()) {
    const unsigned char first = this->getByte();
    if (!(first & 0x80)) this->readElement(first);
    else if ((first & 0xc0) == 0x80) {
      const std::string text = this->readText3(first, this->chunks);
      this->elements.text(text.data(), text.length());
    }
    else if (first == 0xe1) { // a processing instruction
      (void) this->readIdentifier(this->othernames);
      (void) this->readText1(this->otherstrings);
    }
    else if (first == 0xe2) (void) this->readText1(this->otherstrings); // a comment
    else if ((first & 0xfc) == 0xc4 && this->depth == 0) {
      if (first & 0x02) (void) this->readIdentifier(this->uris);
      if (first & 0x01) (void) this->readIdentifier(this->uris);
      this->readDocumentType();
    }
    else if ((first & 0xfc) == 0xc8) throw Failure("The file has an entity, which is not supported");
    else if (first == 0xf0 || first == 0xff) {
      // The end of one or two.
      for (int i = first == 0xff ? 2 : 1; i > 0; i--) {
        if (this->depth == 0) return;
        this->finish();
      }
    }
    else throw Failure("The file is not a valid Fast Infoset file");
  }
}

// The rest of a document type declaration, C.9.
void
SoX3DBinaryReader::readDocumentType(void)
{
  unsigned char first = this->getByte();
  while (first == 0xe1) {
    (void) this->readIdentifier(this->othernames);
    (void) this->readText1(this->otherstrings);
    first = this->getByte();
  }
  if (first != 0xf0) throw Failure("The document type is not valid");
}

void
SoX3DBinaryReader::finish(void)
{
  this->depth--;
  this->elements.finish(0);
}

// C.3
void
SoX3DBinaryReader::readElement(const unsigned char start)
{
  unsigned char first = start;
  const SbBool hasattributes = (first & 0x40) != 0;
  if ((first & 0x3f) == 0x38) {
    unsigned char name = this->getByte();
    for (; (name & 0xfc) == 0xcc; name = this->getByte()) {
      if (name & 0x02) (void) this->readIdentifier(this->names.prefixes);
      if (name & 0x01) (void) this->readIdentifier(this->names.namespaces);
    }
    if (name != 0xf0) throw Failure("The namespaces of an element are not valid");
    first = this->getByte();
  }
  const std::string name = (first & 0x3c) == 0x3c ? this->readName(first, this->names.vocabulary.elements) :
    this->get(this->names.vocabulary.elements, this->readIndex3(first));

  if (this->depth == 0 && this->old && hasattributes) this->findNumbering();
  std::vector<Attribute> attributes;
  unsigned char next = 0xf0;
  if (hasattributes) {
    for (next = this->getByte(); !(next & 0x80); next = this->getByte()) {
      Attribute attribute;
      attribute.first = (next & 0x78) == 0x78 ? this->readName(next, this->names.vocabulary.attributes) :
        this->getAttributeName(this->readIndex2(next));
      attribute.second = this->readText1(this->names.vocabulary.values);
      attributes.push_back(attribute);
    }
    if (next != 0xf0 && next != 0xff) throw Failure("The attributes of an element are not valid");
  }

  std::vector<const char *> pointers;
  for (size_t i = 0; i < attributes.size(); i++) {
    pointers.push_back(attributes[i].first.c_str());
    pointers.push_back(attributes[i].second.c_str());
  }
  pointers.push_back(NULL);
  this->depth++;
  this->elements.start(0, name.c_str(), &pointers[0]);
  if (next == 0xff) this->finish();
}

// Files made by Xj3D, which are those in the archives of the Web3D Consortium, have
// one more attribute than there is in the standard. The first element shows if a
// file is one of them, as it must have a version.
void
SoX3DBinaryReader::findNumbering(void)
{
  static const size_t INDEX = 53;
  const size_t start = this->pos, num = this->total;
  const Names saved = this->names;
  int points[2] = { 0, 0 };
  for (int i = 0; i < 2; i++) {
    Table & attributes = this->names.vocabulary.attributes;
    if (i == 1) attributes.insert(attributes.begin() + INDEX, "bboxDisplay");
    for (unsigned char next = this->getByte(); !(next & 0x80); next = this->getByte()) {
      if ((next & 0x78) == 0x78) (void) this->readName(next, attributes);
      else {
        const size_t index = this->readIndex2(next);
        const std::string name = index <= attributes.size() ? attributes[index - 1] : std::string();
        if (name == "version" || name == "profile") points[i]++;
      }
      (void) this->readText1(this->names.vocabulary.values);
    }
    // What has been read is read again.
    this->names = saved;
    this->pos = start;
    this->total = num;
  }
  if (points[1] <= points[0]) return;
  Table & attributes = this->names.vocabulary.attributes;
  attributes.insert(attributes.begin() + INDEX, "bboxDisplay");
  this->numattributes = attributes.size();
}

std::string
SoX3DBinaryReader::getAttributeName(const size_t index)
{
  // Xj3D numbers the names which a file adds from here.
  static const size_t FIRST = 1026;
  if (this->numattributes > 0 && index >= FIRST) {
    return this->get(this->names.vocabulary.attributes, index - FIRST + this->numattributes + 1);
  }
  return this->get(this->names.vocabulary.attributes, index);
}

// A string which identifies something, C.13.
std::string
SoX3DBinaryReader::readIdentifier(Table & table)
{
  const unsigned char first = this->getByte();
  if (first & 0x80) return this->get(table, this->readIndex2(first));
  const std::string text = this->readString2(first);
  this->add(table, text);
  return text;
}

// The name of an element or attribute which is not in the table, C.17 and C.18.
std::string
SoX3DBinaryReader::readName(const unsigned char first, Table & table)
{
  std::string name;
  if (first & 0x02) name = this->readIdentifier(this->names.prefixes) + ":";
  if (first & 0x01) (void) this->readIdentifier(this->names.namespaces);
  name += this->readIdentifier(this->names.localnames);
  if (name.find('\0') != std::string::npos) throw Failure("A name is not valid");
  this->add(table, name);
  return this->count(name);
}

// Any other string, C.14.
std::string
SoX3DBinaryReader::readText1(Table & table)
{
  unsigned char first = this->getByte();
  if (first == 0xff) return std::string();
  if (first & 0x80) return this->get(table, this->readIndex2(first));
  const SbBool keep = (first & 0x40) != 0;
  const int format = (first >> 4) & 3;
  int index = 0;
  if (format >= 2) { // the index is in both bytes
    const unsigned char second = this->getByte();
    index = ((first & 0x0f) << 4 | second >> 4) + 1;
    first = second;
  }
  const std::string text = this->getText(format, index, this->readString5(first));
  if (keep) this->add(table, text);
  return this->count(text);
}

// The same, C.15.
std::string
SoX3DBinaryReader::readText3(const unsigned char start, Table & table)
{
  unsigned char first = start;
  if (first & 0x20) return this->get(table, this->readIndex4(first));
  const SbBool keep = (first & 0x10) != 0;
  const int format = (first >> 2) & 3;
  int index = 0;
  if (format >= 2) {
    const unsigned char second = this->getByte();
    index = ((first & 0x03) << 6 | second >> 2) + 1;
    first = second;
  }
  const std::string text = this->getText(format, index, this->readString7(first));
  if (keep) this->add(table, text);
  return this->count(text);
}

static void
add_character(std::string & text, const uint32_t code)
{
  if (code < 0x80) text += static_cast<char>(code);
  else if (code < 0x800) {
    text += static_cast<char>(0xc0 | code >> 6);
    text += static_cast<char>(0x80 | (code & 0x3f));
  }
  else if (code < 0x10000) {
    text += static_cast<char>(0xe0 | code >> 12);
    text += static_cast<char>(0x80 | ((code >> 6) & 0x3f));
    text += static_cast<char>(0x80 | (code & 0x3f));
  }
  else {
    text += static_cast<char>(0xf0 | code >> 18);
    text += static_cast<char>(0x80 | ((code >> 12) & 0x3f));
    text += static_cast<char>(0x80 | ((code >> 6) & 0x3f));
    text += static_cast<char>(0x80 | (code & 0x3f));
  }
}

// Returns the text for the bytes, 7.17.
std::string
SoX3DBinaryReader::getText(const int format, const int index, const std::string & source)
{
  std::string text;
  if (format == 0) text = source;
  else if (format == 1) { // UTF-16BE
    if (source.length() % 2 != 0) throw Failure("A text is not valid");
    uint32_t high = 0;
    for (size_t i = 0; i < source.length(); i += 2) {
      const uint32_t code = uint32_t(static_cast<unsigned char>(source[i])) << 8 | static_cast<unsigned char>(source[i + 1]);
      if (high != 0) {
        if (code < 0xdc00 || code > 0xdfff) throw Failure("A text is not valid");
        add_character(text, 0x10000 + ((high - 0xd800) << 10) + (code - 0xdc00));
        high = 0;
      }
      else if (code >= 0xd800 && code < 0xdc00) high = code;
      else add_character(text, code);
    }
    if (high != 0) throw Failure("A text is not valid");
  }
  else if (format == 2) text = this->getRestricted(index, source);
  else {
    std::string error;
    if (!SoX3DFastInfoset::decode(index, this->names.vocabulary.algorithms, source, SoX3DDB::getLimits().bytes, text, error)) {
      throw Failure(error);
    }
    if (index != SoX3DFastInfoset::CDATA) return text;
  }
  return SoX3DFieldValue::clean(text, [this](const std::string & message) {
      this->builder.warning(0, "%s", message.c_str());
    });
}

// Text which only has the characters of an alphabet, 7.17.6.
std::string
SoX3DBinaryReader::getRestricted(const int index, const std::string & source) const
{
  std::string alphabet;
  if (index == 1) alphabet = "0123456789-+.e ";
  else if (index == 2) alphabet = "0123456789-:TZ ";
  else if (index >= 16 && size_t(index - 16) < this->alphabets.size()) alphabet = this->alphabets[index - 16];
  if (alphabet.empty()) throw Failure("An alphabet is not known");

  std::vector<std::string> characters;
  for (size_t i = 0; i < alphabet.length(); i++) {
    if (i == 0 || (alphabet[i] & 0xc0) != 0x80) characters.push_back(std::string());
    characters.back() += alphabet[i];
  }
  int size = 1;
  while (size_t(1) << size <= characters.size()) size++;
  const size_t end = (size_t(1) << size) - 1;

  std::string text;
  size_t value = 0;
  int numbits = 0;
  for (size_t bit = 0; bit < source.length() * 8; bit++) {
    value = value << 1 | ((static_cast<unsigned char>(source[bit / 8]) >> (7 - bit % 8)) & 1);
    if (++numbits < size) continue;
    if (value == end) break;
    if (value >= characters.size()) throw Failure("A text is not valid");
    text += characters[value];
    value = 0;
    numbits = 0;
  }
  return text;
}

SbBool
so_x3d_read_binary(const std::string & bytes, SoX3DSceneBuilder & builder)
{
  builder.setEncoding("BINARY");
  SoX3DBinaryReader reader(bytes, builder);
  return reader.read();
}

#endif // HAVE_X3D
