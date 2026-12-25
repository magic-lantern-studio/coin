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

#include "x3d/SoX3DFieldValueP.h"

#include <cfloat>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

#include <Inventor/SbDPMatrix.h>
#include <Inventor/SbImage.h>
#include <Inventor/SbMatrix.h>
#include <Inventor/SbRotation.h>
#include <Inventor/SbString.h>
#include <Inventor/X3Dfields/SoMFImage.h>
#include <Inventor/X3Dfields/SoMFMatrix3d.h>
#include <Inventor/X3Dfields/SoMFMatrix3f.h>
#include <Inventor/X3Dfields/SoMFMatrix4d.h>
#include <Inventor/X3Dfields/SoSFMatrix3d.h>
#include <Inventor/X3Dfields/SoSFMatrix3f.h>
#include <Inventor/X3Dfields/SoSFMatrix4d.h>
#include <Inventor/fields/SoMFBool.h>
#include <Inventor/fields/SoMFColor.h>
#include <Inventor/fields/SoMFColorRGBA.h>
#include <Inventor/fields/SoMFDouble.h>
#include <Inventor/fields/SoMFFloat.h>
#include <Inventor/fields/SoMFInt32.h>
#include <Inventor/fields/SoMFMatrix.h>
#include <Inventor/fields/SoMFRotation.h>
#include <Inventor/fields/SoMFString.h>
#include <Inventor/fields/SoMFTime.h>
#include <Inventor/fields/SoMFVec2d.h>
#include <Inventor/fields/SoMFVec2f.h>
#include <Inventor/fields/SoMFVec3d.h>
#include <Inventor/fields/SoMFVec3f.h>
#include <Inventor/fields/SoMFVec4d.h>
#include <Inventor/fields/SoMFVec4f.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFColor.h>
#include <Inventor/fields/SoSFColorRGBA.h>
#include <Inventor/fields/SoSFDouble.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFImage.h>
#include <Inventor/fields/SoSFInt32.h>
#include <Inventor/fields/SoSFMatrix.h>
#include <Inventor/fields/SoSFRotation.h>
#include <Inventor/fields/SoSFString.h>
#include <Inventor/fields/SoSFTime.h>
#include <Inventor/fields/SoSFVec2d.h>
#include <Inventor/fields/SoSFVec2f.h>
#include <Inventor/fields/SoSFVec3d.h>
#include <Inventor/fields/SoSFVec3f.h>
#include <Inventor/fields/SoSFVec4d.h>
#include <Inventor/fields/SoSFVec4f.h>

// Adds the numbers of a single value, or of all values, if the field has the type.

template <class Single, class Multiple, class Function> static SbBool
for_each(const SoField & field, const Function & function)
{
  if (field.isOfType(Single::getClassTypeId())) {
    function(static_cast<const Single &>(field).getValue());
    return TRUE;
  }
  if (!field.isOfType(Multiple::getClassTypeId())) return FALSE;
  const Multiple & values = static_cast<const Multiple &>(field);
  const int num = values.getNum();
  for (int i = 0; i < num; i++) function(values[i]);
  return TRUE;
}

template <class Single, class Multiple, int NUM> static SbBool
add_vectors(const SoField & field, std::vector<double> & numbers, size_t & width)
{
  width = NUM;
  return for_each<Single, Multiple>(field, [&](const decltype(static_cast<const Single &>(field).getValue()) & value) {
      for (int i = 0; i < NUM; i++) numbers.push_back(value[i]);
    });
}

template <class Single, class Multiple, class Matrix, int SIZE> static SbBool
add_matrices(const SoField & field, std::vector<double> & numbers, size_t & width)
{
  width = SIZE * SIZE;
  return for_each<Single, Multiple>(field, [&](const Matrix & value) {
      for (int i = 0; i < SIZE * SIZE; i++) numbers.push_back(value[i / SIZE][i % SIZE]);
    });
}

SoX3DFieldValue::SoX3DFieldValue(const std::vector<std::string> & values)
  : type(STRINGS), multiple(TRUE), image(FALSE), width(1), strings(values), scale(1.0), rotation(FALSE)
{
}

