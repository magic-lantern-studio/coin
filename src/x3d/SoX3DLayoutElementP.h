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

#ifndef COIN_SOX3DLAYOUTELEMENTP_H
#define COIN_SOX3DLAYOUTELEMENTP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <Inventor/SbVec2f.h>
#include <Inventor/SbVec3f.h>
#include <Inventor/SbVec4f.h>
#include <Inventor/SbViewportRegion.h>
#include <Inventor/elements/SoSubElement.h>

class SoMFFloat;
class SoRayPickAction;

// The part of the window which can be drawn on, and the region of the layout. All sizes are
// in pixels.
class SoX3DLayoutElement : public SoElement {
  typedef SoElement inherited;
  SO_ELEMENT_HEADER(SoX3DLayoutElement);

public:
  static void initClass(void);

  struct Values {
    Values(void);
    SbBool operator==(const Values & other) const;
    // Left, bottom, right and top in the window.
    void clip(const SbVec4f & rectangle);

    SbBool hassurface; // otherwise it is the viewport
    SbViewportRegion surface;
    SbBool hasclip;
    SbVec4f cliprectangle; // left, bottom, right and top in the window
    SbBool haslayout;
    SbVec2f center; // of the region, relative to that of the surface
    SbVec2f size;
    SbVec2f scale;  // pixels for one unit
  };
  // For an action without this element, set() does nothing, and get() returns the default.
  static const Values & get(SoState * state);
  static void set(SoState * state, const Values & values);
  static const SbViewportRegion & getSurface(SoState * state);

  // Leaves only what is in a part of the surface: left, right, bottom and top as fractions.
  static void clip(SoState * state, const SoMFFloat & boundary);

  // The ray in the world, as a point and the direction. Returns FALSE if it is not known.
  static SbBool getWorldRay(SoRayPickAction * action, SbVec3f & position, SbVec3f & direction);
  // Whether what is picked is in the part which can be seen.
  static SbBool isPickInside(SoRayPickAction * action);

  // Limits what is drawn to that part, until this is destroyed.
  class Scissor {
  public:
    Scissor(SoState * state);
    ~Scissor();
  private:
    Scissor(const Scissor &); // not implemented
    Scissor & operator=(const Scissor &);
    SbBool enabled;
  };

  void init(SoState * state) override;
  void push(SoState * state) override;
  SbBool matches(const SoElement * element) const override;
  SoElement * copyMatchInfo(void) const override;

protected:
  virtual ~SoX3DLayoutElement();

private:
  Values values;
};

#endif // !COIN_SOX3DLAYOUTELEMENTP_H
