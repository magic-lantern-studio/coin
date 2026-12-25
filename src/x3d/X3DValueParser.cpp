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

#include "x3d/SoX3DValueParserP.h"

#include <cerrno>
#include <cfloat>
#include <cmath>
#include <cstdlib>
#include <cstring>

#include <Inventor/SbDPMatrix.h>
#include <Inventor/SbImage.h>
#include <Inventor/SbMatrix.h>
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

#include "tidbitsp.h"

SoX3DValueParser::SoX3DValueParser(const char * text, size_t length, Encoding type)
  : pos(text), end(text + length), encoding(type), line(1), opencomment(FALSE)
{
}

SbBool
SoX3DValueParser::skipSpace(void)
{
  while (this->pos < this->end) {
    const char c = *this->pos;
    if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == ',') this->next();
    else if (c == '#' && this->encoding == CLASSIC) {
      if (this->end - this->pos >= 3 && this->pos[1] == '/' && this->pos[2] == '*') {
        this->pos += 3;
        while (this->end - this->pos >= 3 &&
               !(this->pos[0] == '*' && this->pos[1] == '/' && this->pos[2] == '#')) this->next();
        if (this->end - this->pos < 3) {
          this->pos = this->end;
          this->opencomment = TRUE;
          return FALSE;
        }
        this->pos += 3;
      }
      else {
        while (this->pos < this->end && *this->pos != '\n' && *this->pos != '\r') this->pos++;
      }
    }
    else return TRUE;
  }
  return FALSE;
}

SbBool
SoX3DValueParser::isDelimiter(const char * c) const
{
  return c >= this->end || strchr(" \t\r\n,#[]{}\"", *c) != NULL;
}

SbBool
SoX3DValueParser::fail(const std::string & message)
{
  if (this->error.empty()) this->error = message;
  return FALSE;
}

// The next characters, for messages.
std::string
SoX3DValueParser::getToken(void) const
{
  if (this->pos >= this->end) return this->encoding == CLASSIC ? "the end of the file" : "the end of the value";
  const char * last = this->pos + 1;
  while (last < this->end && last - this->pos < 40 && !this->isDelimiter(last)) last++;
  return "\"" + std::string(this->pos, last) + "\"";
}

SbBool
SoX3DValueParser::readId(std::string & id)
{
  (void) this->skipSpace();
  const char * start = this->pos;
  const char * c = start;
  for (; c < this->end; c++) {
    const unsigned char u = static_cast<unsigned char>(*c);
    if (u <= 0x20 || u == 0x7f || strchr("\"#',.:[\\]{}", u)) break;
    if (c == start && ((u >= '0' && u <= '9') || u == '+' || u == '-')) break;
  }
  if (c == start) return this->fail("Expected a name instead of " + this->getToken());
  id.assign(start, c);
  this->pos = c;
  return TRUE;
}

// Reads a number in the syntax of the standard, which does not have the names
// for infinity and so on that strtod() accepts.
SbBool
SoX3DValueParser::readDouble(double & value)
{
  (void) this->skipSpace();
  const char * c = this->pos;
  SbBool negative = FALSE;
  if (c < this->end && (*c == '+' || *c == '-')) negative = *c++ == '-';
  uint64_t mantissa = 0;
  int numdigits = 0, significant = 0, exponent = 0;
  for (SbBool fraction = FALSE; c < this->end; c++) {
    if (*c == '.' && !fraction) fraction = TRUE;
    else if (*c >= '0' && *c <= '9') {
      numdigits++;
      if (significant || *c != '0') significant++;
      if (significant <= 18) {
        mantissa = mantissa * 10 + (*c - '0');
        if (fraction) exponent--;
      }
    }
    else break;
  }
  if (numdigits && c < this->end && (*c == 'e' || *c == 'E')) {
    const char * e = c + 1;
    SbBool minus = FALSE;
    if (e < this->end && (*e == '+' || *e == '-')) minus = *e++ == '-';
    int number = 0;
    const char * first = e;
    for (; e < this->end && *e >= '0' && *e <= '9'; e++) {
      if (number < 100000) number = number * 10 + (*e - '0');
    }
    if (e == first) numdigits = 0;
    exponent += minus ? -number : number;
    c = e;
  }
  if (!numdigits || !this->isDelimiter(c)) {
    return this->fail("Expected a number instead of " + this->getToken());
  }

  static const double powers[] = {
    1e0, 1e1, 1e2, 1e3, 1e4, 1e5, 1e6, 1e7, 1e8, 1e9, 1e10, 1e11, 1e12,
    1e13, 1e14, 1e15, 1e16, 1e17, 1e18, 1e19, 1e20, 1e21, 1e22
  };
  if (significant <= 18 && mantissa < (uint64_t(1) << 53) && exponent >= -22 && exponent <= 22) {
    // Both numbers are exact, so the result is correctly rounded.
    value = double(mantissa);
    value = exponent < 0 ? value / powers[-exponent] : value * powers[exponent];
    if (negative) value = -value;
  }
  else {
    const std::string text(this->pos, c);
    cc_string locale;
    const SbBool changed = coin_locale_set_portable(&locale);
    value = strtod(text.c_str(), NULL);
    if (changed) coin_locale_reset(&locale);
    if (std::fabs(value) > DBL_MAX) return this->fail("The number " + text + " is too large");
  }
  this->pos = c;
  return TRUE;
}

