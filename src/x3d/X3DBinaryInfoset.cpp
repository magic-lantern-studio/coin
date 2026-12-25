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

#include <cstdint>
#include <cstring>
#include <map>

#include "x3d/SoX3DFastInfosetP.h"
#include "x3d/SoX3DFieldValueP.h"

// Writes elements as a Fast Infoset file, see ISO/IEC 19776-3 and ITU-T Rec. X.891.
// Only the algorithms which are built in are used for numbers. The others are not
// numbered in the same way by all programs, and most of them change the numbers.
class SoX3DBinaryInfoset : public SoX3DInfoset {
public:
  SoX3DBinaryInfoset(SoX3DSink & output);

  void begin(const std::string & version) override;
  void beginElement(const char * name) override;
  void attribute(const char * name, const std::string & value) override;
  void attribute(const char * name, const SoX3DFieldValue & value) override;
  void text(const std::string & text) override;
  void endElement(void) override;
  void end(void) override;
  SbBool canHaveText(const std::string &) const override { return TRUE; }

private:
  typedef std::map<std::string, size_t> Table;

  static void addByte(std::string & bytes, const size_t value) { bytes += static_cast<char>(value & 0xff); }
  static void addInteger(std::string & bytes, const uint64_t value, const int size);
  static void addString2(std::string & bytes, const std::string & text);
  void addString5(const int first, const std::string & text);
  static void addString7(std::string & bytes, const int first, const std::string & text);
  void addIndex2(const int first, const size_t index);
  void startContent(void);
  void addName(const char * name);
  void addNumbers(const SoX3DFastInfoset::Algorithm algorithm, const std::string & numbers);

  SoX3DSink & sink;
  std::string start;     // the element, whose first byte depends on the attributes
  std::string attributes;
  SbBool instart;
  int depth;
  Table elements, names, localnames, values;
  size_t numelements, numnames, numvalues;
};

static size_t
fill_table(std::map<std::string, size_t> & table, const std::vector<std::string> & entries)
{
  // The first one is used if there are several.
  for (size_t i = 0; i < entries.size(); i++) table.insert(std::make_pair(entries[i], i + 1));
  return entries.size();
}

SoX3DBinaryInfoset::SoX3DBinaryInfoset(SoX3DSink & output)
  : sink(output), instart(FALSE), depth(0)
{
  SoX3DFastInfoset::Vocabulary vocabulary;
  SbBool old;
  (void) SoX3DFastInfoset::getVocabulary(SoX3DFastInfoset::getURI(), vocabulary, old);
  this->numelements = fill_table(this->elements, vocabulary.elements);
  this->numnames = fill_table(this->names, vocabulary.attributes);
  this->numvalues = fill_table(this->values, vocabulary.values);
}

void
SoX3DBinaryInfoset::addInteger(std::string & bytes, const uint64_t value, const int size)
{
  for (int i = size - 1; i >= 0; i--) addByte(bytes, size_t(value >> (i * 8)));
}

// Strings of bytes, C.22. The bits before it are 0.
void
SoX3DBinaryInfoset::addString2(std::string & bytes, const std::string & text)
{
  const size_t length = text.length();
  if (length <= 64) addByte(bytes, length - 1);
  else if (length <= 320) {
    addByte(bytes, 0x40);
    addByte(bytes, length - 65);
  }
  else {
    addByte(bytes, 0x60);
    addInteger(bytes, length - 321, 4);
  }
  bytes += text;
}

// C.23, with the bits before it.
void
SoX3DBinaryInfoset::addString5(const int first, const std::string & text)
{
  const size_t length = text.length();
  if (length <= 8) addByte(this->attributes, first | (length - 1));
  else if (length <= 264) {
    addByte(this->attributes, first | 0x08);
    addByte(this->attributes, length - 9);
  }
  else {
    addByte(this->attributes, first | 0x0c);
    addInteger(this->attributes, length - 265, 4);
  }
  this->attributes += text;
}

// C.24
void
SoX3DBinaryInfoset::addString7(std::string & bytes, const int first, const std::string & text)
{
  const size_t length = text.length();
  if (length <= 2) addByte(bytes, first | (length - 1));
  else if (length <= 258) {
    addByte(bytes, first | 0x02);
    addByte(bytes, length - 3);
  }
  else {
    addByte(bytes, first | 0x03);
    addInteger(bytes, length - 259, 4);
  }
  bytes += text;
}

// The index of an entry in a table, C.25.
void
SoX3DBinaryInfoset::addIndex2(const int first, const size_t index)
{
  if (index <= 64) addByte(this->attributes, first | (index - 1));
  else if (index <= 8256) {
    addByte(this->attributes, first | 0x40 | (index - 65) >> 8);
    addByte(this->attributes, index - 65);
  }
  else {
    addByte(this->attributes, first | 0x60 | (index - 8257) >> 16);
    addInteger(this->attributes, index - 8257, 2);
  }
}

void
SoX3DBinaryInfoset::begin(const std::string &)
{
  std::string bytes(SoX3DFastInfoset::MAGIC, sizeof(SoX3DFastInfoset::MAGIC));
  // An initial vocabulary, which is only the external one.
  addByte(bytes, 0x20);
  addInteger(bytes, 0x1000, 2);
  addString2(bytes, SoX3DFastInfoset::getURI());
  this->sink.write(bytes);
}

