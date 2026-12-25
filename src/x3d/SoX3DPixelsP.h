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

#ifndef COIN_SOX3DPIXELSP_H
#define COIN_SOX3DPIXELSP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <cstddef>

#include <Inventor/SbBasic.h>

// For images which are used together, and so need the same number of components.
class SoX3DPixels {
public:
  // How many are needed for images with these numbers.
  static int combine(const int a, const int b) {
    const int most = SbMax(a, b);
    return most == 3 && (a == 2 || b == 2) ? 4 : most;
  }

  static void convert(const unsigned char * from, const int components, unsigned char * to, const int numcomponents, const size_t numpixels) {
    const SbBool gray = components < 3, alpha = components % 2 == 0;
    const int numcolors = numcomponents < 3 ? 1 : 3;
    for (size_t i = 0; i < numpixels; i++, from += components, to += numcomponents) {
      for (int c = 0; c < numcolors; c++) to[c] = from[gray ? 0 : c];
      if (numcomponents % 2 == 0) to[numcomponents - 1] = alpha ? from[components - 1] : 255;
    }
  }
};

#endif // !COIN_SOX3DPIXELSP_H
