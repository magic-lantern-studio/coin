#ifndef COIN_SOX3DFASTINFOSETP_H
#define COIN_SOX3DFASTINFOSETP_H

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
