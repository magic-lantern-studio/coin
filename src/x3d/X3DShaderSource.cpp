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
