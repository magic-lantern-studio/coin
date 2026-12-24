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

#include "x3d/SoX3DUrlP.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include <Inventor/SoInput.h>
#include <Inventor/lists/SbStringList.h>

SoX3DUrl::Directories
SoX3DUrl::getInputDirectories(void)
{
  Directories directories;
  const SbStringList & list = SoInput::getDirectories();
  for (int i = 0; i < list.getLength(); i++) directories.push_back(*list[i]);
  return directories;
}

static thread_local const SoX3DUrl::Context * read_context = NULL;

SoX3DUrl::ReadScope::ReadScope(const Context & context)
  : previous(read_context)
{
  read_context = &context;
}

SoX3DUrl::ReadScope::~ReadScope()
{
  read_context = this->previous;
}

SoX3DUrl::Directories
SoX3DUrl::getReadDirectories(void)
{
  return read_context ? read_context->directories : Directories();
}

const SoX3DUrl::Context *
SoX3DUrl::getContext(void)
{
  return read_context;
}

// Whether the string starts with a URL scheme. A single letter is a drive.
static SbBool
has_scheme(const char * url)
{
  const char * c = url;
  while (isalnum(static_cast<unsigned char>(*c)) || *c == '+' || *c == '-' || *c == '.') c++;
  return *c == ':' && c - url > 1;
}

// Replaces %20 and so on.
static std::string
decode(const char * url)
{
  std::string result;
  for (const char * c = url; *c; c++) {
    if (*c == '%' && isxdigit(static_cast<unsigned char>(c[1])) &&
        isxdigit(static_cast<unsigned char>(c[2]))) {
      const char digits[] = { c[1], c[2], 0 };
      const char value = static_cast<char>(strtol(digits, NULL, 16));
      if (value == 0) return std::string();
      result += value;
      c += 2;
    }
    else result += *c;
  }
  return result;
}

static SbBool
exists(const std::string & filename)
{
  FILE * file = fopen(filename.c_str(), "rb");
  if (file) fclose(file);
  return file != NULL;
}

SbString
SoX3DUrl::findFile(const SbString & url, const Directories & directories)
{
  const char * path = url.getString();
  if (strncmp(path, "file:", 5) == 0) {
    path += 5;
    if (strncmp(path, "//", 2) == 0) {
      path += 2;
      if (strncmp(path, "localhost/", 10) == 0) path += 9;
      // file:///C:/scene.x3d
      if (path[0] == '/' && isalpha(static_cast<unsigned char>(path[1])) && path[2] == ':') path++;
    }
  }
  else if (has_scheme(path)) return SbString();

  // Try the name as it is first, since a plain file name may contain a '%'.
  const std::string names[] = { path, decode(path) };
  const Directories current = directories.empty() ? getInputDirectories() : directories;
  for (int i = 0; i < 2; i++) {
    const std::string & name = names[i];
    if (name.empty() || (i == 1 && name == names[0])) continue;
    const SbBool absolute = name[0] == '/' || name[0] == '\\' ||
      (isalpha(static_cast<unsigned char>(name[0])) && name[1] == ':');
    for (size_t j = 0; j < current.size() && !absolute; j++) {
      std::string full = current[j].getString();
      if (!full.empty() && full[full.size() - 1] != '/' && full[full.size() - 1] != '\\') full += '/';
      full += name;
      if (exists(full)) return SbString(full.c_str());
    }
    if (exists(name)) return SbString(name.c_str());
  }
  return SbString();
}

#endif // HAVE_X3D
