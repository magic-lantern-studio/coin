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

#ifndef COIN_SOX3DPDUCLIENTP_H
#define COIN_SOX3DPDUCLIENTP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <map>
#include <memory>

#include <Inventor/SbTime.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFInt32.h>
#include <Inventor/fields/SoSFString.h>
#include <Inventor/fields/SoSFTime.h>
#include <Inventor/sensors/SoFieldSensor.h>

#include "x3d/SoX3DConnectionP.h"
#include "x3d/SoX3DEventsP.h"

class SoNode;

// What the nodes for messages have in common, see ISO/IEC 19775-1, 28.2.3.
class SoX3DPduClient : public SoX3DConnection::Listener {
public:
  template <class Node> SoX3DPduClient(Node * owner)
    : node(owner), address(owner->address), relayhost(owner->multicastRelayHost), networkmode(owner->networkMode), port(owner->port),
      relayport(owner->multicastRelayPort), site(owner->siteID), application(owner->applicationID), entity(owner->entityID),
      enabled(owner->enabled), rtpexpected(owner->rtpHeaderExpected), isactive(owner->isActive), isreader(owner->isNetworkReader),
      iswriter(owner->isNetworkWriter), isstandalone(owner->isStandAlone), isrtpheard(owner->isRtpHeaderHeard),
      timestamp(owner->timestamp), running(FALSE), ticksensor(tickCB, this)
  {
    this->init(&owner->readInterval, &owner->writeInterval);
  }
  virtual ~SoX3DPduClient();

  void receive(const SoX3DPdu & pdu, const SbBool rtp) override;
  void close(void);

  // For a node which is made because of a message. Must be called during a cascade.
  void begin(const SoX3DPdu & pdu, const SbBool rtp);

  // An entity is not active any more if there was no message for so many seconds. The usual time between
  // them is 5 seconds, and one can get lost. See IEEE 1278.1.
  static double getTimeout(void) { return 12.0; }
  static double getNow(void);

protected:
  enum Mode { NOTHING, STAND_ALONE, READER, WRITER };

  SoX3DPdu::Id getId(void) const {
    return SoX3DPdu::Id(this->site.getValue(), this->application.getValue(), this->entity.getValue());
  }
  Mode getMode(void) const { return this->mode; }
  void write(SoX3DPdu & pdu);

  // Whether a message for the entity is for this node.
  virtual SbBool accepts(const SoX3DPdu & pdu) const = 0;
  // Sets the fields.
  virtual void apply(const SoX3DPdu & pdu, const double time) = 0;
  // Sends the state.
  virtual void send(void) = 0;
  virtual void start(void) { } // of writing
  virtual void stop(void) { }
  virtual void advance(const double) { } // once in each frame, after messages were applied

  // Sends an event if the value is not the same.
  template <class Field, class Value> static void set(Field & field, const Value & value, const SbBool always = FALSE) {
    if ((always || field.getValue() != value) && SoX3DEvents::canSend(&field)) field.setValue(value);
  }
  static void set(SoSFBool & field, const bool value, const SbBool always = FALSE) {
    set<SoSFBool, SbBool>(field, value ? TRUE : FALSE, always);
  }

  SoNode * const node;
  SoSFString & address, & relayhost, & networkmode;
  SoSFInt32 & port, & relayport, & site, & application, & entity;
  SoSFBool & enabled, & rtpexpected, & isactive, & isreader, & iswriter, & isstandalone, & isrtpheard;
  SoSFTime & timestamp;
  SbBool running; // from the first frame on

private:
  typedef double IntervalFunc(const SoField * field);
  static double getSeconds(const SoField * field) { return static_cast<const SoSFTime *>(field)->getValue().getValue(); }
  static double getFloat(const SoField * field) { return static_cast<const SoSFFloat *>(field)->getValue(); }
  void init(const SoSFTime * reading, const SoSFTime * writing) { this->init(reading, writing, getSeconds); }
  void init(const SoSFFloat * reading, const SoSFFloat * writing) { this->init(reading, writing, getFloat); }
  void init(const SoField * reading, const SoField * writing, IntervalFunc * function);
  void update(const double now);
  void updateMode(void);
  void open(void);
  static void tickCB(void * closure, SoSensor * sensor);
  static void endCB(void * closure);

  const SoField * readinterval;
  const SoField * writeinterval;
  IntervalFunc * getInterval;
  Mode mode;
  SbString modename;
  std::shared_ptr<SoX3DConnection> connection;
  SbBool tried; // to open it
  SoX3DConnection::Address opened;
  SoX3DPdu::Id openedid;
  double lastread, lastwrite, lastheard;
  struct Message {
    SoX3DPdu pdu;
    double time;
  };
  std::map<int, Message> messages; // the last one of each type
  static SbBool isEvent(const int type) {
    return type == SoX3DPdu::FIRE || type == SoX3DPdu::DETONATION || type == SoX3DPdu::COLLISION;
  }
  SbBool rtpheard;
  SoFieldSensor ticksensor;
};

#endif // !COIN_SOX3DPDUCLIENTP_H
