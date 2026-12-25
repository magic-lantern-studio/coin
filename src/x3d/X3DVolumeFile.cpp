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

#include "x3d/SoX3DVolumeFileP.h"

#include <algorithm>
#include <cctype>
#include <cfloat>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <sstream>
#include <vector>

#include <Inventor/SbImage.h>
#include <Inventor/SbVec3s.h>

#include "glue/zlib.h"
#include "io/gzmemio.h"

namespace {

typedef std::vector<unsigned char> Bytes;

SbBool
read_file(const std::string & filename, Bytes & bytes)
{
  std::ifstream file(filename.c_str(), std::ios::in | std::ios::binary);
  if (!file) return FALSE;
  file.seekg(0, std::ios::end);
  const std::streamoff size = file.tellg();
  if (size < 0 || size > INT_MAX) return FALSE;
  file.seekg(0, std::ios::beg);
  bytes.resize(size_t(size));
  if (size > 0) file.read(reinterpret_cast<char *>(&bytes[0]), std::streamsize(size));
  return !file.fail();
}

struct Volume {
  Volume(void) : numcomponents(1) { size[0] = size[1] = size[2] = 0; }

  // Whether the size can be used, and the pixels fit in an image.
  SbBool isValid(void) const {
    double num = this->numcomponents;
    for (int i = 0; i < 3; i++) {
      if (this->size[i] < 1 || this->size[i] > SHRT_MAX) return FALSE;
      num *= double(this->size[i]);
    }
    return this->numcomponents >= 1 && this->numcomponents <= 4 && num < double(INT_MAX);
  }
  size_t getNum(void) const {
    return size_t(this->size[0]) * size_t(this->size[1]) * size_t(this->size[2]) * size_t(this->numcomponents);
  }
  // The rows are from the top to the bottom in most files.
  void flip(void) {
    const size_t row = size_t(this->size[0]) * size_t(this->numcomponents);
    const size_t slice = row * size_t(this->size[1]);
    for (size_t start = 0; start + slice <= this->pixels.size(); start += slice) {
      for (size_t a = 0, b = slice - row; a < b; a += row, b -= row) {
        std::swap_ranges(this->pixels.begin() + (start + a), this->pixels.begin() + (start + a + row),
                         this->pixels.begin() + (start + b));
      }
    }
  }

