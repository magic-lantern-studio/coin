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

#include "x3d/SoX3DFastInfosetP.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "glue/zlib.h"
#include "x3d/SoX3DFieldValueP.h"

namespace {

struct OldName {
  size_t index;
  const char * name;
};

#include "x3d/generated/X3DVocabularyData.icc"

// The part of zlib.h which is needed. Coin can be built without it, see gzmemio.cpp.
struct ZStream {
  unsigned char * next_in;
  unsigned int avail_in;
  unsigned long total_in;
  unsigned char * next_out;
  unsigned int avail_out;
  unsigned long total_out;
  char * msg;
  void * state;
  void * (*zalloc)(void *, unsigned int, unsigned int);
  void (*zfree)(void *, void *);
  void * opaque;
  int data_type;
  unsigned long adler;
  unsigned long reserved;
};

// An algorithm fails with an empty message if the bytes are not from it.
struct Input {
  const std::string & bytes;
  size_t limit;
  std::string & text;
  std::string & error;
  // Returns FALSE if the text is too long.
  SbBool add(const std::string & item) {
    if (!this->text.empty()) this->text += ' ';
    this->text += item;
    if (this->text.length() <= this->limit) return TRUE;
    this->error = "A value is larger than the limit for the size of files";
    return FALSE;
  }
};

} // namespace

const char SoX3DFastInfoset::MAGIC[4] = { '\xe0', '\0', '\0', '\1' };

static const char * const added_algorithms[] = {
  "encoder://web3d.org/QuantizedFloatArrayEncoder",
  "encoder://web3d.org/DeltazlibIntArrayEncoder",
  "encoder://web3d.org/QuantizedzlibFloatArrayEncoder",
  "encoder://web3d.org/zlibFloatArrayEncoder",
  "encoder://web3d.org/QuantizedDoubleArrayEncoder",
  "encoder://web3d.org/zlibDoubleArrayEncoder",
  "encoder://web3d.org/QuantizedzlibDoubleArrayEncoder",
  "encoder://web3d.org/RangeIntArrayEncoder"
};

const char *
SoX3DFastInfoset::getURI(void)
{
  return "urn:web3d:x3d:fi-vocabulary-3.3";
}

SbBool
SoX3DFastInfoset::getVocabulary(const std::string & uri, Vocabulary & vocabulary, SbBool & old)
{
  static const char prefix[] = "urn:web3d:x3d:fi-vocabulary-3.";
  if (uri.length() != sizeof(prefix) || uri.compare(0, sizeof(prefix) - 1, prefix) != 0) return FALSE;
  const char version = uri[sizeof(prefix) - 1];
  if (version < '0' || version > '3') return FALSE;
  old = version < '3';

  const size_t numelements = sizeof(vocabulary_elements) / sizeof(vocabulary_elements[0]);
  const size_t numattributes = sizeof(vocabulary_attributes) / sizeof(vocabulary_attributes[0]);
  vocabulary.elements.assign(vocabulary_elements,
                             vocabulary_elements + (old ? vocabulary_num_old_elements : numelements));
  vocabulary.attributes.assign(vocabulary_attributes,
                               vocabulary_attributes + (old ? vocabulary_num_old_attributes : numattributes));
  for (const OldName * n = vocabulary_old_elements; old && n->name; n++) vocabulary.elements[n->index] = n->name;
  for (const OldName * n = vocabulary_old_attributes; old && n->name; n++) vocabulary.attributes[n->index] = n->name;
  vocabulary.values.assign(1, "false");
  vocabulary.values.push_back("true");
  vocabulary.algorithms.assign(added_algorithms,
                               added_algorithms + sizeof(added_algorithms) / sizeof(added_algorithms[0]));
  return TRUE;
}

// Numbers have the most significant byte first.
static uint64_t
get_integer(const std::string & bytes, const size_t pos, const int size)
{
  uint64_t value = 0;
  for (int i = 0; i < size; i++) value = value << 8 | static_cast<unsigned char>(bytes[pos + i]);
  return value;
}

static std::string
to_text(const int64_t value)
{
  return std::to_string(static_cast<long long>(value));
}

static double
to_float(const uint64_t bits)
{
  const uint32_t value = static_cast<uint32_t>(bits);
  float number;
  memcpy(&number, &value, sizeof(number));
  return number;
}

static double
to_double(const uint64_t bits)
{
  double number;
  memcpy(&number, &bits, sizeof(number));
  return number;
}

