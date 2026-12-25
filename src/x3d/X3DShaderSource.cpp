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

#include "x3d/SoX3DShaderSourceP.h"

#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>

#include <Inventor/errors/SoDebugError.h>
#include <Inventor/fields/SoMFString.h>
#include <Inventor/fields/SoSFString.h>

SbBool
SoX3DShaderSource::isCode(const char * url)
{
  return strpbrk(url, "\n{;") != NULL && strncmp(url, "data:", 5) != 0;
}

// The code in a URL like "data:text/plain,void%20main() { }". The characters are
// often not replaced as they should, and then % can be an operator.
static std::string
get_data(const std::string & url)
{
  const size_t comma = url.find(',');
  if (comma == std::string::npos) return "";
  const std::string text = url.substr(comma + 1);
  if (text.find_first_of(" \n\t") != std::string::npos) return text;
  std::string result;
  for (size_t i = 0; i < text.length(); i++) {
    if (text[i] == '%' && i + 2 < text.length()) {
      const std::string digits = text.substr(i + 1, 2);
      char * end;
      const long value = strtol(digits.c_str(), &end, 16);
      if (!*end && value > 0) {
        result += static_cast<char>(value);
        i += 2;
        continue;
      }
    }
    result += text[i];
  }
  return result;
}

const SbString &
SoX3DShaderSource::get(const SoMFString & url)
{
  if (this->loaded) return this->code;
  this->loaded = TRUE;
  this->code = "";
  SbBool given = FALSE;
  for (int i = 0; i < url.getNum() && this->code.getLength() == 0; i++) {
    const char * text = url[i].getString();
    if (!*text) continue;
    given = TRUE;
    if (strncmp(text, "data:", 5) == 0) this->code = get_data(text).c_str();
    else if (SoX3DShaderSource::isCode(text)) this->code = url[i];
    else {
      const SbString filename = SoX3DUrl::findFile(url[i], this->directories);
      if (filename.getLength() == 0) continue;
      std::ifstream file(filename.getString(), std::ios::binary);
      const std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
      this->code = content.c_str();
    }
  }
  if (given && this->code.getLength() == 0) {
    SoDebugError::postWarning("SoX3DShaderSource", "Could not read the shader \"%.80s\".", url[0].getString());
  }
  return this->code;
}

SbBool
SoX3DShaderSources::add(const SoSFString & type, const SbString & code)
{
  const SbString & name = type.getValue();
  const SbBool fragment = name == "FRAGMENT";
  if (!fragment && name != "VERTEX") {
    SoDebugError::postWarning("SoX3DShaderSource", "Shaders of the type \"%s\" are not supported.", name.getString());
    return FALSE;
  }
  if (code.getLength() == 0) return FALSE;
  const Part part = { fragment, code };
  this->parts.push_back(part);
  return TRUE;
}

#endif // HAVE_X3D