// Hexadecimal values can use all 32 bits.
SbBool
SoX3DValueParser::readInteger(int64_t & value)
{
  (void) this->skipSpace();
  const char * c = this->pos;
  SbBool negative = FALSE;
  if (c < this->end && (*c == '+' || *c == '-')) negative = *c++ == '-';
  int base = 10;
  if (this->end - c > 2 && c[0] == '0' && (c[1] == 'x' || c[1] == 'X')) {
    base = 16;
    c += 2;
  }
  const char * first = c;
  int64_t number = 0;
  for (; c < this->end; c++) {
    int digit;
    if (*c >= '0' && *c <= '9') digit = *c - '0';
    else if (base == 16 && *c >= 'a' && *c <= 'f') digit = *c - 'a' + 10;
    else if (base == 16 && *c >= 'A' && *c <= 'F') digit = *c - 'A' + 10;
    else break;
    if (number <= int64_t(0xffffffffu)) number = number * base + digit;
  }
  if (c == first || !this->isDelimiter(c)) {
    return this->fail("Expected an integer instead of " + this->getToken());
  }
  if (number > int64_t(0xffffffffu)) return this->fail("The number " + this->getToken() + " is too large");
  value = negative ? -number : number;
  this->pos = c;
  return TRUE;
}

SbBool
SoX3DValueParser::readBool(SbBool & value)
{
  (void) this->skipSpace();
  const char * c = this->pos;
  while (!this->isDelimiter(c)) c++;
  const std::string text(this->pos, c);
  // Upper case is not correct in XML files, but the meaning is clear.
  if (text == "TRUE" || (this->encoding == XML && text == "true")) value = TRUE;
  else if (text == "FALSE" || (this->encoding == XML && text == "false")) value = FALSE;
  else {
    return this->fail(std::string("Expected ") + (this->encoding == XML ? "true or false" : "TRUE or FALSE") +
                      " instead of " + this->getToken());
  }
  this->pos = c;
  return TRUE;
}

SbBool
SoX3DValueParser::readString(std::string & value)
{
  value.clear();
  if (!this->skipSpace() || *this->pos != '"') {
    return this->fail("Expected a string in quotes instead of " + this->getToken());
  }
  this->next();
  while (this->pos < this->end && *this->pos != '"') {
    if (*this->pos == '\\' && this->pos + 1 < this->end &&
        (this->pos[1] == '"' || this->pos[1] == '\\')) this->next();
    if (*this->pos == '\0') return this->fail("There is a null character in a string");
    value += *this->pos;
    this->next();
  }
  if (this->pos >= this->end) return this->fail("There is no quote at the end of a string");
  this->next();
  return TRUE;
}

// Calls a function for each value, with brackets around them if there are.
template <class Read> SbBool
SoX3DValueParser::readValues(const SbBool multiple, const Read & read)
{
  if (!multiple) return read();
  if (this->encoding == XML) {
    while (this->skipSpace()) {
      if (!read()) return FALSE;
    }
    return TRUE;
  }
  (void) this->skipSpace();
  if (this->peek() != '[') return read();
  this->next();
  while (this->skipSpace() && *this->pos != ']') {
    if (!read()) return FALSE;
  }
  if (this->pos >= this->end) return this->fail("Expected \"]\" instead of the end of the file");
  this->next();
  return TRUE;
}