// Writes the start of the current element. There is something in it if this is
// called before endElement().
void
SoX3DBinaryInfoset::startContent(void)
{
  if (!this->instart) return;
  this->instart = FALSE;
  if (!this->attributes.empty()) this->start[0] = static_cast<char>(this->start[0] | 0x40);
  this->sink.write(this->start);
  if (this->attributes.empty()) return;
  this->attributes += '\xf0';
  this->sink.write(this->attributes);
}

void
SoX3DBinaryInfoset::beginElement(const char * name)
{
  this->startContent();
  this->start.clear();
  this->attributes.clear();
  this->instart = TRUE;

  // The index is in the last five bits of the first byte, C.27.
  const Table::const_iterator it = this->elements.find(name);
  if (it != this->elements.end()) {
    const size_t index = it->second;
    if (index <= 32) addByte(this->start, index - 1);
    else {
      addByte(this->start, 0x20 | (index - 33) >> 8);
      addByte(this->start, index - 33);
    }
  }
  else {
    addByte(this->start, 0x3c);
    addString2(this->start, name);
    this->elements[name] = ++this->numelements;
  }
  if (this->depth++ == 0) {
    this->attribute("binaryVersion", std::string("3.3"));
    this->attribute("serializerVersion", std::string("Fast infoset 2004"));
  }
}

void
SoX3DBinaryInfoset::addName(const char * name)
{
  const Table::const_iterator it = this->names.find(name);
  if (it != this->names.end()) {
    this->addIndex2(0, it->second);
    return;
  }
  addByte(this->attributes, 0x78);
  addString2(this->attributes, name);
  this->names[name] = ++this->numnames;
}

void
SoX3DBinaryInfoset::attribute(const char * name, const std::string & original)
{
  // Names can have come from a file which is not valid UTF-8.
  const std::string value = SoX3DFieldValue::clean(original, [](const std::string &) { });
  static const size_t MAX_LENGTH = 100; // of those which are likely to be there again
  this->addName(name);
  if (value.empty()) {
    this->attributes += '\xff';
    return;
  }
  const Table::const_iterator it = this->values.find(value);
  if (it != this->values.end()) {
    this->addIndex2(0x80, it->second);
    return;
  }
  const SbBool keep = value.length() <= MAX_LENGTH && this->numvalues < SoX3DFastInfoset::MAX_TABLE_SIZE;
  if (keep) this->values[value] = ++this->numvalues;
  this->addString5(keep ? 0x40 : 0, value);
}

// The value has an algorithm, whose index is in two bytes.
void
SoX3DBinaryInfoset::addNumbers(const SoX3DFastInfoset::Algorithm algorithm, const std::string & numbers)
{
  addByte(this->attributes, 0x30 | (algorithm - 1) >> 4);
  this->addString5(((algorithm - 1) & 0x0f) << 4, numbers);
}

void
SoX3DBinaryInfoset::attribute(const char * name, const SoX3DFieldValue & value)
{
  const size_t num = value.getSize();
  if (value.type == SoX3DFieldValue::STRINGS || num == 0 ||
      (value.type == SoX3DFieldValue::BOOLEANS && num == 1) ||
      (value.type == SoX3DFieldValue::FLOATS && !value.hasExactFloats())) {
    this->attribute(name, value.toString());
    return;
  }
  this->addName(name);
  std::string bytes;
  switch (value.type) {
  case SoX3DFieldValue::BOOLEANS:
    {
      // The first four bits are how many are not used at the end.
      bytes.assign((num + 4 + 7) / 8, '\0');
      bytes[0] = static_cast<char>((bytes.length() * 8 - num - 4) << 4);
      for (size_t i = 0; i < num; i++) {
        if (value.numbers[i]) bytes[(i + 4) / 8] = static_cast<char>(bytes[(i + 4) / 8] | 0x80 >> (i + 4) % 8);
      }
      this->addNumbers(SoX3DFastInfoset::BOOLEAN, bytes);
    }
    break;
  case SoX3DFieldValue::INTEGERS:
    for (size_t i = 0; i < num; i++) {
      addInteger(bytes, static_cast<uint64_t>(static_cast<int64_t>(value.numbers[i])), 4);
    }
    this->addNumbers(SoX3DFastInfoset::INT, bytes);
    break;
  case SoX3DFieldValue::FLOATS:
    for (size_t i = 0; i < num; i++) {
      const float number = static_cast<float>(value.getFileNumber(i));
      uint32_t bits;
      memcpy(&bits, &number, sizeof(bits));
      addInteger(bytes, bits, 4);
    }
    this->addNumbers(SoX3DFastInfoset::FLOAT, bytes);
    break;
  default:
    for (size_t i = 0; i < num; i++) {
      const double number = value.getFileNumber(i);
      uint64_t bits;
      memcpy(&bits, &number, sizeof(bits));
      addInteger(bytes, bits, 8);
    }
    this->addNumbers(SoX3DFastInfoset::DOUBLE, bytes);
    break;
  }
}

void
SoX3DBinaryInfoset::text(const std::string & text)
{
  if (text.empty()) return;
  this->startContent();
  std::string bytes;
  addString7(bytes, 0x80, text);
  this->sink.write(bytes);
}

void
SoX3DBinaryInfoset::endElement(void)
{
  this->startContent();
  this->sink.write("\xf0");
  this->depth--;
}

void
SoX3DBinaryInfoset::end(void)
{
  this->sink.write("\xf0");
}

std::unique_ptr<SoX3DInfoset>
so_x3d_create_binary_infoset(SoX3DSink & sink)
{
  return std::unique_ptr<SoX3DInfoset>(new SoX3DBinaryInfoset(sink));
}

#endif // HAVE_X3D
