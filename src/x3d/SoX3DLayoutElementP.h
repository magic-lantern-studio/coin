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