SbBool
SoX3DValueParser::readImage(SoField * field)
{
  int64_t header[3];
  for (int i = 0; i < 3; i++) {
    if (!this->readInteger(header[i])) return FALSE;
    if (header[i] < 0 || header[i] > (i == 2 ? 4 : 32767)) return this->fail("The size of an image is not valid");
  }
  const int components = int(header[2]);
  const int64_t numpixels = components ? header[0] * header[1] : 0;
  std::vector<unsigned char> bytes;
  for (int64_t i = 0; i < numpixels; i++) {
    int64_t pixel;
    if (!this->readInteger(pixel)) return FALSE;
    for (int j = components - 1; j >= 0; j--) {
      bytes.push_back(static_cast<unsigned char>((pixel >> (j * 8)) & 0xff));
    }
  }
  if (field && field->isOfType(SoSFImage::getClassTypeId())) {
    SoSFImage * image = static_cast<SoSFImage *>(field);
    if (bytes.empty()) image->setValue(SbVec2s(0, 0), 0, NULL);
    else image->setValue(SbVec2s(short(header[0]), short(header[1])), components, &bytes[0]);
  }
  else if (field && field->isOfType(SoMFImage::getClassTypeId())) {
    SoMFImage * images = static_cast<SoMFImage *>(field);
    SbImage image;
    if (!bytes.empty()) image.setValue(SbVec2s(short(header[0]), short(header[1])), components, &bytes[0]);
    images->set1Value(images->getNum(), image);
  }
  return TRUE;
}

// Functions which set a field from numbers, if it has the right type.

template <class Field, class Value, class Number, int NUM> static SbBool
set_single(SoField * field, const std::vector<double> & numbers)
{
  if (!field->isOfType(Field::getClassTypeId())) return FALSE;
  Number v[NUM];
  for (int i = 0; i < NUM; i++) v[i] = static_cast<Number>(numbers[i]);
  static_cast<Field *>(field)->setValue(Value(v));
  return TRUE;
}

template <class Field, class Value, class Number, int NUM> static SbBool
set_multiple(SoField * field, const std::vector<double> & numbers)
{
  if (!field->isOfType(Field::getClassTypeId())) return FALSE;
  Field * mfield = static_cast<Field *>(field);
  const int num = int(numbers.size() / NUM);
  mfield->setNum(num);
  Value * values = mfield->startEditing();
  for (int i = 0; i < num; i++) {
    Number v[NUM];
    for (int j = 0; j < NUM; j++) v[j] = static_cast<Number>(numbers[size_t(i) * NUM + j]);
    values[i] = Value(v);
  }
  mfield->finishEditing();
  return TRUE;
}

// So that the functions can be used for single numbers.
template <class Type, class Number> struct Scalar {
  Scalar(const Number * v) : value(Type(v[0])) { }
  operator Type(void) const { return this->value; }
  Type value;
};

template <class Field, class Type> static SbBool
set_scalars(SoField * field, const std::vector<double> & numbers)
{
  if (!field->isOfType(Field::getClassTypeId())) return FALSE;
  Field * mfield = static_cast<Field *>(field);
  mfield->setNum(int(numbers.size()));
  Type * values = mfield->startEditing();
  for (size_t i = 0; i < numbers.size(); i++) values[i] = Type(numbers[i]);
  mfield->finishEditing();
  return TRUE;
}

// For one or several matrices, where a row is after the other.
template <class Single, class Multiple, class Matrix, class Number, int SIZE> static SbBool
set_matrices(SoField * field, const std::vector<double> & numbers)
{
  const SbBool multiple = field->isOfType(Multiple::getClassTypeId());
  if (!multiple && !field->isOfType(Single::getClassTypeId())) return FALSE;
  const size_t num = numbers.size() / (SIZE * SIZE);
  std::vector<Matrix> matrices(num);
  for (size_t i = 0; i < num; i++) {
    for (int j = 0; j < SIZE * SIZE; j++) {
      matrices[i][j / SIZE][j % SIZE] = static_cast<Number>(numbers[i * SIZE * SIZE + j]);
    }
  }
  if (!multiple) static_cast<Single *>(field)->setValue(matrices[0]);
  else {
    static_cast<Multiple *>(field)->setNum(int(num));
    if (num > 0) static_cast<Multiple *>(field)->setValues(0, int(num), &matrices[0]);
  }
  return TRUE;
}

