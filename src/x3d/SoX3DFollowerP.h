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

#ifndef COIN_SOX3DFOLLOWERP_H
#define COIN_SOX3DFOLLOWERP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <cmath>
#include <vector>

#include <Inventor/SbColor.h>
#include <Inventor/SbRotation.h>
#include <Inventor/SbVec2f.h>
#include <Inventor/SbVec3f.h>
#include <Inventor/X3Dnodes/SoX3DChaserNode.h>
#include <Inventor/X3Dnodes/SoX3DDamperNode.h>
#include <Inventor/fields/SoMField.h>
#include <Inventor/fields/SoSField.h>
#include <Inventor/fields/SoSFTime.h>
#include <Inventor/sensors/SoFieldSensor.h>

#include "x3d/SoX3DEventsP.h"

// What the followers do does not depend on the type of their values. The time is that of the
// global field "realTime", as for SoX3DTimeDependentNode.
class SoX3DFollower {
public:
  SoX3DFollower(SoX3DFollowerNode * node);
  virtual ~SoX3DFollower() { }

  // Starts again with the initial values. For copies, whose fields must not cause events.
  virtual void detach(void) { this->tick.detach(); }
  virtual void attach(void);

protected:
  static double getTime(void);
  virtual void update(const double now) = 0;
  void setActive(const SbBool active) { this->master->isActive = active; }
  SbBool isActive(void) const { return this->master->isActive.getValue(); }

  SoX3DFollowerNode * master;

private:
  static void tickCB(void * closure, SoSensor * sensor);
  SoFieldSensor tick;
};

// The operations for each type.
template <class Element> class SoX3DFollowerValue {
public:
  static float getDistance(const Element & a, const Element & b) { return (a - b).length(); }
  // How far the value is on its way from a to b.
  static Element mix(const Element & a, const Element & b, const float part) { return a + (b - a) * part; }
  // Adds a part of the change from a to b.
  static Element add(const Element & value, const Element & a, const Element & b, const float part) { return value + (b - a) * part; }
};

template <> inline float
SoX3DFollowerValue<float>::getDistance(const float & a, const float & b)
{
  return std::fabs(a - b);
}

template <> inline float
SoX3DFollowerValue<SbRotation>::getDistance(const SbRotation & a, const SbRotation & b)
{
  // The angle for small differences. Both signs are the same rotation.
  const SbVec4f p(a.getValue()), q(b.getValue());
  return 2.0f * SbMin((p - q).length(), (p + q).length());
}

template <> inline SbRotation
SoX3DFollowerValue<SbRotation>::mix(const SbRotation & a, const SbRotation & b, const float part)
{
  return SbRotation::slerp(a, b, part);
}

template <> inline SbRotation
SoX3DFollowerValue<SbRotation>::add(const SbRotation & value, const SbRotation & a, const SbRotation & b, const float part)
{
  return SbRotation::slerp(value, value * (a.inverse() * b), part);
}

