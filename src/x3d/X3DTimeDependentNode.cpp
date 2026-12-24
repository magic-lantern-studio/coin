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

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif // HAVE_CONFIG_H

#ifdef HAVE_X3D

/*!
  \class SoX3DTimeDependentNode SoX3DTimeDependentNode.h Inventor/X3Dnodes/SoX3DTimeDependentNode.h
  \brief The SoX3DTimeDependentNode class is the base class for X3D nodes which are active for some time.

  \ingroup coin_X3Dnodes

  The time is that of the global field "realTime", see SoDB::getGlobalField(). The
  node is updated when it changes. See ISO/IEC 19775-1, 8.2.
*/

/*!
  \var SoSFNode SoX3DTimeDependentNode::metadata
  Information about the node.
*/

/*!
  \var SoSFTime SoX3DTimeDependentNode::elapsedTime
  How long the node has been active, not counting pauses.
*/

/*!
  \var SoSFBool SoX3DTimeDependentNode::isActive
  Whether the node is active. This is sent when it changes.
*/

/*!
  \var SoSFBool SoX3DTimeDependentNode::isPaused
  Whether the node is paused. This is sent when it changes.
*/

/*!
  \var SoSFBool SoX3DTimeDependentNode::loop
  Whether to start again at the end of a cycle.
*/

/*!
  \var SoSFTime SoX3DTimeDependentNode::pauseTime
  When to pause. This is only used if it is later than \a resumeTime.
*/

/*!
  \var SoSFTime SoX3DTimeDependentNode::resumeTime
  When to continue after a pause.
*/

/*!
  \var SoSFTime SoX3DTimeDependentNode::startTime
  When to start. It can not be changed while the node is active.
*/

/*!
  \var SoSFTime SoX3DTimeDependentNode::stopTime
  When to stop. This is only used if it is later than \a startTime.
*/

#include <Inventor/X3Dnodes/SoX3DTimeDependentNode.h>

#include <cmath>

#include <Inventor/SoDB.h>
#include <Inventor/sensors/SoFieldSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DTimeDependentNodeP {
public:
  SoX3DTimeDependentNodeP(SoX3DTimeDependentNode * node)
    : master(node), active(FALSE), paused(FALSE), updating(FALSE),
      start(0.0), length(0.0), activated(0.0), last(0.0), sent(0.0), pausestart(0.0), pausetime(0.0), cycle(0.0), sentcycle(0.0),
      ticksensor(tickCB, this), startsensor(startCB, this), stopsensor(stopCB, this)
  {
    // Priority 0 means the events are processed immediately.
    this->ticksensor.setPriority(0);
    this->startsensor.setPriority(0);
    this->stopsensor.setPriority(0);
  }

  static double getTime(void) {
    const SoField * field = SoDB::getGlobalField("realTime");
    return field ? static_cast<const SoSFTime *>(field)->getValue().getValue() : 0.0;
  }
  void attach(void) {
    // The sensor can not be detached while the field is notifying it, so it is
    // always attached.
    this->ticksensor.attach(SoDB::getGlobalField("realTime"));
    this->startsensor.attach(&this->master->startTime);
    this->stopsensor.attach(&this->master->stopTime);
  }
  void detach(void) {
    this->ticksensor.detach();
    this->startsensor.detach();
    this->stopsensor.detach();
  }

  void update(const double now);
  void activate(const double now);
  void finish(const double when, const SbBool endofcycle);
  void send(const double when, const SbBool endofcycle, const SbBool last = FALSE);
  // Time spent in cycles.
  double getLocalTime(const double when) const { return when - this->start - this->pausetime; }

  static void tickCB(void * closure, SoSensor * sensor);
  static void startCB(void * closure, SoSensor * sensor);
  static void stopCB(void * closure, SoSensor * sensor);

  SoX3DTimeDependentNode * master;
  SbBool active;
  SbBool paused;
  SbBool updating;
  double start;      // startTime when activated
  double length;     // length of a cycle when activated
  double activated;  // where elapsedTime counts from
  double last;       // time of the last update
  double sent;       // time of the last events
  double pausestart;
  double pausetime;  // total time paused, not including the current pause
  double cycle;      // number of the current cycle
  double sentcycle;  // the last cycle there was an event for
  SoFieldSensor ticksensor;
  SoFieldSensor startsensor;
  SoFieldSensor stopsensor;
};

