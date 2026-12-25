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
