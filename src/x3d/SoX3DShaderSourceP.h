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

#ifndef COIN_SOX3DSHADERSOURCEP_H
#define COIN_SOX3DSHADERSOURCEP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <vector>

#include <Inventor/SbString.h>

#include "x3d/SoX3DUrlP.h"

class SoMFString;
class SoSFString;
class SoX3DUserFields;

// The source code of a node with a part of a shader.
class SoX3DShaderSource {
public:
  SoX3DShaderSource(void) : directories(SoX3DUrl::getReadDirectories()), loaded(FALSE) { }

  void invalidate(void) { this->loaded = FALSE; }
  // Returns an empty string if there is none.
  const SbString & get(const SoMFString & url);
  // Whether this is code, and not the name of a file.
  static SbBool isCode(const char * url);

  SoX3DUrl::Directories directories;

private:
  SbString code;
  SbBool loaded; // or tried to
};

// What a shader consists of.
struct SoX3DShaderSources {
  struct Part {
    SbBool fragment;
    SbString code;
  };
  // Returns FALSE if the part can not be used.
  SbBool add(const SoSFString & type, const SbString & code);

  std::vector<Part> parts;
};

typedef std::vector<const SoX3DUserFields *> SoX3DShaderFields;

#endif // !COIN_SOX3DSHADERSOURCEP_H
