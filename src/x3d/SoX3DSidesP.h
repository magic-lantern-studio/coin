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
