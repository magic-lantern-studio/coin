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

#ifndef COIN_SOX3DPOINTERP_H
#define COIN_SOX3DPOINTERP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <vector>

#include <Inventor/SbBasic.h>
#include <Inventor/SbMatrix.h>

class SbLine;
class SoHandleEventAction;
class SoNode;
class SoPickedPoint;
class SoX3DScene;

// Finds the pointing device sensors for the mouse events in a scene. While the
// button is pressed, only the sensors which were activated then get events.
class SoX3DPointer {
public:
  SoX3DPointer(void) : pressed(FALSE), layer(0) { }
  ~SoX3DPointer();

  SbBool isPressed(void) const { return this->pressed; }
  // Returns whether the event should not be used for something else.
  SbBool handleEvent(SoHandleEventAction * action, SoX3DScene * scene);

private:
  // A sensor or an anchor, where it was found.
  struct Target {
    SoNode * node;
    SbMatrix matrix; // from its coordinate system to the world
    SoX3DScene * scope; // where names are looked up, for anchors
  };
  typedef std::vector<Target> Targets;

  static void find(SoHandleEventAction * action, SoX3DScene * scene, Targets & targets, int & layer);
  static void assign(Targets & targets, const Targets & source);
  static const Target * find(const Targets & targets, const SoNode * node);
  void press(SoHandleEventAction * action, const SbLine & ray);
  void release(void);
  void move(const Targets & targets, const SoPickedPoint * picked);

  Targets over; // these have references to the nodes
  Targets active;
  SbBool pressed;
  int layer; // where the button was pressed
};

#endif // !COIN_SOX3DPOINTERP_H