  long size[3];
  int numcomponents;
  Bytes pixels;
};

// Numbers in a file.
struct Format {
  Format(void) : size(1), isfloat(FALSE), issigned(FALSE), bigendian(FALSE) { }
  double get(const unsigned char * p) const {
    uint64_t bits = 0;
    for (int i = 0; i < this->size; i++) bits |= uint64_t(p[this->bigendian ? this->size - 1 - i : i]) << (8 * i);
    if (this->isfloat) {
      if (this->size == 4) {
        const uint32_t low = uint32_t(bits);
        float value;
        memcpy(&value, &low, 4);
        return value;
      }
      double value;
      memcpy(&value, &bits, 8);
      return value;
    }
    if (this->issigned) {
      const uint64_t sign = uint64_t(1) << (8 * this->size - 1);
      return (bits & sign) ? -double((sign << 1) - bits) : double(bits);
    }
    return double(bits);
  }
  int size;
  SbBool isfloat, issigned, bigendian;
};

unsigned char
scale(const double value, const double lowest, const double highest)
{
  const double result = highest > lowest ? (value - lowest) / (highest - lowest) * 255.0 : 0.0;
  if (!(result > 0.0)) return 0; // also if it is not a number
  return result < 255.0 ? static_cast<unsigned char>(result + 0.5) : 255;
}

SbBool
is_finite(const double value)
{
  return value >= -DBL_MAX && value <= DBL_MAX;
}

// The range of the values is computed if the lowest is not less than the highest.
template <class Get> void
set_pixels(Volume & volume, const Get & get, double lowest, double highest)
{
  const size_t num = volume.getNum();
  if (!(lowest < highest)) {
    lowest = DBL_MAX;
    highest = -DBL_MAX;
    for (size_t i = 0; i < num; i++) {
      const double value = get(i);
      if (!is_finite(value)) continue;
      lowest = std::min(lowest, value);
      highest = std::max(highest, value);
    }
  }
  volume.pixels.resize(num);
  for (size_t i = 0; i < num; i++) volume.pixels[i] = scale(get(i), lowest, highest);
}

// *************************************************************************
// NRRD, see http://teem.sourceforge.net/nrrd/format.html

std::string
to_lower(std::string text)
{
  for (size_t i = 0; i < text.size(); i++) text[i] = char(tolower(static_cast<unsigned char>(text[i])));
  return text;
}

std::string
trim(const std::string & text)
{
  const size_t first = text.find_first_not_of(" \t\r");
  return first == std::string::npos ? std::string() : text.substr(first, text.find_last_not_of(" \t\r") - first + 1);
}

SbBool
find_type(const std::string & name, Format & format)
{
  static const struct { const char * name; int size; SbBool isfloat, issigned; } types[] = {
    { "signed char", 1, FALSE, TRUE }, { "int8", 1, FALSE, TRUE }, { "int8_t", 1, FALSE, TRUE },
    { "uchar", 1, FALSE, FALSE }, { "unsigned char", 1, FALSE, FALSE }, { "uint8", 1, FALSE, FALSE }, { "uint8_t", 1, FALSE, FALSE },
    { "short", 2, FALSE, TRUE }, { "short int", 2, FALSE, TRUE }, { "signed short", 2, FALSE, TRUE },
    { "signed short int", 2, FALSE, TRUE }, { "int16", 2, FALSE, TRUE }, { "int16_t", 2, FALSE, TRUE },
    { "ushort", 2, FALSE, FALSE }, { "unsigned short", 2, FALSE, FALSE }, { "unsigned short int", 2, FALSE, FALSE },
    { "uint16", 2, FALSE, FALSE }, { "uint16_t", 2, FALSE, FALSE },
    { "int", 4, FALSE, TRUE }, { "signed int", 4, FALSE, TRUE }, { "int32", 4, FALSE, TRUE }, { "int32_t", 4, FALSE, TRUE },
    { "uint", 4, FALSE, FALSE }, { "unsigned int", 4, FALSE, FALSE }, { "uint32", 4, FALSE, FALSE }, { "uint32_t", 4, FALSE, FALSE },
    { "float", 4, TRUE, TRUE }, { "double", 8, TRUE, TRUE }
  };
  for (size_t i = 0; i < sizeof(types) / sizeof(types[0]); i++) {
    if (name != types[i].name) continue;
    format.size = types[i].size;
    format.isfloat = types[i].isfloat;
    format.issigned = types[i].issigned;
    return TRUE;
  }
  return FALSE;
}

// Moves the start to after a number of lines. Returns FALSE if there are fewer.
SbBool
skip_lines(const Bytes & bytes, size_t & start, long num)
{
  for (; num > 0; num--) {
    while (start < bytes.size() && bytes[start] != '\n') start++;
    if (start == bytes.size()) return FALSE;
    start++;
  }
  return TRUE;
}

SbBool
read_nrrd(const std::string & filename, const Bytes & file, Volume & volume, std::string & problem)
{
  std::map<std::string, std::string> fields;
  size_t start = 0;
  SbBool ended = FALSE;
  while (start < file.size()) {
    size_t end = start;
    while (end < file.size() && file[end] != '\n') end++;
    const std::string line = trim(std::string(file.begin() + start, file.begin() + end));
    start = std::min(end + 1, file.size());
    if (line.empty()) {
      ended = TRUE;
      break;
    }
    const size_t colon = line.find(':');
    if (line[0] == '#' || colon == std::string::npos || line.compare(colon, 2, ":=") == 0) continue;
    fields[to_lower(trim(line.substr(0, colon)))] = trim(line.substr(colon + 1));
  }

  Format format;
  if (!find_type(to_lower(fields["type"]), format)) {
    problem = "the type \"" + fields["type"] + "\" is not supported";
    return FALSE;
  }
  format.bigendian = to_lower(fields["endian"]) == "big";

  // The first or the last axis can be for the components of a color.
  std::vector<long> sizes;
  std::istringstream list(fields["sizes"]);
  long size;
  while (list >> size) sizes.push_back(size);
  if (sizes.size() < 2 || sizes.size() > 4 || long(sizes.size()) != strtol(fields["dimension"].c_str(), NULL, 10)) {
    problem = "it has \"" + fields["sizes"] + "\" as sizes";
    return FALSE;
  }
  SbBool planes = FALSE;
  if (sizes.size() == 4) {
    planes = sizes[0] > 4;
    const long num = planes ? sizes[3] : sizes[0];
    volume.numcomponents = num >= 1 && num <= 4 ? int(num) : 0;
    if (!planes) sizes.erase(sizes.begin());
  }
  else if (sizes.size() == 2) sizes.push_back(1);
  for (int i = 0; i < 3; i++) volume.size[i] = sizes[i];
  if (!volume.isValid()) {
    problem = "the size \"" + fields["sizes"] + "\" can not be used";
    return FALSE;
  }

  Bytes other;
  std::string name = fields.count("data file") ? fields["data file"] : fields["datafile"];
  if (!name.empty()) {
    // It is relative to this file.
    const size_t slash = filename.find_last_of("/\\");
    if (name[0] != '/' && slash != std::string::npos) name = filename.substr(0, slash + 1) + name;
    if (!read_file(name, other)) {
      problem = "the file \"" + name + "\" with the data can not be read";
      return FALSE;
    }
    start = 0;
  }
  else if (!ended) {
    problem = "it has no data";
    return FALSE;
  }
  const Bytes & data = name.empty() ? file : other;

  const std::string encoding = to_lower(fields["encoding"]);
  const size_t num = volume.getNum();
  const long lines = strtol(fields.count("line skip") ? fields["line skip"].c_str() : fields["lineskip"].c_str(), NULL, 10);
  const long skipped = strtol(fields.count("byte skip") ? fields["byte skip"].c_str() : fields["byteskip"].c_str(), NULL, 10);
  if (!skip_lines(data, start, lines)) start = data.size();

  Bytes raw;
  const unsigned char * bytes = NULL;
  std::vector<double> numbers;
  if (encoding == "raw") {
    const size_t needed = num * size_t(format.size);
    if (skipped == -1 && data.size() >= needed) start = data.size() - needed;
    else if (skipped > 0) start = std::min(start + size_t(skipped), data.size());
    if (data.size() - start >= needed) bytes = &data[0] + start;
  }
  else if (encoding == "gzip" || encoding == "gz") {
    if (!cc_zlibglue_available()) {
      problem = "zlib is needed to read it";
      return FALSE;
    }
    size_t rest = skipped > 0 ? size_t(skipped) : 0;
    void * memory = start < data.size() ? cc_gzm_open(&data[0] + start, uint32_t(data.size() - start)) : NULL;
    if (memory) {
      raw.resize(num * size_t(format.size));
      unsigned char buffer[4096];
      while (rest > 0) {
        const int got = cc_gzm_read(memory, buffer, uint32_t(std::min(rest, sizeof(buffer))));
        if (got <= 0) break;
        rest -= size_t(got);
      }
      size_t filled = 0;
      while (filled < raw.size() && rest == 0) {
        const int got = cc_gzm_read(memory, &raw[filled], uint32_t(raw.size() - filled));
        if (got <= 0) break;
        filled += size_t(got);
      }
      (void) cc_gzm_close(memory);
      if (filled == raw.size()) bytes = &raw[0];
    }
  }
  else if (encoding == "ascii" || encoding == "text" || encoding == "txt") {
    std::istringstream text(std::string(data.begin() + start, data.end()));
    double value;
    while (numbers.size() < num && text >> value) numbers.push_back(value);
  }
  else {
    problem = "the encoding \"" + encoding + "\" is not supported";
    return FALSE;
  }
  if (!bytes && numbers.size() < num) {
    problem = "it has less data than its size needs";
    return FALSE;
  }

  const size_t numvoxels = num / size_t(volume.numcomponents);
  const size_t numcomponents = size_t(volume.numcomponents);
  const auto get = [&](const size_t i) -> double {
    const size_t index = planes ? i / numcomponents + (i % numcomponents) * numvoxels : i;
    return bytes ? format.get(bytes + index * size_t(format.size)) : numbers[index];
  };
  double lowest = 0.0, highest = 0.0;
  if (format.size == 1 && !format.issigned) highest = 255.0;
  else {
    const std::string first = fields.count("old min") ? fields["old min"] : fields["oldmin"];
    const std::string last = fields.count("old max") ? fields["old max"] : fields["oldmax"];
    if (!first.empty() && !last.empty()) {
      lowest = strtod(first.c_str(), NULL);
      highest = strtod(last.c_str(), NULL);
    }
  }
  set_pixels(volume, get, lowest, highest);
  return TRUE;
}

// *************************************************************************
// The format of Paul Bourke, which is what the X3D standard means by .vol

SbBool
read_vol(const Bytes & file, Volume & volume, std::string & problem)
{
  size_t start = 0;
  const size_t length = std::min(file.size(), size_t(4096));
  const Bytes head(file.begin(), file.begin() + length);
  if (!skip_lines(head, start, 1)) return FALSE;
  const size_t first = start;
  if (!skip_lines(head, start, 4)) return FALSE;
  std::istringstream text(std::string(head.begin() + first, head.begin() + start));
  double ignored;
  int bits, endian;
  if (!(text >> volume.size[0] >> volume.size[1] >> volume.size[2])) return FALSE;
  for (int i = 0; i < 6; i++) if (!(text >> ignored)) return FALSE;
  if (!(text >> bits >> endian)) return FALSE;

  if (!volume.isValid()) {
    problem = "its size can not be used";
    return FALSE;
  }
  if (bits != 1 && bits != 2 && bits != 4 && bits != 8 && bits != 16 && bits != 32) {
    problem = "it has an unknown type of data";
    return FALSE;
  }
  const size_t num = volume.getNum();
  if ((file.size() - start) * 8 / size_t(bits) < num) {
    problem = "it has less data than its size needs";
    return FALSE;
  }
  const unsigned char * bytes = &file[0] + start;
  Format format;
  format.size = std::max(bits / 8, 1);
  format.issigned = bits > 8;
  format.bigendian = endian == 0;
  const auto get = [&](const size_t i) -> double {
    if (bits >= 8) return format.get(bytes + i * size_t(format.size));
    const size_t bit = i * size_t(bits);
    const int position = int(bit % 8);
    // The first value is in the highest bits.
    return double((bytes[bit / 8] >> (8 - bits - position)) & ((1 << bits) - 1));
  };
  set_pixels(volume, get, 0.0, bits <= 8 ? double((1 << bits) - 1) : 0.0);
  return TRUE;
}

// *************************************************************************
// DDS, see https://learn.microsoft.com/windows/win32/direct3ddds/dx-graphics-dds-pguide

uint32_t
get_little(const unsigned char * p, const int size)
{
  uint32_t value = 0;
  for (int i = 0; i < size; i++) value |= uint32_t(p[i]) << (8 * i);
  return value;
}

// A block with 4 x 4 pixels, which are RGBA here.
void
decode_block(const unsigned char * block, const int kind, unsigned char pixels[16][4])
{
  const unsigned char * colors = kind == 1 ? block : block + 8;
  const uint32_t ends[2] = { get_little(colors, 2), get_little(colors + 2, 2) };
  int palette[4][4];
  for (int i = 0; i < 2; i++) {
    const int r = int(ends[i] >> 11), g = int((ends[i] >> 5) & 63), b = int(ends[i] & 31);
    palette[i][0] = (r << 3) | (r >> 2);
    palette[i][1] = (g << 2) | (g >> 4);
    palette[i][2] = (b << 3) | (b >> 2);
    palette[i][3] = 255;
  }
  const SbBool four = kind != 1 || ends[0] > ends[1];
  for (int c = 0; c < 4; c++) {
    const int a = palette[0][c], b = palette[1][c];
    palette[2][c] = four ? (2 * a + b) / 3 : (a + b) / 2;
    palette[3][c] = four ? (a + 2 * b) / 3 : 0;
  }
  const uint32_t indices = get_little(colors + 4, 4);
  for (int i = 0; i < 16; i++) {
    for (int c = 0; c < 4; c++) pixels[i][c] = static_cast<unsigned char>(palette[(indices >> (2 * i)) & 3][c]);
  }
  if (kind == 3) {
    for (int i = 0; i < 16; i++) pixels[i][3] = static_cast<unsigned char>(((block[i / 2] >> (4 * (i % 2))) & 15) * 17);
  }
  else if (kind == 5) {
    const int a = block[0], b = block[1];
    int alpha[8] = { a, b, 0, 0, 0, 0, 0, 255 };
    const int steps = a > b ? 7 : 5;
    for (int i = 1; i < steps; i++) alpha[i + 1] = ((steps - i) * a + i * b) / steps;
    const uint64_t bits = uint64_t(get_little(block + 2, 4)) | (uint64_t(get_little(block + 6, 2)) << 32);
    for (int i = 0; i < 16; i++) pixels[i][3] = static_cast<unsigned char>(alpha[(bits >> (3 * i)) & 7]);
  }
}

// The image starts at the offset, for files with several. The size is set to its number
// of bytes.
SbBool
read_dds(const Bytes & file, Volume & volume, std::string & problem, const size_t offset = 0, size_t * size = NULL)
{
  if (file.size() < 128) {
    problem = "it is too short";
    return FALSE;
  }
  const unsigned char * header = &file[4];
  const uint32_t flags = get_little(header + 4, 4);
  const uint32_t height = get_little(header + 8, 4);
  const uint32_t width = get_little(header + 12, 4);
  const uint32_t depth = (flags & 0x800000) ? get_little(header + 20, 4) : 1;
  const uint32_t limit = SHRT_MAX;
  if (width > limit || height > limit || depth > limit) {
    problem = "its size can not be used";
    return FALSE;
  }
  volume.size[0] = long(width);
  volume.size[1] = long(height);
  volume.size[2] = long(depth);
  const uint32_t format = get_little(header + 76, 4);
  const uint32_t bits = get_little(header + 84, 4);
  if (offset > file.size() - 128) {
    problem = "it has less data than its size needs";
    return FALSE;
  }
  const unsigned char * data = &file[0] + 128 + offset;
  const size_t available = file.size() - 128 - offset;

  if (format & 0x4) { // compressed
    const std::string code(reinterpret_cast<const char *>(header + 80), 4);
    const int kind = code == "DXT1" ? 1 : code == "DXT3" ? 3 : code == "DXT5" ? 5 : 0;
    if (!kind) {
      problem = "its compression is not supported";
      return FALSE;
    }
    volume.numcomponents = 4;
    if (!volume.isValid()) {
      problem = "its size can not be used";
      return FALSE;
    }
    const size_t columns = (width + 3) / 4, rows = (height + 3) / 4, length = kind == 1 ? 8 : 16;
    if (available < columns * rows * depth * length) {
      problem = "it has less data than its size needs";
      return FALSE;
    }
    if (size) *size = columns * rows * depth * length;
    volume.pixels.resize(volume.getNum());
    for (size_t z = 0; z < depth; z++) {
      for (size_t y = 0; y < rows; y++) {
        for (size_t x = 0; x < columns; x++) {
          unsigned char pixels[16][4];
          decode_block(data + ((z * rows + y) * columns + x) * length, kind, pixels);
          for (size_t i = 0; i < 16; i++) {
            const size_t px = x * 4 + i % 4, py = y * 4 + i / 4;
            if (px < width && py < height) memcpy(&volume.pixels[((z * height + py) * width + px) * 4], pixels[i], 4);
          }
        }
      }
    }
  }
  else {
    const SbBool color = (format & 0x40) != 0, alpha = (format & 0x3) != 0;
    const int pixelsize = int(bits / 8);
    if ((bits != 8 && bits != 16 && bits != 24 && bits != 32) || (!color && !alpha && !(format & 0x20000))) {
      problem = "its pixel format is not supported";
      return FALSE;
    }
    std::vector<uint32_t> masks;
    masks.push_back(get_little(header + 88, 4));
    if (color) {
      masks.push_back(get_little(header + 92, 4));
      masks.push_back(get_little(header + 96, 4));
    }
    if (alpha) masks.push_back(get_little(header + 100, 4));
    volume.numcomponents = int(masks.size());
    if (!volume.isValid()) {
      problem = "its size can not be used";
      return FALSE;
    }
    const size_t num = size_t(width) * height * depth;
    if (available / size_t(pixelsize) < num) {
      problem = "it has less data than its size needs";
      return FALSE;
    }
    if (size) *size = num * size_t(pixelsize);
    volume.pixels.resize(volume.getNum());
    for (size_t i = 0; i < num; i++) {
      const uint32_t pixel = get_little(data + i * size_t(pixelsize), pixelsize);
      for (size_t c = 0; c < masks.size(); c++) {
        const uint32_t mask = masks[c];
        unsigned char value = 255;
        if (mask) {
          int shift = 0;
          while (!((mask >> shift) & 1)) shift++;
          value = scale(double((pixel & mask) >> shift), 0.0, double(mask >> shift));
        }
        else if (!alpha || c + 1 < masks.size()) value = 0;
        volume.pixels[i * masks.size() + c] = value;
      }
    }
  }
  volume.flip();
  return TRUE;
}

// *************************************************************************
// DICOM, see parts 3, 5 and 10 of the standard

class Dicom {
public:
  Dicom(const Bytes & filearg) : file(filearg), pixels(NULL), numpixelbytes(0), encapsulated(FALSE) { }