// Field is the type of the fields, and Element of a value in them. This has all except
// how the value changes.
template <class Field, class Element> class SoX3DFollowerBase : public SoX3DFollower {
public:
  typedef std::vector<Element> Values;
  typedef SoX3DFollowerValue<Element> Operations;

  SoX3DFollowerBase(SoX3DFollowerNode * node, Field & destinationevent, Field & valueevent, Field & output,
                    const Field & firstdestination, const Field & firstvalue)
    : SoX3DFollower(node), setdestination(destinationevent), setvalue(valueevent), valuechanged(output),
      initialdestination(firstdestination), initialvalue(firstvalue), last(0.0), ready(FALSE), moving(FALSE), fresh(FALSE), ending(FALSE),
      destinationsensor(destinationCB, this), valuesensor(valueCB, this)
  {
    this->destinationsensor.setPriority(0); // process events immediately
    this->valuesensor.setPriority(0);
  }

  void detach(void) override {
    SoX3DFollower::detach();
    this->destinationsensor.detach();
    this->valuesensor.detach();
  }
  void attach(void) override {
    SoX3DFollower::attach();
    this->destinationsensor.attach(&this->setdestination);
    this->valuesensor.attach(&this->setvalue);
    this->ready = this->moving = this->ending = FALSE;
  }

protected:
  // Whether the value follows without any delay.
  virtual SbBool isImmediate(void) const = 0;
  // Called when current has been set, and starts a new transition from there.
  virtual void restart(const double now) = 0;
  // Called before the destination changes, while its number of values stays the same. There
  // is always a transition then, but it can have just started.
  virtual void changeDestination(const Values & values, const double now) = 0;
  // Computes the current value, and returns whether that is the last one.
  virtual SbBool advance(const double now) = 0;
  // Called when the clock was set to another time.
  virtual void shift(const double difference) = 0;

  static float getDistance(const Values & a, const Values & b) {
    float result = 0.0f;
    for (size_t i = 0; i < a.size(); i++) {
      const float distance = Operations::getDistance(a[i], b[i]);
      if (distance > result) result = distance;
    }
    return result;
  }
  Values current, destination;

private:
  static void get(const SoSField & field, Values & values) { values.assign(1, static_cast<const Field &>(field).getValue()); }
  static void get(const SoMField & field, Values & values) {
    const Field & actual = static_cast<const Field &>(field);
    values.clear();
    if (actual.getNum()) values.assign(actual.getValues(0), actual.getValues(0) + actual.getNum());
  }
  static void set(SoSField & field, const Values & values) { static_cast<Field &>(field).setValue(values[0]); }
  static void set(SoMField & field, const Values & values) {
    Field & actual = static_cast<Field &>(field);
    const SbBool notify = field.enableNotify(FALSE);
    actual.setNum(int(values.size()));
    if (!values.empty()) actual.setValues(0, int(values.size()), &values[0]);
    (void) field.enableNotify(notify);
    field.touch();
  }
  void sendCurrent(void) { set(this->valuechanged, this->current); }

  // The fields have their values only some time after the node is made, so this is
  // done when they are needed.
  void initialize(const double now) {
    if (this->ready) return;
    this->ready = TRUE;
    this->last = now;
    get(this->initialvalue, this->current);
    get(this->initialdestination, this->destination);
    if (this->current.size() != this->destination.size()) {
      if (this->current.empty()) this->current = this->destination;
      else this->destination = this->current;
    }
    this->moving = this->current != this->destination;
    this->restart(now);
  }

  // Sends a value because of an event, which is without a transition.
  void jump(void) {
    if (SoX3DEvents::canSend(&this->valuechanged)) this->sendCurrent();
    if (this->isActive() && SoX3DEvents::canSend(&this->master->isActive)) this->setActive(FALSE);
    this->ending = FALSE;
  }

  void update(const double now) override {
    const SbBool isnew = !this->ready;
    this->initialize(now);
    if (isnew && !this->moving) {
      SoX3DEvents::start(SbTime(now));
      if (!this->current.empty()) this->sendCurrent();
      return;
    }
    if (now < this->last) this->shift(now - this->last);
    const SbBool passed = now > this->last;
    this->last = now;
    if (!passed) return;
    this->fresh = FALSE;
    if (this->ending) {
      this->ending = FALSE;
      if (!this->moving) {
        SoX3DEvents::start(SbTime(now));
        this->setActive(FALSE);
        return;
      }
    }
    if (!this->moving) return;

    SoX3DEvents::start(SbTime(now));
    const SbBool wasactive = this->isActive();
    if (!wasactive) this->setActive(TRUE);
    if (this->advance(now)) {
      this->current = this->destination;
      this->moving = FALSE;
    }
    this->sendCurrent();
    if (this->moving) return;
    // Coin joins the events which are sent at the same time, so there would be only one
    // for being active and not.
    if (wasactive) this->setActive(FALSE);
    else this->ending = TRUE;
  }

  static void destinationCB(void * closure, SoSensor *) {
    SoX3DFollowerBase * thisp = static_cast<SoX3DFollowerBase *>(closure);
    const double now = getTime();
    thisp->initialize(now);
    Values values;
    get(thisp->setdestination, values);
    if (values.size() != thisp->current.size() || thisp->isImmediate()) {
      thisp->current = thisp->destination = values;
      thisp->moving = FALSE;
      thisp->restart(now);
      thisp->jump();
    }
    else if (values == thisp->current && (!thisp->moving || thisp->fresh)) {
      // The transition which an event for the value has started is not wanted.
      thisp->destination = values;
      thisp->moving = FALSE;
    }
    else {
      if (!thisp->moving) thisp->restart(now);
      thisp->changeDestination(values, now);
      thisp->destination = values;
      thisp->moving = TRUE;
    }
  }

  static void valueCB(void * closure, SoSensor *) {
    SoX3DFollowerBase * thisp = static_cast<SoX3DFollowerBase *>(closure);
    const double now = getTime();
    thisp->initialize(now);
    get(thisp->setvalue, thisp->current);
    if (thisp->current.size() != thisp->destination.size()) thisp->destination = thisp->current;
    // The transition to the destination starts later, as there can be an event for that too.
    thisp->moving = thisp->current != thisp->destination;
    thisp->restart(now);
    thisp->fresh = TRUE;
    thisp->jump();
  }

  Field & setdestination, & setvalue, & valuechanged;
  const Field & initialdestination, & initialvalue;
  double last;   // the time of the last update
  SbBool ready;  // the initial values have been used
  SbBool moving;
  SbBool fresh;  // there was no update since the transition has started
  SbBool ending; // the last value has been sent, but not that it is not active
  SoFieldSensor destinationsensor, valuesensor;
};