static SbRotation
make_rotation(const double * v)
{
  SbVec3f axis(static_cast<float>(v[0]), static_cast<float>(v[1]), static_cast<float>(v[2]));
  // An axis without a direction is not valid, and is only common with angle 0.
  if (!(axis.length() > 0.0f)) return SbRotation::identity();
  return SbRotation(axis, static_cast<float>(v[3]));
}

static SbBool
set_numbers(SoField * field, const std::vector<double> & numbers)
{
  if (field->isOfType(SoSFRotation::getClassTypeId())) {
    static_cast<SoSFRotation *>(field)->setValue(make_rotation(&numbers[0]));
    return TRUE;
  }
  if (field->isOfType(SoMFRotation::getClassTypeId())) {
    SoMFRotation * mfield = static_cast<SoMFRotation *>(field);
    const int num = int(numbers.size() / 4);
    mfield->setNum(num);
    SbRotation * values = mfield->startEditing();
    for (int i = 0; i < num; i++) values[i] = make_rotation(&numbers[size_t(i) * 4]);
    mfield->finishEditing();
    return TRUE;
  }
  return
    set_single<SoSFVec3f, SbVec3f, float, 3>(field, numbers) ||
    set_single<SoSFFloat, Scalar<float, float>, float, 1>(field, numbers) ||
    set_single<SoSFColor, SbColor, float, 3>(field, numbers) ||
    set_single<SoSFTime, Scalar<SbTime, double>, double, 1>(field, numbers) ||
    set_single<SoSFVec2f, SbVec2f, float, 2>(field, numbers) ||
    set_single<SoSFDouble, Scalar<double, double>, double, 1>(field, numbers) ||
    set_single<SoSFVec2d, SbVec2d, double, 2>(field, numbers) ||
    set_single<SoSFVec3d, SbVec3d, double, 3>(field, numbers) ||
    set_single<SoSFVec4f, SbVec4f, float, 4>(field, numbers) ||
    set_single<SoSFVec4d, SbVec4d, double, 4>(field, numbers) ||
    set_single<SoSFColorRGBA, SbColor4f, float, 4>(field, numbers) ||
    set_multiple<SoMFVec3f, SbVec3f, float, 3>(field, numbers) ||
    set_multiple<SoMFVec2f, SbVec2f, float, 2>(field, numbers) ||
    set_multiple<SoMFColor, SbColor, float, 3>(field, numbers) ||
    set_multiple<SoMFColorRGBA, SbColor4f, float, 4>(field, numbers) ||
    set_multiple<SoMFVec3d, SbVec3d, double, 3>(field, numbers) ||
    set_multiple<SoMFVec2d, SbVec2d, double, 2>(field, numbers) ||
    set_multiple<SoMFVec4f, SbVec4f, float, 4>(field, numbers) ||
    set_multiple<SoMFVec4d, SbVec4d, double, 4>(field, numbers) ||
    set_scalars<SoMFFloat, float>(field, numbers) ||
    set_scalars<SoMFDouble, double>(field, numbers) ||
    set_scalars<SoMFTime, SbTime>(field, numbers) ||
    set_matrices<SoSFMatrix, SoMFMatrix, SbMatrix, float, 4>(field, numbers) ||
    set_matrices<SoSFMatrix4d, SoMFMatrix4d, SbDPMatrix, double, 4>(field, numbers) ||
    set_matrices<SoSFMatrix3f, SoMFMatrix3f, SbMatrix3f, float, 3>(field, numbers) ||
    set_matrices<SoSFMatrix3d, SoMFMatrix3d, SbMatrix3d, double, 3>(field, numbers);
}

