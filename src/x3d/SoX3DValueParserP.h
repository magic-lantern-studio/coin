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

#ifndef COIN_SOX3DVALUEPARSERP_H
#define COIN_SOX3DVALUEPARSERP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <cstddef>
#include <string>
#include <vector>

#include <Inventor/SbBasic.h>

#include <cstdint>

class SoField;

// Reads the values of fields from text. The encodings only differ in details.
class SoX3DValueParser {
public:
  enum Encoding { CLASSIC, XML };

  // The text must exist as long as this object.
  SoX3DValueParser(const char * text, size_t length, Encoding encoding);

  // Skips whitespace, which includes commas, and comments in the Classic VRML
  // encoding. Returns FALSE if there is nothing after it.
  SbBool skipSpace(void);
  // The next character, or 0 at the end.
  char peek(void) const { return this->pos < this->end ? *this->pos : '\0'; }
  void skip(void) { if (this->pos < this->end) this->next(); }
  int getLine(void) const { return this->line; }
  // Whether the text ended in a comment which should have an end.
  SbBool hasOpenComment(void) const { return this->opencomment; }

  // These skip whitespace first, and return FALSE if there is something else.
  SbBool readId(std::string & id);
  SbBool readDouble(double & value);
  SbBool readInteger(int64_t & value);
  SbBool readBool(SbBool & value);
  SbBool readString(std::string & value);

  // Reads a value of any type except nodes. The field can be NULL. Numbers are
  // multiplied by the scale, which is for angles. For rotations this is only the
  // angle.
  SbBool readField(const char * x3dtype, SoField * field, const double scale);

  // What was wrong if one of the functions returned FALSE.
  const std::string & getError(void) const { return this->error; }

private:
  void next(void) { if (*this->pos++ == '\n') this->line++; }
  SbBool isDelimiter(const char * c) const;
  SbBool fail(const std::string & message);
  std::string getToken(void) const;
  SbBool readImage(SoField * field);
  template <class Read> SbBool readValues(const SbBool multiple, const Read & read);

  const char * pos;
  const char * end;
  Encoding encoding;
  int line;
  SbBool opencomment;
  std::string error;
};

#endif // !COIN_SOX3DVALUEPARSERP_H
