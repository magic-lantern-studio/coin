#ifndef COIN_SOX3DEVENTSP_H
#define COIN_SOX3DEVENTSP_H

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

#include <Inventor/SbTime.h>
#include <Inventor/fields/SoField.h>
#include <Inventor/sensors/SoFieldSensor.h>

class SoNode;

// Events which are caused by other events belong to the same cascade, and have
// the same time. In a cascade, each output can only send one event. This stops
// loops of routes, see ISO/IEC 19775-1, 4.4.8.
class SoX3DEvents {
public:
  static void init(void);

  // Must be called before an event is sent because of another one, and only by
  // sensors with priority 0, as the end of the cascade is not found otherwise.
  // Returns FALSE if the event must not be sent. The output is normally a field.
  static SbBool canSend(const void * output);

  // The same for fields of other nodes which a script sets. This can be done more
  // than once, but not without an end.
  static SbBool canSet(const void * field);

  // Calls the function when all events of the current cascade have been sent. It
  // can send more. This is done once for each object in a cascade.
  typedef void EndCB(void * object);
  static void callAtEnd(EndCB * callback, void * object);
  static void removeObject(void * object);

  // Prevents that the node is destroyed before the cascade is over. This is for nodes
  // whose sensors do something which can remove them. Also starts a cascade.
  static void keep(SoNode * node);

  // For sensors which know the time of their events. Does nothing if this is in
  // a cascade already. Has the same requirement as canSend().
  static void start(const SbTime & time);

  // While it exists, events are not processed, so all which are sent become one
  // cascade. For events which are not caused by others.
  class Scope {
  public:
    Scope(const SbTime & time);
    ~Scope();
  };

  // The time of the current cascade.
  static SbTime getTime(void);
};

// Unlike others, this sensor ignores changes of the nodes which are in the field.
class SoX3DFieldSensor : public SoFieldSensor {
public:
  SoX3DFieldSensor(SoSensorCB * callback, void * closure) : SoFieldSensor(callback, closure) { }
  void notify(SoNotList * list) override;
};

// Calls a function for each event an input field gets.
class SoX3DEventInput {
public:
  SoX3DEventInput(SoField * inputfield, SoSensorCB * callback, void * closure)
    : field(inputfield), sensor(callback, closure) {
    this->sensor.setPriority(0); // process events immediately
    this->attach();
  }
  // Copying the field should not cause an event.
  void detach(void) { this->sensor.detach(); }
  void attach(void) { this->sensor.attach(this->field); }

private:
  SoField * field;
  SoX3DFieldSensor sensor;
};

#endif // !COIN_SOX3DEVENTSP_H