  SbBool read(Volume & volume, std::string & problem);

private:
  struct Syntax {
    SbBool explicitvr, bigendian;
  };
  struct Element {
    uint32_t tag;
    std::string vr;
    size_t start, length;
    SbBool undefined; // the length
  };

  uint32_t get(const size_t position, const int size, const SbBool big) const {
    const unsigned char * p = &(*this->data)[position];
    uint32_t value = 0;
    for (int i = 0; i < size; i++) value |= uint32_t(p[big ? size - 1 - i : i]) << (8 * i);
    return value;
  }
  SbBool next(size_t & position, const Syntax & syntax, Element & element) const;
  SbBool skip(size_t & position, const Syntax & syntax, const int depth) const;
  SbBool parse(size_t position, const Syntax & syntax);
  std::string getText(const uint32_t tag) const;
  long getWhole(const uint32_t tag, const long standard) const;
  SbBool unpack(const Volume & volume, const int size, Bytes & result) const;

  const Bytes & file;
  const Bytes * data;
  std::map<uint32_t, std::string> values; // as bytes
  Syntax syntax;
  const unsigned char * pixels;
  size_t numpixelbytes;
  SbBool encapsulated;
};

// Reads the start of the element at the position, and moves that to its value.
SbBool
Dicom::next(size_t & position, const Syntax & s, Element & element) const
{
  const size_t size = this->data->size();
  if (position > size || size - position < 8) return FALSE;
  element.tag = (this->get(position, 2, s.bigendian) << 16) | this->get(position + 2, 2, s.bigendian);
  position += 4;
  uint32_t length;
  element.vr.clear();
  // Items have no type.
  if (s.explicitvr && (element.tag >> 16) != 0xfffe) {
    element.vr.assign(this->data->begin() + position, this->data->begin() + (position + 2));
    static const char longones[] = "OB OD OF OL OV OW SQ SV UC UN UR UT UV";
    if (strstr(longones, element.vr.c_str())) {
      if (size - position < 8) return FALSE;
      length = this->get(position + 4, 4, s.bigendian);
      position += 8;
    }
    else {
      length = this->get(position + 2, 2, s.bigendian);
      position += 4;
    }
  }
  else {
    length = this->get(position, 4, s.bigendian);
    position += 4;
  }
  element.start = position;
  element.undefined = length == 0xffffffffu;
  element.length = element.undefined ? 0 : length;
  return element.undefined || element.length <= size - position;
}

// Skips the items of an element with undefined length.
SbBool
Dicom::skip(size_t & position, const Syntax & s, const int depth) const
{
  if (depth > 32) return FALSE;
  Element element;
  while (this->next(position, s, element)) {
    if (element.tag == 0xfffee0ddu || element.tag == 0xfffee00du) return TRUE; // the end
    if (element.undefined) {
      // An item or a sequence. Those of unknown type are not explicit.
      const Syntax inner = { s.explicitvr && element.vr != "UN", s.bigendian };
      if (!this->skip(position, inner, depth + 1)) return FALSE;
    }
    else position += element.length;
  }
  return FALSE;
}

SbBool
Dicom::parse(size_t position, const Syntax & s)
{
  Element element;
  while (position < this->data->size() && this->next(position, s, element)) {
    if (element.tag == 0x7fe00010u) {
      this->pixels = &(*this->data)[0] + position;
      this->numpixelbytes = element.undefined ? this->data->size() - position : element.length;
      this->encapsulated = element.undefined;
      return TRUE;
    }
    if (element.undefined) {
      const Syntax inner = { s.explicitvr && element.vr != "UN", s.bigendian };
      if (!this->skip(position, inner, 0)) return FALSE;
      continue;
    }
    if (element.length <= 256) {
      this->values[element.tag].assign(this->data->begin() + position, this->data->begin() + (position + element.length));
    }
    position += element.length;
  }
  return FALSE;
}

std::string
Dicom::getText(const uint32_t tag) const
{
  const std::map<uint32_t, std::string>::const_iterator it = this->values.find(tag);
  if (it == this->values.end()) return std::string();
  const size_t end = it->second.find_last_not_of(std::string(" \0", 2));
  return end == std::string::npos ? std::string() : it->second.substr(0, end + 1);
}

long
Dicom::getWhole(const uint32_t tag, const long standard) const
{
  const std::map<uint32_t, std::string>::const_iterator it = this->values.find(tag);
  if (it == this->values.end() || it->second.size() < 2) return standard;
  const unsigned char a = static_cast<unsigned char>(it->second[0]), b = static_cast<unsigned char>(it->second[1]);
  return this->syntax.bigendian ? (a << 8) | b : (b << 8) | a;
}

// Reads images compressed by run lengths.
SbBool
Dicom::unpack(const Volume & volume, const int size, Bytes & result) const
{
  const size_t frame = size_t(volume.size[0]) * size_t(volume.size[1]);
  const size_t numplanes = size_t(volume.numcomponents) * size_t(size);
  result.assign(volume.getNum() * size_t(size), 0);
  const Syntax s = { FALSE, FALSE };
  size_t position = size_t(this->pixels - &(*this->data)[0]);
  Element item;
  if (!this->next(position, s, item) || item.undefined) return FALSE; // where the frames start
  position += item.length;
  for (size_t z = 0; z < size_t(volume.size[2]); z++) {
    if (!this->next(position, s, item) || item.tag != 0xfffee000u || item.undefined || item.length < 64) return FALSE;
    const unsigned char * bytes = &(*this->data)[item.start];
    if (get_little(bytes, 4) != numplanes) return FALSE;
    if (numplanes > 15) return FALSE;
    for (size_t plane = 0; plane < numplanes; plane++) {
      size_t from = get_little(bytes + 4 + plane * 4, 4);
      const size_t end = plane + 1 < numplanes ? std::min(size_t(get_little(bytes + 8 + plane * 4, 4)), item.length) : item.length;
      // The first plane has the highest bytes, and they become little endian.
      const size_t component = plane / size_t(size), byte = size_t(size) - 1 - plane % size_t(size);
      size_t to = 0;
      while (to < frame && from < end) {
        const int code = static_cast<signed char>(bytes[from++]);
        if (code == -128) continue;
        const size_t count = size_t(code >= 0 ? code + 1 : 1 - code);
        for (size_t i = 0; i < count && to < frame; i++, to++) {
          const size_t source = code >= 0 ? from + i : from;
          if (source >= end) return FALSE;
          result[((z * frame + to) * size_t(volume.numcomponents) + component) * size_t(size) + byte] = bytes[source];
        }
        from += code >= 0 ? count : 1;
      }
      if (to < frame) return FALSE;
    }
    position += item.length;
  }
  return TRUE;
}

SbBool
Dicom::read(Volume & volume, std::string & problem)
{
  this->data = &this->file;
  const Syntax meta = { TRUE, FALSE };
  size_t position = 132;
  Element element;
  std::string name;
  for (;;) {
    const size_t start = position;
    if (!this->next(position, meta, element) || (element.tag >> 16) != 2 || element.undefined) {
      position = start; // the first element after this group
      break;
    }
    position += element.length;
    if (element.tag != 0x00020010u) continue;
    name.assign(this->file.begin() + element.start, this->file.begin() + position);
    name = name.substr(0, name.find_last_not_of(std::string(" \0", 2)) + 1);
  }

  const std::string prefix = "1.2.840.10008.1.2";
  this->syntax.explicitvr = name != prefix;
  this->syntax.bigendian = name == prefix + ".2";
  const SbBool runs = name == prefix + ".5";
  if (name != prefix && name != prefix + ".1" && name != prefix + ".2" && !runs) {
    problem = "the transfer syntax " + name + " is not supported";
    return FALSE;
  }
  if (!this->parse(position, this->syntax)) {
    problem = "it has no image";
    return FALSE;
  }

  volume.size[0] = this->getWhole(0x00280011u, 0);
  volume.size[1] = this->getWhole(0x00280010u, 0);
  const std::string frames = this->getText(0x00280008u);
  volume.size[2] = frames.empty() ? 1 : strtol(frames.c_str(), NULL, 10);
  volume.numcomponents = int(this->getWhole(0x00280002u, 1));
  const std::string kind = this->getText(0x00280004u);
  const long allocated = this->getWhole(0x00280100u, 8);
  const long stored = this->getWhole(0x00280101u, allocated);
  if (!volume.isValid()) {
    problem = "its size can not be used";
    return FALSE;
  }
  if ((kind != "MONOCHROME1" && kind != "MONOCHROME2" && kind != "RGB") ||
      (allocated != 8 && allocated != 16 && allocated != 32) || stored < 1 || stored > allocated) {
    problem = "images of the type " + kind + " with this number of bits are not supported";
    return FALSE;
  }

  Format format;
  format.size = int(allocated / 8);
  format.bigendian = this->syntax.bigendian && !runs;
  const size_t num = volume.getNum();
  Bytes unpacked;
  const unsigned char * bytes = this->pixels;
  if (runs) {
    if (!this->encapsulated || !this->unpack(volume, format.size, unpacked)) {
      problem = "its compressed data is not valid";
      return FALSE;
    }
    bytes = &unpacked[0];
  }
  else if (this->encapsulated || this->numpixelbytes / size_t(format.size) < num) {
    problem = "it has less data than its size needs";
    return FALSE;
  }

  const SbBool planes = !runs && volume.numcomponents > 1 && this->getWhole(0x00280006u, 0) == 1;
  const SbBool issigned = this->getWhole(0x00280103u, 0) == 1;
  const std::string slopetext = this->getText(0x00281053u);
  const double slope = slopetext.empty() ? 1.0 : strtod(slopetext.c_str(), NULL);
  const double intercept = strtod(this->getText(0x00281052u).c_str(), NULL);
  const size_t frame = size_t(volume.size[0]) * size_t(volume.size[1]);
  const size_t numcomponents = size_t(volume.numcomponents);
  const uint32_t mask = stored == 32 ? 0xffffffffu : (1u << stored) - 1;
  const uint32_t sign = 1u << (stored - 1);
  const auto get = [&](size_t i) -> double {
    if (planes) {
      const size_t pixel = i / numcomponents, z = pixel / frame;
      i = (z * numcomponents + i % numcomponents) * frame + pixel % frame;
    }
    // Other bits can be used for something else.
    const uint32_t bits = uint32_t(format.get(bytes + i * size_t(format.size))) & mask;
    const double value = issigned && (bits & sign) ? double(bits) - 2.0 * double(sign) : double(bits);
    return value * slope + intercept;
  };

  double lowest = 0.0, highest = 0.0;
  const std::string center = this->getText(0x00281050u), width = this->getText(0x00281051u);
  if (numcomponents == 1 && !center.empty() && !width.empty()) {
    // The range which is best to look at.
    const double c = strtod(center.c_str(), NULL), w = strtod(width.c_str(), NULL);
    if (w > 1.0) {
      lowest = c - 0.5 - (w - 1.0) / 2.0;
      highest = lowest + w - 1.0;
    }
  }
  else if (numcomponents > 1 || (stored == 8 && !issigned && slope == 1.0 && intercept == 0.0)) highest = double(mask);
  set_pixels(volume, get, lowest, highest);
  if (kind == "MONOCHROME1") {
    for (size_t i = 0; i < num; i++) volume.pixels[i] = static_cast<unsigned char>(255 - volume.pixels[i]);
  }
  volume.flip();
  return TRUE;
}

} // namespace

