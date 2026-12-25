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
  \class SoX3DLoadSensor SoX3DLoadSensor.h Inventor/X3Dnodes/SoX3DLoadSensor.h
  \brief The SoX3DLoadSensor class is the X3D LoadSensor node.

  \ingroup coin_X3Dnodes

  Tells when the files for some nodes have been read. See ISO/IEC 19775-1, 9.4.3.

  The nodes can be SoX3DInline and those with images, sounds or movies Coin reads local files at once,
  so that it only takes time if SoX3DInline::setFetchURLCallBack() is used. Nothing
  happens as long as an SoX3DInline in the list has SoX3DInline::load off.
*/

/*!
  \var SoSFNode SoX3DLoadSensor::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DLoadSensor::enabled
  Whether the sensor sends events.
*/

/*!
  \var SoSFBool SoX3DLoadSensor::isActive
  Event when files start to be read, and when that is over.
*/

/*!
  \var SoSFBool SoX3DLoadSensor::isLoaded
  Event with \c TRUE when everything has been read, or \c FALSE if that has failed.
*/

/*!
  \var SoSFTime SoX3DLoadSensor::loadTime
  Event with the time when everything has been read.
*/

/*!
  \var SoSFFloat SoX3DLoadSensor::progress
  Event with how many of the nodes have their files, from 0 to 1.
*/

/*!
  \var SoSFTime SoX3DLoadSensor::timeOut
  The time after which it has failed, or 0 if there is no limit.
*/

/*!
  \var SoMFNode SoX3DLoadSensor::watchList
  The nodes with files.
*/

#include <Inventor/X3Dnodes/SoX3DLoadSensor.h>

#include <cstdint>
#include <string>
#include <vector>

#include <Inventor/SbImage.h>
#include <Inventor/X3Dnodes/SoX3DEnvironmentTextureNode.h>
#include <Inventor/X3Dnodes/SoX3DInline.h>
#include <Inventor/X3Dnodes/SoX3DPackagedShader.h>
#include <Inventor/X3Dnodes/SoX3DShaderPart.h>
#include <Inventor/X3Dnodes/SoX3DShaderProgram.h>
#include <Inventor/X3Dnodes/SoX3DSoundSourceNode.h>
#include <Inventor/X3Dnodes/SoX3DTexture2DNode.h>
#include <Inventor/X3Dnodes/SoX3DTexture3DNode.h>
#include <Inventor/fields/SoMFString.h>
#include <Inventor/sensors/SoAlarmSensor.h>
#include <Inventor/sensors/SoOneShotSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DLoadSensorP {
public:
  SoX3DLoadSensorP(SoX3DLoadSensor * node)
    : master(node), sensor(updateCB, this), alarm(timeoutCB, this), done(FALSE) { }

  enum Status { IGNORED, WAITING, PENDING, FAILED, LOADED };

  static void updateCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    static_cast<SoX3DLoadSensorP *>(closure)->update();
  }
  static void timeoutCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    static_cast<SoX3DLoadSensorP *>(closure)->finish(FALSE);
  }
  static Status getStatus(SoNode * node);
  void update(void);
  void finish(const SbBool ok);

  SoX3DLoadSensor * master;
  SoOneShotSensor sensor;
  SoAlarmSensor alarm;
  std::string watched; // the nodes and URLs the events are about
  SbBool done;
};

#define PRIVATE(obj) ((obj)->pimpl)
#define PUBLIC(obj) ((obj)->master)

// Has the file read if necessary.
SoX3DLoadSensorP::Status
SoX3DLoadSensorP::getStatus(SoNode * node)
{
  if (node->isOfType(SoX3DInline::getClassTypeId())) {
    SoX3DInline * inlinenode = static_cast<SoX3DInline *>(node);
    if (!inlinenode->load.getValue()) return WAITING;
    inlinenode->update();
    if (inlinenode->getScene()) return LOADED;
    return inlinenode->isFetching() ? PENDING : FAILED;
  }
  if (node->isOfType(SoX3DTexture2DNode::getClassTypeId())) {
    return static_cast<SoX3DTexture2DNode *>(node)->getImage().hasData() ? LOADED : FAILED;
  }
  if (node->isOfType(SoX3DTexture3DNode::getClassTypeId())) {
    return static_cast<SoX3DTexture3DNode *>(node)->getImage().hasData() ? LOADED : FAILED;
  }
  if (node->isOfType(SoX3DEnvironmentTextureNode::getClassTypeId())) {
    return static_cast<SoX3DEnvironmentTextureNode *>(node)->hasImages() ? LOADED : FAILED;
  }
  if (node->isOfType(SoX3DSoundSourceNode::getClassTypeId())) {
    return static_cast<SoX3DSoundSourceNode *>(node)->getDuration() > 0.0 ? LOADED : FAILED;
  }
  if (node->isOfType(SoX3DShaderPart::getClassTypeId())) {
    return static_cast<SoX3DShaderPart *>(node)->getSource().getLength() > 0 ? LOADED : FAILED;
  }
  if (node->isOfType(SoX3DShaderProgram::getClassTypeId())) {
    return static_cast<SoX3DShaderProgram *>(node)->getSource().getLength() > 0 ? LOADED : FAILED;
  }
  if (node->isOfType(SoX3DPackagedShader::getClassTypeId())) return FAILED; // there is no format for them
  return IGNORED;
}

