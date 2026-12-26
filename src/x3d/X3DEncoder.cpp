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