// Each new destination causes a transition from the previous one, and these are added.
template <class Field, class Element> class SoX3DChaser : public SoX3DFollowerBase<Field, Element> {
  typedef SoX3DFollowerBase<Field, Element> Base;
public:
  typedef typename Base::Values Values;

  SoX3DChaser(SoX3DChaserNode * node, Field & destinationevent, Field & valueevent, Field & output,
              const Field & firstdestination, const Field & firstvalue)
    : Base(node, destinationevent, valueevent, output, firstdestination, firstvalue), chaser(node) { }

protected:
  SbBool isImmediate(void) const override { return !(this->getDuration() > 0.0); }
  void restart(const double now) override {
    this->start = this->current;
    this->transitions.assign(1, Transition(now, this->destination));
  }
  void changeDestination(const Values & values, const double now) override {
    // Those which start at the same time are one. So are those which start nearly at the
    // same time, which can not be seen, and limits how many there can be.
    const int LIMIT = 256;
    if (now - this->transitions.back().time < this->getDuration() / LIMIT) {
      this->transitions.back().values = values;
      return;
    }
    this->transitions.push_back(Transition(now, values));
  }
  SbBool advance(const double now) override {
    const double duration = this->getDuration();
    size_t done = 0;
    while (done < this->transitions.size() && !(now - this->transitions[done].time < duration)) done++;
    if (done) {
      this->start.swap(this->transitions[done - 1].values);
      this->transitions.erase(this->transitions.begin(), this->transitions.begin() + done);
    }
    this->current = this->start;
    const Values * previous = &this->start;
    for (size_t i = 0; i < this->transitions.size(); i++) {
      const Transition & transition = this->transitions[i];
      const float part = float((1.0 - std::cos(M_PI * (now - transition.time) / duration)) / 2.0);
      for (size_t j = 0; j < this->current.size(); j++) {
        this->current[j] = Base::Operations::add(this->current[j], (*previous)[j], transition.values[j], part);
      }
      previous = &transition.values;
    }
    return this->transitions.empty();
  }
  void shift(const double difference) override {
    for (size_t i = 0; i < this->transitions.size(); i++) this->transitions[i].time += difference;
  }

private:
  struct Transition {
    Transition(const double when, const Values & what) : time(when), values(what) { }
    double time;
    Values values;
  };
  double getDuration(void) const { return this->chaser->duration.getValue().getValue(); }

  const SoX3DChaserNode * chaser;
  Values start; // the destination before the first of the transitions
  std::vector<Transition> transitions;
};

// The value goes through several filters, each of which gets nearer to the output of the
// one before.
template <class Field, class Element> class SoX3DDamper : public SoX3DFollowerBase<Field, Element> {
  typedef SoX3DFollowerBase<Field, Element> Base;
public:
  typedef typename Base::Values Values;

  SoX3DDamper(SoX3DDamperNode * node, Field & destinationevent, Field & valueevent, Field & output,
              const Field & firstdestination, const Field & firstvalue)
    : Base(node, destinationevent, valueevent, output, firstdestination, firstvalue), damper(node), time(0.0), size(0.0f) { }

protected:
  SbBool isImmediate(void) const override { return !(this->damper->tau.getValue().getValue() > 0.0) || this->damper->order.getValue() <= 0; }
  void restart(const double now) override {
    this->filters.assign(size_t(SbClamp(int(this->damper->order.getValue()), 0, 5)), this->current);
    this->time = now;
    this->size = this->getDifference(this->destination);
  }
  void changeDestination(const Values & values, const double) override {
    this->size = this->getDifference(values);
  }
  SbBool advance(const double now) override {
    if (this->isImmediate() || this->filters.empty()) return TRUE;
    // With the default, it ends when a thousandth of the way is left. An absolute distance
    // would be wrong for very small or large scenes.
    const float tolerance = this->damper->tolerance.getValue();
    const float limit = tolerance < 0.0f ? this->size * 0.001f : tolerance;
    if (!(this->getDifference(this->destination) > limit)) return TRUE;

    const float left = float(std::exp(-(now - this->time) / this->damper->tau.getValue().getValue()));
    this->time = now;
    SbBool changed = FALSE;
    const Values * input = &this->destination;
    for (size_t i = 0; i < this->filters.size(); i++) {
      Values & filter = this->filters[i];
      for (size_t j = 0; j < filter.size(); j++) {
        const Element value = Base::Operations::mix((*input)[j], filter[j], left);
        if (value != filter[j]) changed = TRUE;
        filter[j] = value;
      }
      input = &filter;
    }
    this->current = this->filters.back();
    // The rest can be too small for the precision of the numbers.
    return !changed;
  }
  void shift(const double difference) override { this->time += difference; }

private:
  // The largest one between the input and the output of a filter.
  float getDifference(const Values & destination) const {
    float result = 0.0f;
    const Values * input = &destination;
    for (size_t i = 0; i < this->filters.size(); i++) {
      const float distance = Base::getDistance(*input, this->filters[i]);
      if (distance > result) result = distance;
      input = &this->filters[i];
    }
    return result;
  }

  const SoX3DDamperNode * damper;
  std::vector<Values> filters;
  double time; // when they were computed
  float size;  // of the transition
};

#endif // !COIN_SOX3DFOLLOWERP_H
