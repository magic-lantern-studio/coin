#ifndef COIN_SOX3DVALUEPARSERP_H
#define COIN_SOX3DVALUEPARSERP_H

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
