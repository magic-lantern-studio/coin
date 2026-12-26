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

#ifndef COIN_SOX3DFASTINFOSETP_H
#define COIN_SOX3DFASTINFOSETP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <cstddef>
#include <string>
#include <vector>

#include <Inventor/SbBasic.h>

// What the reader and writer of the binary encoding share, which is a Fast Infoset
// document (ITU-T Rec. X.891) with the tables and algorithms of ISO/IEC 19776-3.
class SoX3DFastInfoset {
public:
  // The indices of the algorithms start with 1.
  enum Algorithm {
    HEXADECIMAL = 1, BASE64, SHORT, INT, LONG, BOOLEAN, FLOAT, DOUBLE, UUID, CDATA,
    FIRST_ADDED = 32
  };
  // The bytes at the start, without an XML declaration.
  static const char MAGIC[4];
  static const size_t MAX_TABLE_SIZE = 1 << 20;

  struct Vocabulary {
    std::vector<std::string> elements, attributes, values, algorithms;
  };
  // Returns FALSE if there is no such vocabulary. If the names are for a file of
  // version 3.2, old is set to TRUE.
  static SbBool getVocabulary(const std::string & uri, Vocabulary & vocabulary, SbBool & old);
  static const char * getURI(void);

  // Decodes the bytes of a value to the text it has in the XML encoding. The
  // algorithms are the ones which are not built in. Returns FALSE and the reason if
  // this is not possible. The text is not longer than the limit then.
  static SbBool decode(const int algorithm, const std::vector<std::string> & algorithms,
                       const std::string & bytes, const size_t limit, std::string & text,
                       std::string & error);
};

#endif // !COIN_SOX3DFASTINFOSETP_H