SoX3DFieldValue::SoX3DFieldValue(const SoField & field, const SbBool isangle, const double factor,
                                 const Report & report)
  : type(FLOATS), multiple(field.isOfType(SoMField::getClassTypeId())), image(FALSE), width(1),
    scale(isangle ? factor : 1.0), rotation(FALSE)
{
  std::vector<double> & v = this->numbers;
  if (for_each<SoSFString, SoMFString>(field, [&](const SbString & text) {
        this->strings.push_back(clean(text.getString(), report));
      })) {
    this->type = STRINGS;
    return;
  }
  if (for_each<SoSFBool, SoMFBool>(field, [&](const SbBool value) { v.push_back(value ? 1.0 : 0.0); })) {
    this->type = BOOLEANS;
    return;
  }
  if (for_each<SoSFInt32, SoMFInt32>(field, [&](const int32_t value) { v.push_back(value); })) {
    this->type = INTEGERS;
    return;
  }
  if (field.isOfType(SoSFImage::getClassTypeId())) {
    SbVec2s size;
    int components;
    const unsigned char * bytes = static_cast<const SoSFImage &>(field).getValue(size, components);
    this->addImage(bytes, size[0], size[1], components);
    return;
  }
  if (field.isOfType(SoMFImage::getClassTypeId())) {
    const SoMFImage & images = static_cast<const SoMFImage &>(field);
    this->type = INTEGERS;
    this->image = TRUE;
    for (int i = 0; i < images.getNum(); i++) {
      SbVec2s size;
      int components;
      const unsigned char * bytes = images[i].getValue(size, components);
      this->addImage(bytes, size[0], size[1], components);
    }
    return;
  }

  if (for_each<SoSFRotation, SoMFRotation>(field, [&](const SbRotation & value) { this->addRotation(value.getValue()); })) {
    this->rotation = TRUE;
    this->width = 4;
  }
  else if (for_each<SoSFFloat, SoMFFloat>(field, [&](const float value) { v.push_back(value); })) { }
  else if (add_vectors<SoSFVec3f, SoMFVec3f, 3>(field, v, this->width) ||
           add_vectors<SoSFVec2f, SoMFVec2f, 2>(field, v, this->width) ||
           add_vectors<SoSFVec4f, SoMFVec4f, 4>(field, v, this->width) ||
           add_vectors<SoSFColor, SoMFColor, 3>(field, v, this->width) ||
           add_vectors<SoSFColorRGBA, SoMFColorRGBA, 4>(field, v, this->width) ||
           add_matrices<SoSFMatrix, SoMFMatrix, SbMatrix, 4>(field, v, this->width) ||
           add_matrices<SoSFMatrix3f, SoMFMatrix3f, SbMatrix3f, 3>(field, v, this->width)) { }
  else {
    this->type = DOUBLES;
    if (add_vectors<SoSFVec3d, SoMFVec3d, 3>(field, v, this->width) ||
        add_vectors<SoSFVec2d, SoMFVec2d, 2>(field, v, this->width) ||
        add_vectors<SoSFVec4d, SoMFVec4d, 4>(field, v, this->width) ||
        add_matrices<SoSFMatrix4d, SoMFMatrix4d, SbDPMatrix, 4>(field, v, this->width) ||
        add_matrices<SoSFMatrix3d, SoMFMatrix3d, SbMatrix3d, 3>(field, v, this->width)) { }
    else {
      this->width = 1;
      if (!for_each<SoSFTime, SoMFTime>(field, [&](const SbTime & value) { v.push_back(value.getValue()); })) {
        (void) for_each<SoSFDouble, SoMFDouble>(field, [&](const double value) { v.push_back(value); });
      }
    }
  }
  SbBool valid = TRUE;
  for (size_t i = 0; i < v.size(); i++) {
    if (std::fabs(v[i]) <= DBL_MAX) continue;
    v[i] = 0.0;
    valid = FALSE;
  }
  if (!valid) report("A number is infinite or not a number, which X3D does not have. It is written as 0.");
}

SbBool
SoX3DFieldValue::isScaled(const size_t index) const
{
  return this->scale != 1.0 && (!this->rotation || index % 4 == 3);
}

std::string
SoX3DFieldValue::getNumber(const size_t index) const
{
  const double value = this->numbers[index];
  if (this->type == INTEGERS) {
    char buffer[32];
    // Pixels, after the size of the image, are not negative.
    if (this->image && index % this->width >= 3) snprintf(buffer, sizeof(buffer), "0x%x", static_cast<unsigned int>(value));
    else snprintf(buffer, sizeof(buffer), "%d", static_cast<int>(value));
    return buffer;
  }
  return toText(value, this->type == FLOATS, this->isScaled(index) ? this->scale : 1.0);
}

std::string
SoX3DFieldValue::toString(void) const
{
  if (this->type == STRINGS && !this->multiple) return this->strings[0];
  std::string text;
  for (size_t i = 0; i < this->getSize(); i++) {
    if (i > 0) text += ' ';
    if (this->type == STRINGS) text += quote(this->strings[i]);
    else if (this->type == BOOLEANS) text += this->numbers[i] ? "true" : "false";
    else text += this->getNumber(i);
  }
  return text;
}

SbBool
SoX3DFieldValue::hasExactFloats(void) const
{
  if (!this->rotation && this->scale == 1.0) return TRUE;
  for (size_t i = 0; i < this->numbers.size(); i++) {
    if (toText(static_cast<float>(this->getFileNumber(i)), TRUE) != this->getNumber(i)) return FALSE;
  }
  return TRUE;
}

std::string
SoX3DFieldValue::toText(const double number, const SbBool single, const double scale)
{
  char buffer[64];
  if (scale == 1.0 && std::fabs(number) < 1e6 && number == std::floor(number) &&
      !(number == 0.0 && std::signbit(number))) {
    snprintf(buffer, sizeof(buffer), "%d", static_cast<int>(number));
    return buffer;
  }
  // More digits than are needed for one number can be needed because of the scale.
  const double value = number / scale;
  const int last = single && scale == 1.0 ? 9 : 17;
  for (int digits = single ? 6 : 15; digits <= last; digits++) {
    snprintf(buffer, sizeof(buffer), "%.*g", digits, value);
    const double result = strtod(buffer, NULL) * scale;
    if (single ? static_cast<float>(result) == static_cast<float>(number) : result == number) break;
  }
  return buffer;
}

