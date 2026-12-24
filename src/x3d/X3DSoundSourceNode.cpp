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
  \class SoX3DSoundSourceNode SoX3DSoundSourceNode.h Inventor/X3Dnodes/SoX3DSoundSourceNode.h
  \brief The SoX3DSoundSourceNode class is for X3D nodes with sound.

  \ingroup coin_X3Dnodes

  The base class of nodes with sound, for SoX3DSound::source.
*/

/*!
  \var SoSFString SoX3DSoundSourceNode::description
  A description of the sound.
*/

/*!
  \var SoSFTime SoX3DSoundSourceNode::duration_changed
  Event with the length of the file in seconds, or -1 if it could not be read.
*/

/*!
  \var SoSFFloat SoX3DSoundSourceNode::pitch
  How much faster the sound is played. It can not be changed while the node is active.
*/

#include <Inventor/X3Dnodes/SoX3DSoundSourceNode.h>

#include <cmath>

#include <Inventor/X3Dnodes/SoX3DAudioData.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/fields/SoMFString.h>
#include <Inventor/misc/SoNotification.h>
#include <Inventor/sensors/SoFieldSensor.h>
#include <Inventor/sensors/SoOneShotSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DUrlP.h"

class SoX3DSoundSourceNodeP {
public:
  SoX3DSoundSourceNodeP(SoX3DSoundSourceNode * node)
    : master(node), url(NULL), rate(NULL), loaded(FALSE), changing(FALSE), duration(-1.0),
      position(0.0), elapsed(0.0), previousrate(1.0f), count(0), sensor(loadCB, this), ratesensor(rateCB, this) {
    this->ratesensor.setPriority(0);
  }

  void load(void);
  double getSpeed(void) const { return this->rate ? std::fabs(double(this->rate->getValue())) : 1.0; }
  static void loadCB(void * closure, SoSensor * sensor);
  static void rateCB(void * closure, SoSensor * sensor);

  SoX3DSoundSourceNode * master;
  SoMFString * url;
  SoSFFloat * rate;
  SoX3DUrl::Directories directories;
  SbBool loaded;
  SbBool changing; // to another file
  double duration;
  SoX3DAudioData audio;
  double position;
  double elapsed;
  float previousrate;
  int count;
  SoOneShotSensor sensor;
  SoFieldSensor ratesensor;
};

#define PRIVATE(obj) ((obj)->pimpl)
#define PUBLIC(obj) ((obj)->master)

void
SoX3DSoundSourceNodeP::load(void)
{
  if (this->loaded || !this->url) return;
  this->loaded = TRUE;
  this->duration = -1.0;
  this->audio.setValue(0, 0, 0, NULL);
  SbBool given = FALSE;
  for (int i = 0; i < this->url->getNum(); i++) {
    const SbString name = (*this->url)[i];
    if (name.getLength() == 0) continue;
    given = TRUE;
    const SbString filename = SoX3DUrl::findFile(name, this->directories);
    double length = -1.0;
    if (filename.getLength() && PUBLIC(this)->readMedia(filename, this->audio, length) && length > 0.0) {
      this->duration = length;
      return;
    }
  }
  if (given) {
    SoDebugError::postWarning("SoX3DSoundSourceNode", "Could not read the file \"%s\".", (*this->url)[0].getString());
  }
}

void
SoX3DSoundSourceNodeP::loadCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DSoundSourceNodeP * thisp = static_cast<SoX3DSoundSourceNodeP *>(closure);
  const SoX3DEvents::Scope scope(SbTime::getTimeOfDay());
  if (!thisp->loaded) {
    // The cycles have another length.
    thisp->changing = TRUE;
    PUBLIC(thisp)->enabledChanged();
    thisp->changing = FALSE;
  }
  thisp->load();
  PUBLIC(thisp)->duration_changed = SbTime(thisp->duration);
  if (thisp->duration > 0.0 && !PUBLIC(thisp)->isActive.getValue()) {
    PUBLIC(thisp)->mediaTimeChanged(thisp->rate && thisp->rate->getValue() < 0.0f ? thisp->duration : 0.0);
  }
}

// Changes are ignored while active.
void
SoX3DSoundSourceNodeP::rateCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DSoundSourceNodeP * thisp = static_cast<SoX3DSoundSourceNodeP *>(closure);
  if (!PUBLIC(thisp)->isActive.getValue()) {
    thisp->previousrate = thisp->rate->getValue();
  }
  else if (thisp->rate->getValue() != thisp->previousrate) *thisp->rate = thisp->previousrate;
}

SO_NODE_ABSTRACT_SOURCE(SoX3DSoundSourceNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSoundSourceNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DSoundSourceNode);
}