#define PRIVATE(obj) ((obj)->pimpl)
#define PUBLIC(obj) ((obj)->master)

void
SoX3DTimeDependentNodeP::update(const double now)
{
  // The events may cause changes to the fields.
  if (this->updating || now < this->last) {
    if (!this->updating && !this->active) this->last = now; // the clock was set back
    return;
  }
  this->updating = TRUE;
  SoX3DEvents::start(SbTime(now));
  if (!this->active) this->activate(now);
  else {
    const double stop = PUBLIC(this)->stopTime.getValue().getValue();
    const double pause = PUBLIC(this)->pauseTime.getValue().getValue();
    const double resume = PUBLIC(this)->resumeTime.getValue().getValue();
    const SbBool stopping = stop > this->start && now >= stop;

    if (this->paused && resume > pause && now >= resume) {
      const double when = SbMax(resume, this->last);
      this->pausetime += when - this->pausestart;
      this->paused = FALSE;
      PUBLIC(this)->resumeTime = SbTime(when);
      PUBLIC(this)->isPaused = FALSE;
    }
    else if (!this->paused && pause > resume && now >= pause && !(stopping && stop <= pause)) {
      const double when = SbMax(pause, SbMax(this->last, this->start));
      this->send(when, FALSE);
      this->pausestart = when;
      this->paused = TRUE;
      PUBLIC(this)->pauseTime = SbTime(when);
      PUBLIC(this)->isPaused = TRUE;
    }

    // Without a loop, it ends at the end of the cycle it is in.
    const double end = this->start + this->pausetime + (this->cycle + 1.0) * this->length;
    if (!this->paused && !PUBLIC(this)->loop.getValue() && now >= end && !(stopping && stop < end)) {
      this->finish(end, TRUE);
    }
    else if (stopping) this->finish(SbMax(stop, this->last), FALSE);
    else if (!this->paused && now > this->sent) this->send(now, FALSE);
  }
  this->last = now;
  this->updating = FALSE;
}

void
SoX3DTimeDependentNodeP::activate(const double now)
{
  const double startvalue = PUBLIC(this)->startTime.getValue().getValue();
  const double stop = PUBLIC(this)->stopTime.getValue().getValue();
  const double length = PUBLIC(this)->getCycleLength();
  if (now < startvalue || !(length > 0.0) || !PUBLIC(this)->isEnabled()) return;

  // If it started a while ago, but would have ended by now, nothing happens.
  const SbBool isnew = startvalue > this->last;
  if (!isnew && ((stop > startvalue && now >= stop) ||
                 (!PUBLIC(this)->loop.getValue() && now >= startvalue + length))) return;

  this->active = TRUE;
  this->start = startvalue;
  this->length = length;
  this->activated = isnew ? startvalue : now;
  this->pausetime = 0.0;
  this->cycle = isnew ? 0.0 : std::floor((now - startvalue) / length);
  this->sentcycle = -1.0;
  PUBLIC(this)->isActive = TRUE;

  // If it should have ended already, that is done in the next update. The
  // events for being active and not would be one otherwise, as Coin joins
  // those which are sent during the same notification.
  const double end = startvalue + (this->cycle + 1.0) * length;
  const double limit = stop > startvalue ? SbMin(now, stop) : now;
  if (!PUBLIC(this)->loop.getValue() && limit >= end) this->send(end, TRUE);
  else this->send(limit, FALSE);
}

// Sends the events for a point in time.
void
SoX3DTimeDependentNodeP::send(const double when, const SbBool endofcycle, const SbBool last)
{
  this->sent = when;
  const double cycles = this->getLocalTime(when) / this->length;
  const double current = std::floor(cycles);
  float fraction = float(cycles - current);
  // The end of a cycle has fraction 1, except at the very start.
  if (endofcycle || (cycles == current && cycles > 0.0)) fraction = 1.0f;

  if (!endofcycle && !last) this->cycle = current;
  const SbBool newcycle = this->cycle > this->sentcycle;
  this->sentcycle = this->cycle;
  PUBLIC(this)->elapsedTime = SbTime(when - this->activated - this->pausetime);
  PUBLIC(this)->timeChanged(when, this->start + this->pausetime + this->cycle * this->length,
                            fraction, newcycle);
}