// Decodes numbers with a size of 2, 4 or 8 bytes.
static SbBool
decode_numbers(Input & in, const std::string & bytes, const int size, const SbBool real)
{
  if (bytes.length() % size != 0) return FALSE;
  for (size_t pos = 0; pos < bytes.length(); pos += size) {
    const uint64_t bits = get_integer(bytes, pos, size);
    std::string item;
    if (real) item = SoX3DFieldValue::toText(size == 4 ? to_float(bits) : to_double(bits), size == 4);
    else if (size == 2) item = to_text(static_cast<int16_t>(bits));
    else if (size == 4) item = to_text(static_cast<int32_t>(bits));
    else item = to_text(static_cast<int64_t>(bits));
    if (!in.add(item)) return FALSE;
  }
  return TRUE;
}

// The first four bits are how many bits are not used at the end.
static SbBool
decode_booleans(Input & in)
{
  if (in.bytes.empty()) return FALSE;
  const size_t unused = static_cast<unsigned char>(in.bytes[0]) >> 4;
  const size_t total = in.bytes.length() * 8;
  if (unused > 7 || unused + 4 > total) return FALSE;
  for (size_t bit = 4; bit < total - unused; bit++) {
    if (!in.add((in.bytes[bit / 8] >> (7 - bit % 8)) & 1 ? "true" : "false")) return FALSE;
  }
  return TRUE;
}

static void
decode_hexadecimal(Input & in)
{
  static const char digits[] = "0123456789ABCDEF";
  for (size_t i = 0; i < in.bytes.length(); i++) {
    const unsigned char byte = static_cast<unsigned char>(in.bytes[i]);
    in.text += digits[byte >> 4];
    in.text += digits[byte & 15];
  }
}