/*!
  Constructor.
*/
SoX3DSoundSourceNode::SoX3DSoundSourceNode(void)
{
  PRIVATE(this) = new SoX3DSoundSourceNodeP(this);
  PRIVATE(this)->directories = SoX3DUrl::getReadDirectories();
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSoundSourceNode);
  SO_X3D_ADD_FIELDS_X3DSoundSourceNode();
}

/*!
  Destructor.
*/
SoX3DSoundSourceNode::~SoX3DSoundSourceNode()
{
  delete PRIVATE(this);
}

/*!
  Must be called in the constructors of subclasses. The \a ratefield has the speed
  the file is played with.
*/
void
SoX3DSoundSourceNode::setMediaFields(SoMFString * urlfield, SoSFFloat * ratefield)
{
  PRIVATE(this)->url = urlfield;
  PRIVATE(this)->rate = ratefield;
  PRIVATE(this)->previousrate = ratefield->getValue();
  PRIVATE(this)->ratesensor.attach(ratefield);
}

/*!
  \fn SbBool SoX3DSoundSourceNode::readMedia(const SbString & filename, SoX3DAudioData & audio, double & duration)
  Implemented in subclasses to read a file, with the length in seconds. Returns
  \c FALSE if this is not possible.
*/

/*!
  Called when another \a time in the file is reached. The default does nothing.
*/
void
SoX3DSoundSourceNode::mediaTimeChanged(const double COIN_UNUSED_ARG(time))
{
}

/*!
  Returns the length of the file in seconds, or -1 if it can not be read. It is
  read if necessary.
*/
double
SoX3DSoundSourceNode::getDuration(void)
{
  PRIVATE(this)->load();
  return PRIVATE(this)->duration;
}

/*!
  Returns the sound, which is empty if there is none. The file is read if
  necessary.
*/
const SoX3DAudioData &
SoX3DSoundSourceNode::getAudio(void)
{
  PRIVATE(this)->load();
  return PRIVATE(this)->audio;
}

// Doc in parent
double
SoX3DSoundSourceNode::getCycleLength(void) const
{
  PRIVATE(this)->load();
  const double speed = PRIVATE(this)->getSpeed();
  return PRIVATE(this)->duration > 0.0 && speed > 0.0 ? PRIVATE(this)->duration / speed : 0.0;
}

// Doc in parent
SbBool
SoX3DSoundSourceNode::isEnabled(void) const
{
  return !PRIVATE(this)->changing;
}

// Doc in parent
void
SoX3DSoundSourceNode::timeChanged(const double now, const double cyclestart, const float fraction,
                   const SbBool COIN_UNUSED_ARG(newcycle))
{
  const double duration = PRIVATE(this)->duration;
  // This is exact also for long files, unlike the fraction.
  double time = fraction == 1.0f ? duration : (now - cyclestart) / this->getActiveCycleLength() * duration;
  time = SbMin(SbMax(time, 0.0), duration);
  PRIVATE(this)->position = time;
  const double elapsed = this->elapsedTime.getValue().getValue();
  if (elapsed <= PRIVATE(this)->elapsed) PRIVATE(this)->count++;
  PRIVATE(this)->elapsed = elapsed;
  this->mediaTimeChanged(PRIVATE(this)->rate->getValue() < 0.0f ? duration - time : time);
}

SoX3DSoundSourceNode::Playback
SoX3DSoundSourceNode::getPlayback(void) const
{
  Playback playback;
  playback.rate = PRIVATE(this)->rate->getValue();
  playback.playing = this->isActive.getValue() && !this->isPaused.getValue() && playback.rate > 0.0f &&
    PRIVATE(this)->loaded;
  playback.position = PRIVATE(this)->position;
  playback.count = PRIVATE(this)->count;
  return playback;
}

// Doc in parent
SbBool
SoX3DSoundSourceNode::readInstance(SoInput * in, unsigned short flags)
{
  PRIVATE(this)->directories = SoX3DUrl::getInputDirectories();
  return inherited::readInstance(in, flags);
}

// Doc in parent
void
SoX3DSoundSourceNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->ratesensor.detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->directories = PRIVATE(static_cast<const SoX3DSoundSourceNode *>(from))->directories;
  PRIVATE(this)->loaded = FALSE;
  PRIVATE(this)->previousrate = PRIVATE(this)->rate->getValue();
  PRIVATE(this)->ratesensor.attach(PRIVATE(this)->rate);
}

// Doc in parent
void
SoX3DSoundSourceNode::notify(SoNotList * list)
{
  const SoField * field = list->getLastField();
  // This changes all of the time, and would cause the scene to be rendered again.
  if (field == &this->elapsedTime) return;
  if (PRIVATE(this) && field && field == PRIVATE(this)->url) {
    PRIVATE(this)->loaded = FALSE;
    if (!PRIVATE(this)->sensor.isScheduled()) PRIVATE(this)->sensor.schedule();
  }
  inherited::notify(list);
}

#undef PRIVATE
#undef PUBLIC

#endif // HAVE_X3D
