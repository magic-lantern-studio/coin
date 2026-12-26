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

#ifndef COIN_SOX3DSIDESP_H
#define COIN_SOX3DSIDESP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <Inventor/SbBasic.h>

// A shape whose material is different for the back is drawn once for each side. This is
// the one which is being drawn in this thread, for the material and the geometry.
class SoX3DSides {
public:
  enum Side { BOTH, BACK, FRONT };
  struct State {
    Side side;
    SbBool skipped;
  };

  static Side get(void) { return current().side; }

  // Draws the back first, as that is behind the front if they are transparent.
  class Scope {
  public:
    Scope(const Side side) : previous(current()) {
      current().side = side;
      if (side == BACK) current().skipped = FALSE;
    }
    ~Scope() { current().side = this->previous.side; }
  private:
    State previous;
  };

  // Whether the back was not drawn, because the shape is drawn later or not at all. The
  // front must not be drawn either then.
  static SbBool isSkipped(void) { return current().skipped; }
  static void setSkipped(void) { current().skipped = TRUE; }

private:
  static State & current(void) {
    static thread_local State state = { BOTH, FALSE };
    return state;
  }
};

#endif // !COIN_SOX3DSIDESP_H
