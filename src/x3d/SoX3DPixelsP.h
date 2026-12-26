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