void
SoX3DLoadSensorP::update(void)
{
  // Changes to what has been read also cause notifications.
  std::string current;
  const SoMFNode & list = PUBLIC(this)->watchList;
  for (int i = 0; i < list.getNum() && PUBLIC(this)->enabled.getValue(); i++) {
    if (!list[i]) continue;
    current += std::to_string(reinterpret_cast<uintptr_t>(list[i]));
    const SoField * url = list[i]->getField("url");
    const SoField * load = list[i]->getField("load");
    SbString text;
    if (url) {
      const_cast<SoField *>(url)->get(text);
      current += text.getString();
    }
    if (load) {
      const_cast<SoField *>(load)->get(text);
      current += text.getString();
    }
  }
  if (current != this->watched) {
    this->watched = current;
    this->done = FALSE;
    if (this->alarm.isScheduled()) this->alarm.unschedule();
  }
  if (this->done) return;
  if (current.empty()) {
    if (PUBLIC(this)->isActive.getValue()) {
      const SoX3DEvents::Scope scope(SbTime::getTimeOfDay());
      PUBLIC(this)->isActive = FALSE;
    }
    return;
  }

  int num = 0, count[5] = { 0, 0, 0, 0, 0 };
  for (int i = 0; i < list.getNum(); i++) {
    if (!list[i]) continue;
    const Status status = getStatus(list[i]);
    count[status]++;
    if (status != IGNORED) num++;
  }
  if (num == 0) return;
  if (count[FAILED] == 0 && count[WAITING] > 0) return;

  const SbTime now = SbTime::getTimeOfDay();
  if (!PUBLIC(this)->isActive.getValue()) {
    const SoX3DEvents::Scope scope(now);
    PUBLIC(this)->isActive = TRUE;
  }
  if (count[FAILED] || count[LOADED] == num) {
    this->finish(count[FAILED] == 0);
    return;
  }
  const float progress = float(count[LOADED]) / num;
  if (progress != PUBLIC(this)->progress.getValue()) {
    const SoX3DEvents::Scope scope(now);
    PUBLIC(this)->progress = progress;
  }
  const SbTime timeout = PUBLIC(this)->timeOut.getValue();
  if (timeout > SbTime::zero() && !this->alarm.isScheduled()) {
    this->alarm.setTimeFromNow(timeout);
    this->alarm.schedule();
  }
}

// These are not in the same cascade as the event for the start, as each field only
// sends one event in that.
void
SoX3DLoadSensorP::finish(const SbBool ok)
{
  this->done = TRUE;
  if (this->alarm.isScheduled()) this->alarm.unschedule();
  const SbTime now = SbTime::getTimeOfDay();
  const SoX3DEvents::Scope scope(now);
  PUBLIC(this)->isLoaded = ok;
  if (ok) {
    PUBLIC(this)->progress = 1.0f;
    PUBLIC(this)->loadTime = now;
  }
  PUBLIC(this)->isActive = FALSE;
}

SO_NODE_SOURCE(SoX3DLoadSensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DLoadSensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DLoadSensor);
}

/*!
  Constructor.
*/
SoX3DLoadSensor::SoX3DLoadSensor(void)
{
  PRIVATE(this) = new SoX3DLoadSensorP(this);
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DLoadSensor);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DSensorNode();
  SO_X3D_ADD_FIELDS_LoadSensor();
}

/*!
  Destructor.
*/
SoX3DLoadSensor::~SoX3DLoadSensor()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DLoadSensor::notify(SoNotList * list)
{
  const SoField * field = list->getLastField();
  if (PRIVATE(this) && (field == &this->watchList || field == &this->enabled || field == &this->timeOut) &&
      !PRIVATE(this)->sensor.isScheduled()) PRIVATE(this)->sensor.schedule();
  inherited::notify(list);
}

#undef PRIVATE
#undef PUBLIC

#endif // HAVE_X3D