// The axis and angle do not have to be those the rotation was made from. They are
// the ones with the fewest digits for which it is the same.
void
SoX3DFieldValue::addRotation(const float * q)
{
  const double length = std::sqrt(double(q[0]) * q[0] + double(q[1]) * q[1] + double(q[2]) * q[2]);
  double values[4] = { 0.0, 0.0, 1.0, 2.0 * std::atan2(length, double(q[3])) };
  if (length > 0.0) {
    for (int i = 0; i < 3; i++) values[i] = q[i] / length;
    for (int digits = 2; digits <= 9; digits++) {
      double rounded[4];
      for (int i = 0; i < 4; i++) {
        char buffer[64];
        snprintf(buffer, sizeof(buffer), "%.*g", digits, values[i]);
        rounded[i] = strtod(buffer, NULL);
      }
      const SbVec3f axis(static_cast<float>(rounded[0]), static_cast<float>(rounded[1]), static_cast<float>(rounded[2]));
      const SbRotation rotation(axis, static_cast<float>(rounded[3]));
      const float * r = rotation.getValue();
      if (r[0] != q[0] || r[1] != q[1] || r[2] != q[2] || r[3] != q[3]) continue;
      for (int i = 0; i < 4; i++) values[i] = rounded[i];
      break;
    }
  }
  for (int i = 0; i < 4; i++) this->numbers.push_back(static_cast<float>(values[i]));
}

void
SoX3DFieldValue::addImage(const unsigned char * bytes, const int columns, const int rows, const int components)
{
  this->type = INTEGERS;
  this->image = TRUE;
  const size_t num = bytes && components > 0 ? size_t(columns) * rows : 0;
  // This is only used for a single image, as others can have another size.
  this->width = num + 3;
  this->numbers.push_back(num ? columns : 0);
  this->numbers.push_back(num ? rows : 0);
  this->numbers.push_back(num ? components : 0);
  for (size_t i = 0; i < num; i++) {
    uint32_t pixel = 0;
    for (int j = 0; j < components; j++) pixel = (pixel << 8) | *bytes++;
    this->numbers.push_back(pixel);
  }
}

std::string
SoX3DFieldValue::quote(const std::string & text)
{
  std::string result = "\"";
  for (size_t i = 0; i < text.length(); i++) {
    if (text[i] == '"' || text[i] == '\\') result += '\\';
    result += text[i];
  }
  return result + "\"";
}

// Returns the length of the UTF-8 character, or 0 if it is not valid.
static size_t
get_character(const std::string & text, const size_t pos, uint32_t & code)
{
  const unsigned char first = static_cast<unsigned char>(text[pos]);
  code = first;
  if (first < 0x80) return 1;
  const size_t length = first >= 0xf0 ? 4 : first >= 0xe0 ? 3 : 2;
  if (first < 0xc2 || first > 0xf4 || pos + length > text.length()) return 0;
  code = first & (0x7f >> length);
  for (size_t i = 1; i < length; i++) {
    const unsigned char next = static_cast<unsigned char>(text[pos + i]);
    if ((next & 0xc0) != 0x80) return 0;
    code = (code << 6) | (next & 0x3f);
  }
  static const uint32_t smallest[] = { 0, 0, 0x80, 0x800, 0x10000 };
  if (code < smallest[length] || code > 0x10ffff || (code >= 0xd800 && code <= 0xdfff)) return 0;
  return length;
}

std::string
SoX3DFieldValue::clean(const std::string & text, const Report & report)
{
  uint32_t code;
  SbBool valid = TRUE;
  for (size_t i = 0; i < text.length() && valid; ) {
    const size_t length = get_character(text, i, code);
    if (length == 0) valid = FALSE;
    i += length;
  }
  std::string result;
  SbBool removed = FALSE;
  for (size_t i = 0; i < text.length(); ) {
    const size_t length = valid ? get_character(text, i, code) : 1;
    if (!valid) code = static_cast<unsigned char>(text[i]);
    if ((code < 0x20 && code != '\t' && code != '\n' && code != '\r') || code == 0xfffe || code == 0xffff) removed = TRUE;
    else if (valid) result.append(text, i, length);
    else if (code < 0x80) result += text[i];
    else {
      // Most likely it is from a file with ISO 8859-1.
      result += static_cast<char>(0xc0 | (code >> 6));
      result += static_cast<char>(0x80 | (code & 0x3f));
    }
    i += length;
  }
  if (!valid) report("A string is not valid UTF-8, and is taken as ISO 8859-1.");
  if (removed) report("There are control characters in a string which X3D does not allow. They are left out.");
  return result;
}

#endif // HAVE_X3D
