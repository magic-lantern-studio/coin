// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2026 Wizzer Works
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  For information concerning this source file, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

#ifndef COIN_SOX3DFIELDVALUEP_H
#define COIN_SOX3DFIELDVALUEP_H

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