void
SoX3DTimeDependentNodeP::finish(const double when, const SbBool endofcycle)
{
  if (!this->paused && when > this->sent) this->send(when, endofcycle, TRUE);
  this->active = FALSE;
  if (this->paused) {
    this->paused = FALSE;
    PUBLIC(this)->isPaused = FALSE;
  }
  PUBLIC(this)->isActive = FALSE;
}

void
SoX3DTimeDependentNodeP::tickCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  static_cast<SoX3DTimeDependentNodeP *>(closure)->update(getTime());
}

// startTime can not be changed while active. But if stopTime has been set to
// the same time or before, which is how to restart, it stops first.
void
SoX3DTimeDependentNodeP::startCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DTimeDependentNodeP * thisp = static_cast<SoX3DTimeDependentNodeP *>(closure);
  if (!thisp->active) return;
  const double newstart = PUBLIC(thisp)->startTime.getValue().getValue();
  const double stop = PUBLIC(thisp)->stopTime.getValue().getValue();
  if (newstart == thisp->start) return;
  if (!thisp->updating && stop > thisp->start && stop <= newstart) {
    thisp->updating = TRUE;
    thisp->finish(SbMax(stop, thisp->last), FALSE);
    thisp->updating = FALSE;
  }
  else PUBLIC(thisp)->startTime = SbTime(thisp->start);
}

// Values which are not after startTime are ignored while active.
void
SoX3DTimeDependentNodeP::stopCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DTimeDependentNodeP * thisp = static_cast<SoX3DTimeDependentNodeP *>(closure);
  if (!thisp->active || thisp->updating) return;
  const double stop = PUBLIC(thisp)->stopTime.getValue().getValue();
  if (stop > thisp->start && stop <= thisp->last) thisp->update(thisp->last);
}

SO_NODE_ABSTRACT_SOURCE(SoX3DTimeDependentNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTimeDependentNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DTimeDependentNode);
}

/*!
  Constructor.
*/
SoX3DTimeDependentNode::SoX3DTimeDependentNode(void)
{
  PRIVATE(this) = new SoX3DTimeDependentNodeP(this);
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTimeDependentNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DTimeDependentNode();

  PRIVATE(this)->last = SoX3DTimeDependentNodeP::getTime();
  PRIVATE(this)->attach();
}

/*!
  Destructor.
*/
SoX3DTimeDependentNode::~SoX3DTimeDependentNode()
{
  delete PRIVATE(this);
}

/*!
  \fn double SoX3DTimeDependentNode::getCycleLength(void) const
  Returns the length of a cycle in seconds. It is only used when the node is
  about to be activated, which it is not unless the length is greater than zero.
*/

/*!
  Returns the length of a cycle since the node was activated.
*/
double
SoX3DTimeDependentNode::getActiveCycleLength(void) const
{
  return PRIVATE(this)->length;
}

/*!
  Returns whether the node can be active. The default method returns \c TRUE.
*/
SbBool
SoX3DTimeDependentNode::isEnabled(void) const
{
  return TRUE;
}

/*!
  \fn void SoX3DTimeDependentNode::timeChanged(const double now, const double cyclestart, const float fraction, const SbBool newcycle)
  Called when the time changes while the node is active and not paused. The
  current cycle started at \a cyclestart, and \a fraction of it has passed. For
  the first call in each cycle, \a newcycle is \c TRUE.
*/

/*!
  Subclasses must call this when the return value of isEnabled() changes.
*/
void
SoX3DTimeDependentNode::enabledChanged(void)
{
  if (PRIVATE(this)->active && !this->isEnabled()) {
    const SbBool updating = PRIVATE(this)->updating;
    PRIVATE(this)->updating = TRUE;
    PRIVATE(this)->finish(PRIVATE(this)->last, FALSE);
    PRIVATE(this)->updating = updating;
  }
}

// Doc in parent
void
SoX3DTimeDependentNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  // The copy is not active, but will be at the next update if it should be.
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  this->isActive = FALSE;
  this->isPaused = FALSE;
  PRIVATE(this)->attach();
}

#undef PRIVATE
#undef PUBLIC

#endif // HAVE_X3D