SbBool
SoX3DVolumeFile::read(const char * filename, SbImage & image, std::string & problem)
{
  problem.clear();
  Bytes file;
  if (!read_file(filename, file) || file.size() < 8) return FALSE;

  Volume volume;
  SbBool ok;
  if (memcmp(&file[0], "NRRD000", 7) == 0) ok = read_nrrd(filename, file, volume, problem);
  else if (memcmp(&file[0], "DDS ", 4) == 0) ok = read_dds(file, volume, problem);
  else if (file.size() > 140 && memcmp(&file[128], "DICM", 4) == 0) ok = Dicom(file).read(volume, problem);
  else ok = read_vol(file, volume, problem);
  if (!ok) return FALSE;
  image.setValue(SbVec3s(short(volume.size[0]), short(volume.size[1]), short(volume.size[2])), volume.numcomponents,
                 &volume.pixels[0]);
  return TRUE;
}

SbBool
SoX3DVolumeFile::readCube(const char * filename, SbImage images[6], std::string & problem)
{
  problem.clear();
  Bytes file;
  if (!read_file(filename, file)) return FALSE;
  if (file.size() < 128 || memcmp(&file[0], "DDS ", 4) != 0) {
    problem = "it is not a DDS file";
    return FALSE;
  }
  const unsigned char * header = &file[4];
  const uint32_t kind = get_little(header + 108, 4);
  if (!(kind & 0x200) || (kind & 0xfc00) != 0xfc00) {
    problem = "it does not have the six sides of a cube";
    return FALSE;
  }
  const SbBool mipmaps = (get_little(header + 4, 4) & 0x20000) != 0;
  const uint32_t numlevels = mipmaps ? SbMax(get_little(header + 24, 4), uint32_t(1)) : 1;
  const uint32_t height = get_little(header + 8, 4), width = get_little(header + 12, 4);
  const SbBool compressed = (get_little(header + 76, 4) & 0x4) != 0;

  size_t offset = 0;
  for (int i = 0; i < 6; i++) {
    Volume volume;
    size_t size = 0;
    if (!read_dds(file, volume, problem, offset, &size)) return FALSE;
    images[i].setValue(SbVec2s(short(volume.size[0]), short(volume.size[1])), volume.numcomponents, &volume.pixels[0]);
    offset += size;
    // The smaller images are not used. The size of a pixel, or of a block with 4 x 4, is
    // the same for all of them.
    const size_t block = compressed ? 4 : 1;
    const size_t bytes = size / (((width + block - 1) / block) * ((height + block - 1) / block));
    for (uint32_t level = 1; level < numlevels && level < 16; level++) {
      const size_t w = SbMax(width >> level, uint32_t(1)), h = SbMax(height >> level, uint32_t(1));
      offset += ((w + block - 1) / block) * ((h + block - 1) / block) * bytes;
    }
  }
  return TRUE;
}

#endif // HAVE_X3D