static void
decode_base64(Input & in)
{
  static const char digits[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  for (size_t i = 0; i < in.bytes.length(); i += 3) {
    const int num = int(std::min(size_t(3), in.bytes.length() - i));
    const uint32_t bits = static_cast<uint32_t>(get_integer(in.bytes, i, num)) << (24 - num * 8);
    for (int j = 0; j < 4; j++) in.text += j <= num ? digits[(bits >> (18 - j * 6)) & 63] : '=';
  }
}

static SbBool
decode_uuids(Input & in)
{
  if (in.bytes.length() % 16 != 0) return FALSE;
  for (size_t pos = 0; pos < in.bytes.length(); pos += 16) {
    std::string item;
    for (int i = 0; i < 16; i++) {
      char buffer[8];
      snprintf(buffer, sizeof(buffer), "%s%02x", i == 4 || i == 6 || i == 8 || i == 10 ? "-" : "",
               static_cast<unsigned char>(in.bytes[pos + i]));
      item += buffer;
    }
    if (!in.add(item)) return FALSE;
  }
  return TRUE;
}

// Decompresses what is at the position. The result is empty if there is nothing.
static std::string
decompress(Input & in, const size_t pos)
{
  std::string result;
  if (in.bytes.length() < pos + 6) return result;
  // The first two bytes of the format are a check for it.
  if ((in.bytes[pos] & 15) != 8 || get_integer(in.bytes, pos, 2) % 31 != 0) return result;
  if (!cc_zlibglue_available()) {
    in.error = "A value is compressed, which needs the zlib library";
    return result;
  }
  ZStream stream;
  memset(&stream, 0, sizeof(stream));
  if (cc_zlibglue_inflateInit2(&stream, 15) != 0) return result;
  std::string source(in.bytes, pos);
  stream.next_in = reinterpret_cast<unsigned char *>(&source[0]);
  stream.avail_in = static_cast<unsigned int>(source.length());
  std::vector<unsigned char> buffer(1 << 16);
  int status = 0;
  while (status == 0 && result.length() <= in.limit) {
    stream.next_out = &buffer[0];
    stream.avail_out = static_cast<unsigned int>(buffer.size());
    status = cc_zlibglue_inflate(&stream, 0);
    result.append(reinterpret_cast<const char *>(&buffer[0]), buffer.size() - stream.avail_out);
  }
  (void) cc_zlibglue_inflateEnd(&stream);
  if (result.length() > in.limit) in.error = "A value is larger than the limit for the size of files";
  if (status != 1 || !in.error.empty()) result.clear(); // Z_STREAM_END
  return result;
}

static SbBool
decode_compressed(Input & in, const int size)
{
  const std::string bytes = decompress(in, 0);
  return !bytes.empty() && bytes.length() % size == 0 && decode_numbers(in, bytes, size, TRUE);
}

// Integers as the difference to the one which is span values before.
static SbBool
decode_deltas(Input & in)
{
  if (in.bytes.length() < 6) return FALSE;
  const std::string bytes = decompress(in, 5);
  if (bytes.empty()) return FALSE;
  // The standard has the span first, and then how many values there are. The Xj3D
  // browser and XIOT library, and so the archives of the Web3D Consortium, have it
  // the other way, and all numbers in the result are one more.
  size_t span = static_cast<unsigned char>(in.bytes[0]);
  uint32_t offset = 0;
  if (get_integer(in.bytes, 1, 4) * 4 != bytes.length()) {
    if (get_integer(in.bytes, 0, 4) * 4 != bytes.length()) return FALSE;
    span = static_cast<unsigned char>(in.bytes[4]);
    offset = 1;
  }
  std::vector<uint32_t> values(bytes.length() / 4);
  for (size_t i = 0; i < values.size(); i++) {
    values[i] = static_cast<uint32_t>(get_integer(bytes, i * 4, 4)) - offset;
    if (span > 0 && i >= span) values[i] += values[i - span];
    if (!in.add(to_text(static_cast<int32_t>(values[i])))) return FALSE;
  }
  return TRUE;
}

static uint64_t
get_bits(const std::string & bytes, const size_t start, const int num)
{
  uint64_t value = 0;
  for (size_t bit = start; bit < start + num; bit++) {
    value = value << 1 | ((static_cast<unsigned char>(bytes[bit / 8]) >> (7 - bit % 8)) & 1);
  }
  return value;
}

struct FloatFormat {
  int exponent, mantissa, sign;
  int getSize(void) const { return this->exponent + this->mantissa + this->sign; }
};

// Decodes numbers which have less bits than usual. All bits are 0 for the number 0.
static SbBool
decode_quantized(Input & in, const std::string & bytes, const size_t start, const size_t num,
                 const FloatFormat & format, const SbBool single)
{
  for (size_t i = 0; i < num; i++) {
    const uint64_t bits = get_bits(bytes, start + i * format.getSize(), format.getSize());
    const uint64_t one = 1;
    const uint64_t mantissa = bits & ((one << format.mantissa) - 1);
    const int exponent = int((bits >> format.mantissa) & ((one << format.exponent) - 1)) -
      (format.exponent > 0 ? 1 << (format.exponent - 1) : 0);
    double number = 0.0;
    if (bits != 0) number = std::ldexp(1.0 + std::ldexp(double(mantissa), -format.mantissa), exponent);
    if (format.sign && (bits >> (format.exponent + format.mantissa)) & 1) number = -number;
    if (!in.add(SoX3DFieldValue::toText(number, single))) return FALSE;
  }
  return TRUE;
}

// Reads the size of the parts of a number. Returns how many bits this has.
static size_t
get_format(const std::string & bytes, const SbBool single, FloatFormat & format)
{
  const int exponentbits = single ? 3 : 4, mantissabits = single ? 5 : 6;
  format.exponent = int(get_bits(bytes, 0, exponentbits));
  format.mantissa = int(get_bits(bytes, exponentbits, mantissabits));
  format.sign = int(get_bits(bytes, exponentbits + mantissabits, 1));
  // 8 does not fit into the bits which the standard has for it.
  if (single && format.exponent == 0) format.exponent = 8;
  return exponentbits + mantissabits + 1;
}

static SbBool
is_valid(const FloatFormat & format, const SbBool single)
{
  return format.exponent >= 0 && format.exponent <= (single ? 8 : 15) &&
    format.mantissa >= 0 && format.mantissa <= (single ? 23 : 52) &&
    format.getSize() > 0 && format.getSize() <= 64;
}

static SbBool
decode_quantized(Input & in, const SbBool single)
{
  if (in.bytes.length() < 2) return FALSE;
  FloatFormat format;
  const size_t start = get_format(in.bytes, single, format);
  if (!is_valid(format, single)) return FALSE;
  return decode_quantized(in, in.bytes, start, (in.bytes.length() * 8 - start) / format.getSize(), format, single);
}

static SbBool
decode_compressed_quantized(Input & in, const SbBool single)
{
  // In the standard there is the format, and then how many numbers there are.
  FloatFormat format;
  if (in.bytes.length() > 6) {
    (void) get_format(in.bytes, single, format);
    const std::string bytes = decompress(in, 6);
    const uint64_t num = get_integer(in.bytes, 2, 4);
    if (!bytes.empty() && is_valid(format, single) && (num * format.getSize() + 7) / 8 == bytes.length()) {
      return decode_quantized(in, bytes, 0, size_t(num), format, single);
    }
  }
  if (!in.error.empty()) return FALSE;
  // The number is only in the text for the type with floats.
  if (!single && in.bytes.length() > 2) {
    const std::string bytes = decompress(in, 2);
    if (!bytes.empty() && is_valid(format, single)) {
      return decode_quantized(in, bytes, 0, bytes.length() * 8 / format.getSize(), format, single);
    }
  }
  // Xj3D and XIOT have a byte for each part of the format, and the size as well.
  if (single && in.bytes.length() > 10 && in.error.empty()) {
    format.exponent = static_cast<unsigned char>(in.bytes[0]);
    format.mantissa = static_cast<unsigned char>(in.bytes[1]);
    format.sign = 1;
    const std::string bytes = decompress(in, 10);
    const uint64_t num = get_integer(in.bytes, 6, 4);
    if (!bytes.empty() && is_valid(format, single) && get_integer(in.bytes, 2, 4) == bytes.length() &&
        (num * format.getSize() + 7) / 8 == bytes.length()) {
      return decode_quantized(in, bytes, 0, size_t(num), format, single);
    }
  }
  return FALSE;
}

// Integers with as few bits as possible, from which the shift has been subtracted.
static SbBool
decode_range(Input & in)
{
  if (in.bytes.length() < 5) return FALSE;
  const int size = static_cast<unsigned char>(in.bytes[0]);
  if (size < 1 || size > 32) return FALSE;
  const uint32_t shift = static_cast<uint32_t>(get_integer(in.bytes, 1, 4));
  const size_t num = (in.bytes.length() - 5) * 8 / size;
  for (size_t i = 0; i < num; i++) {
    const uint32_t value = static_cast<uint32_t>(get_bits(in.bytes, 40 + i * size, size)) - shift;
    if (!in.add(to_text(static_cast<int32_t>(value)))) return FALSE;
  }
  return TRUE;
}

static SbBool
decode_added(Input & in, const std::string & uri)
{
  int index = 0;
  while (index < 8 && uri != added_algorithms[index]) index++;
  switch (index) {
  case 0: return decode_quantized(in, TRUE);
  case 1: return decode_deltas(in);
  case 2: return decode_compressed_quantized(in, TRUE);
  case 3: return decode_compressed(in, 4);
  case 4: return decode_quantized(in, FALSE);
  case 5: return decode_compressed(in, 8);
  case 6: return decode_compressed_quantized(in, FALSE);
  case 7: return decode_range(in);
  default: in.error = "The encoding algorithm \"" + uri + "\" is not known"; return FALSE;
  }
}

// Whether the bytes of an algorithm have something with which they can be checked.
static SbBool
is_compressed(const std::string & uri)
{
  return uri.find("zlib") != std::string::npos;
}

SbBool
SoX3DFastInfoset::decode(const int algorithm, const std::vector<std::string> & algorithms,
                         const std::string & bytes, const size_t limit, std::string & text,
                         std::string & error)
{
  text.clear();
  error.clear();
  Input in = { bytes, limit, text, error };
  SbBool ok = FALSE;
  switch (algorithm) {
  case HEXADECIMAL: decode_hexadecimal(in); ok = TRUE; break;
  case BASE64: decode_base64(in); ok = TRUE; break;
  case SHORT: ok = decode_numbers(in, bytes, 2, FALSE); break;
  case INT: ok = decode_numbers(in, bytes, 4, FALSE); break;
  case LONG: ok = decode_numbers(in, bytes, 8, FALSE); break;
  case BOOLEAN: ok = decode_booleans(in); break;
  case FLOAT: ok = decode_numbers(in, bytes, 4, TRUE); break;
  case DOUBLE: ok = decode_numbers(in, bytes, 8, TRUE); break;
  case UUID: ok = decode_uuids(in); break;
  case CDATA: text = bytes; ok = TRUE; break;
  default:
    // Files made by Xj3D and XIOT have indices which are one more than in the
    // standard, as if they started with 0. The bytes show which one it is, first
    // of all for those which are compressed.
    std::vector<std::string> possible;
    for (int offset = 1; offset >= 0; offset--) {
      const int index = algorithm - FIRST_ADDED - offset;
      if (index < 0 || index >= int(algorithms.size())) continue;
      const std::string & uri = algorithms[index];
      possible.insert(is_compressed(uri) ? possible.begin() : possible.end(), uri);
    }
    if (possible.size() == 2 && is_compressed(possible[0]) && is_compressed(possible[1])) {
      std::swap(possible[0], possible[1]);
    }
    if (possible.empty()) error = "An encoding algorithm is not known";
    for (size_t i = 0; i < possible.size() && !ok; i++) {
      text.clear();
      error.clear();
      ok = decode_added(in, possible[i]);
      if (!ok && text.length() > limit) break;
    }
    break;
  }
  if (ok && text.length() > limit) {
    error = "A value is larger than the limit for the size of files";
    ok = FALSE;
  }
  if (!ok && error.empty()) error = "The bytes of a value are not valid";
  return ok;
}

#endif // HAVE_X3D
