#ifndef COIN_SOX3DFIELDVALUEP_H
#define COIN_SOX3DFIELDVALUEP_H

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

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <functional>
#include <string>
#include <vector>

#include <Inventor/SbBasic.h>

class SoField;

// The value of a field in the form it has in a file. The encodings only differ in
// how they write this.
class SoX3DFieldValue {
public:
  enum Type { BOOLEANS, INTEGERS, FLOATS, DOUBLES, STRINGS };
  typedef std::function<void (const std::string &)> Report;

  // The angles are divided by the scale. The function is called if there is
  // something in the value which can not be written.
  SoX3DFieldValue(const SoField & field, const SbBool isangle, const double scale, const Report & report);
  SoX3DFieldValue(const std::vector<std::string> & strings);

  // The text of a number, which can also be an integer.
  std::string getNumber(const size_t index) const;
  // The text of the value in the XML encoding, before characters are replaced.
  std::string toString(void) const;
  // Whether the numbers are the same in the file when they are written as floats.
  SbBool hasExactFloats(void) const;
  // The number as it is in the file.
  double getFileNumber(const size_t index) const { return this->numbers[index] / (this->isScaled(index) ? this->scale : 1.0); }
  size_t getSize(void) const { return this->type == STRINGS ? this->strings.size() : this->numbers.size(); }

  // The shortest text which is the same number when it is read again. The number is
  // a float if single is TRUE, and what is read is multiplied by the scale.
  static std::string toText(const double number, const SbBool single, const double scale = 1.0);
  // The string in quotes.
  static std::string quote(const std::string & text);
  // Makes the text valid UTF-8, and removes characters which can not be in XML.
  static std::string clean(const std::string & text, const Report & report);

  Type type;
  SbBool multiple; // it is a field with any number of values
  SbBool image;
  size_t width;    // how many numbers belong together
  std::vector<double> numbers;
  std::vector<std::string> strings;

private:
  void addRotation(const float * quaternion);
  void addImage(const unsigned char * bytes, const int width, const int height, const int components);
  SbBool isScaled(const size_t index) const;

  double scale;  // 1 if the values are not angles
  SbBool rotation;
};

#endif // !COIN_SOX3DFIELDVALUEP_H
