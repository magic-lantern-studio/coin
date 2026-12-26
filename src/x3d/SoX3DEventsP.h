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

#ifndef COIN_SOX3DEVENTSP_H
#define COIN_SOX3DEVENTSP_H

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
