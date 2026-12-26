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

#ifndef COIN_SOX3DLAYERSP_H
#define COIN_SOX3DLAYERSP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <Inventor/SbViewportRegion.h>

class SoNode;

// Which layer of a scene is being traversed, for the current thread.
class SoX3DLayers {
public:
  struct Current {
    Current(void) : scene(NULL), layerset(NULL), ordinal(0), hascamera(FALSE), isexternal(TRUE) { }
    const SoNode * scene;    // NULL if there are no layers
    const SoNode * layerset;
    int ordinal;             // 0 for what is not in a layer
    SbViewportRegion surface; // all of what is drawn on, and not only the part for the layer
    SbBool hascamera;        // the state has the view for this layer already
    SbBool isexternal;       // the camera and lights of the application are for this layer
  };
  static const Current & get(void);

  class Scope {
  public:
    Scope(const Current & current);
    ~Scope();
  private:
    Scope(const Scope &); // not implemented
    Scope & operator=(const Scope &);
    const Current old;
  };
};

#endif // !COIN_SOX3DLAYERSP_H
