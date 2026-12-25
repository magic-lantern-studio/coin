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

#include "x3d/SoX3DEncoderP.h"
#include "x3d/SoX3DFieldValueP.h"

#include <cstring>

#include <Inventor/SoOutput.h>

const char *
SoX3DEncoder::getAccess(const SoX3DTypeInfo::AccessType access)
{
  switch (access) {
  case SoX3DTypeInfo::INITIALIZE_ONLY: return "initializeOnly";
  case SoX3DTypeInfo::INPUT_ONLY: return "inputOnly";
  case SoX3DTypeInfo::OUTPUT_ONLY: return "outputOnly";
  case SoX3DTypeInfo::INPUT_OUTPUT: break;
  }
  return "inputOutput";
}

std::string
SoX3DEncoder::getValidName(const std::string & name)
{
  static const char * const keywords[] = {
    "AS", "COMPONENT", "DEF", "EXPORT", "EXTERNPROTO", "FALSE", "IMPORT", "IS", "META", "NULL", "PROFILE",
    "PROTO", "ROUTE", "TO", "TRUE", "UNIT", "USE", "eventIn", "eventOut", "exposedField", "field",
    "initializeOnly", "inputOnly", "inputOutput", "outputOnly"
  };
  std::string result = SoX3DFieldValue::clean(name, [](const std::string &) { });
  for (size_t i = 0; i < result.length(); i++) {
    const unsigned char c = static_cast<unsigned char>(result[i]);
    if (c <= 0x20 || c == 0x7f || strchr("\"#',.:[\\]{}", c)) result[i] = '_';
  }
  if (result.empty() || strchr("0123456789+-", result[0])) result = "_" + result;
  for (size_t i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
    if (result == keywords[i]) return result + "_";
  }
  return result;
}

// X3D files must start with their own header, and in the binary encoding that has
// null characters, which SoOutput::setHeaderString() can not have.
class SoX3DOutputAccess : public SoOutput {
public:
  static void skipHeader(SoOutput * output) { output->*(&SoX3DOutputAccess::wroteHeader) = TRUE; }
};

SoX3DSink::SoX3DSink(SoOutput * out)
  : output(out)
{
  SoX3DOutputAccess::skipHeader(out);
}

SoX3DSink::~SoX3DSink()
{
  if (this->buffer.empty()) return;
  this->output->writeBinaryArray(reinterpret_cast<const unsigned char *>(this->buffer.data()), int(this->buffer.length()));
}

void
SoX3DSink::write(const std::string & bytes)
{
  const size_t MAXSIZE = 1 << 16;
  for (size_t pos = 0; pos < bytes.length(); pos += MAXSIZE) {
    this->buffer.append(bytes, pos, MAXSIZE);
    if (this->buffer.length() < MAXSIZE) continue;
    this->output->writeBinaryArray(reinterpret_cast<const unsigned char *>(this->buffer.data()), int(this->buffer.length()));
    this->buffer.clear();
  }
}

#endif // HAVE_X3D
