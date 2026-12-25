#ifndef COIN_SOX3DPOINTERP_H
#define COIN_SOX3DPOINTERP_H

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
