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

#ifndef COIN_SOX3DDB_H
#define COIN_SOX3DDB_H

#include <cstddef>

#include <Inventor/SbBasic.h>

class SbString;
class SoInput;
class SoX3DScene;

class COIN_DLL_API SoX3DDB {
public:
  struct Limits {
    size_t bytes;
    int depth;
    double instances;
    double prototypesize;
    double scripttime;
    size_t scriptmemory;
  };

  static SbBool isX3DFile(SoInput * in);
  static SoX3DScene * readAll(SoInput * in);

  static void setLimits(const Limits & limits);
  static const Limits & getLimits(void);

  typedef SbBool NetworkCB(const SbString & address, int port, SbBool writing, void * closure);
  static void setNetworkCallback(NetworkCB * callback, void * closure);
  static SbBool isNetworkAllowed(const SbString & address, int port, SbBool writing);

  typedef SbBool JavaCB(const SbString & filename, void * closure);
  static void setJavaCallback(JavaCB * callback, void * closure);
  static SbBool isJavaAllowed(const SbString & filename);
};

#endif // !COIN_SOX3DDB_H