SbBool
SoX3DValueParser::readField(const char * x3dtype, SoField * field, const double scale)
{
  this->error.clear();
  const SbBool multiple = x3dtype[0] == 'M';
  const std::string type(x3dtype + 2);
  SbBool set = TRUE;

  if (type == "String") {
    std::vector<SbString> strings;
    std::string text;
    if (!multiple && this->encoding == XML) {
      // The value is all of the attribute.
      strings.push_back(SbString(std::string(this->pos, this->end).c_str()));
      this->pos = this->end;
    }
    else if (!this->readValues(multiple, [&](void) -> SbBool {
          if (!this->readString(text)) return FALSE;
          strings.push_back(SbString(text.c_str()));
          return TRUE;
        })) return FALSE;
    if (!field) return TRUE;
    if (field->isOfType(SoSFString::getClassTypeId())) {
      static_cast<SoSFString *>(field)->setValue(strings[0]);
    }
    else if (field->isOfType(SoMFString::getClassTypeId())) {
      SoMFString * mfield = static_cast<SoMFString *>(field);
      mfield->setNum(int(strings.size()));
      if (!strings.empty()) mfield->setValues(0, int(strings.size()), &strings[0]);
    }
    else set = FALSE;
  }
  else if (type == "Bool") {
    std::vector<SbBool> values;
    if (!this->readValues(multiple, [&](void) -> SbBool {
          SbBool value;
          if (!this->readBool(value)) return FALSE;
          values.push_back(value);
          return TRUE;
        })) return FALSE;
    if (!field) return TRUE;
    if (field->isOfType(SoSFBool::getClassTypeId())) static_cast<SoSFBool *>(field)->setValue(values[0]);
    else if (field->isOfType(SoMFBool::getClassTypeId())) {
      SoMFBool * mfield = static_cast<SoMFBool *>(field);
      mfield->setNum(int(values.size()));
      if (!values.empty()) mfield->setValues(0, int(values.size()), &values[0]);
    }
    else set = FALSE;
  }
  else if (type == "Int32") {
    std::vector<int32_t> values;
    if (!this->readValues(multiple, [&](void) -> SbBool {
          const std::string token = this->skipSpace() ? this->getToken() : std::string();
          int64_t value;
          if (!this->readInteger(value)) return FALSE;
          const SbBool hexadecimal = token.find('x') != std::string::npos || token.find('X') != std::string::npos;
          if (value < -int64_t(0x80000000u) || (value > 0x7fffffff && !hexadecimal)) {
            return this->fail("The number " + token + " is too large");
          }
          values.push_back(static_cast<int32_t>(static_cast<uint32_t>(value)));
          return TRUE;
        })) return FALSE;
    if (!field) return TRUE;
    if (field->isOfType(SoSFInt32::getClassTypeId())) static_cast<SoSFInt32 *>(field)->setValue(values[0]);
    else if (field->isOfType(SoMFInt32::getClassTypeId())) {
      SoMFInt32 * mfield = static_cast<SoMFInt32 *>(field);
      mfield->setNum(int(values.size()));
      if (!values.empty()) mfield->setValues(0, int(values.size()), &values[0]);
    }
    else set = FALSE;
  }
  else if (type == "Image") {
    if (field && multiple) static_cast<SoMField *>(field)->setNum(0);
    if (!this->readValues(multiple, [&](void) -> SbBool { return this->readImage(field); })) return FALSE;
  }
  else {
    int num = 1;
    if (type == "Color") num = 3;
    else if (type == "ColorRGBA" || type == "Rotation") num = 4;
    else if (type.compare(0, 3, "Vec") == 0) num = type[3] - '0';
    else if (type.compare(0, 6, "Matrix") == 0) num = (type[6] - '0') * (type[6] - '0');
    const char last = type[type.length() - 1];
    const SbBool isdouble = type == "Double" || type == "Time" || (num > 1 && last == 'd');
    const SbBool rotation = type == "Rotation";

    std::vector<double> numbers;
    if (!this->readValues(multiple, [&](void) -> SbBool {
          for (int i = 0; i < num; i++) {
            double value;
            if (!this->readDouble(value)) {
              if (i > 0 && multiple && this->pos >= this->end) {
                this->error = "The number of values is not a multiple of " + std::to_string(num);
              }
              return FALSE;
            }
            if (!rotation || i == 3) value *= scale;
            // The largest float is a bit larger than that if it is written with few digits.
            static const double TOO_LARGE = 3.4028235677973366e38;
            if (!isdouble && std::fabs(value) > FLT_MAX && std::fabs(value) < TOO_LARGE) {
              value = value < 0.0 ? -FLT_MAX : FLT_MAX;
            }
            if (!isdouble && std::fabs(value) > FLT_MAX) {
              return this->fail("A number is too large");
            }
            numbers.push_back(value);
          }
          return TRUE;
        })) return FALSE;
    if (!field) return TRUE;
    set = set_numbers(field, numbers);
  }
  if (!set) return this->fail(std::string("Fields of type ") + x3dtype + " are not supported yet");
  return TRUE;
}

#endif // HAVE_X3D
