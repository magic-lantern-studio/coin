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
