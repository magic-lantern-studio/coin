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

#include "x3d/SoX3DEventsP.h"

#include <deque>
#include <map>
#include <set>
#include <utility>
#include <vector>

#include <Inventor/C/tidbits.h>
#include <Inventor/SoDB.h>
#include <Inventor/fields/SoFieldContainer.h>
#include <Inventor/fields/SoMFNode.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/lists/SoFieldList.h>
#include <Inventor/misc/SoNotRec.h>
#include <Inventor/misc/SoNotification.h>
#include <Inventor/nodes/SoNode.h>
#include <Inventor/sensors/SoOneShotSensor.h>

#include "coindefs.h"
#include "tidbitsp.h"

// Coin processes the sensors with priority 0 in the order they are scheduled,
// and those are what sends the events of a cascade. The sensor here is always
// the last one of them. If nothing has been sent since the previous time it was
// triggered, there is nothing left, and the cascade is over.
class SoX3DCascade {
public:
  SoX3DCascade(void) : sensor(sensorCB, this), active(FALSE), sending(FALSE) {
    this->sensor.setPriority(0);
  }
  static void sensorCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    SoX3DCascade * thisp = static_cast<SoX3DCascade *>(closure);
    if (thisp->sending) {
      thisp->sending = FALSE;
      thisp->sensor.schedule();
    }
    else if (!thisp->waiting.empty()) {
      const std::pair<SoX3DEvents::EndCB *, void *> next = thisp->waiting.front();
      thisp->waiting.pop_front();
      thisp->sensor.schedule();
      next.first(next.second);
    }
    else {
      thisp->active = FALSE;
      thisp->sent.clear();
      thisp->numsets.clear();
      thisp->ended.clear();
      std::vector<SoNode *> nodes;
      nodes.swap(thisp->kept);
      thisp->keptset.clear();
      for (size_t i = 0; i < nodes.size(); i++) nodes[i]->unref();
    }
  }

  SoOneShotSensor sensor;
  SbBool active;
  SbBool sending;
  SbTime time;
  std::set<const void *> sent;
  std::map<const void *, int> numsets;
  std::deque<std::pair<SoX3DEvents::EndCB *, void *> > waiting;
  std::set<const void *> ended; // or waiting
  std::vector<SoNode *> kept; // these have a reference
  std::set<const SoNode *> keptset; // the same nodes
};

static SoX3DCascade * cascade = NULL;

static void
cleanup(void)
{
  delete cascade;
  cascade = NULL;
}

void
SoX3DEvents::init(void)
{
  cascade = new SoX3DCascade;
  coin_atexit(static_cast<coin_atexit_f *>(cleanup), CC_ATEXIT_NORMAL);
}

SbBool
SoX3DEvents::canSend(const void * output)
{
  if (!cascade->active) SoX3DEvents::start(SbTime::getTimeOfDay());
  cascade->sending = TRUE;
  cascade->sensor.schedule();
  return cascade->sent.insert(output).second;
}

SbBool
SoX3DEvents::canSet(const void * field)
{
  const int LIMIT = 100;
  (void) SoX3DEvents::canSend(field);
  return ++cascade->numsets[field] <= LIMIT;
}

void
SoX3DEvents::callAtEnd(EndCB * callback, void * object)
{
  if (!cascade->active) SoX3DEvents::start(SbTime::getTimeOfDay());
  if (!cascade->ended.insert(object).second) return;
  cascade->waiting.push_back(std::make_pair(callback, object));
  cascade->sensor.schedule();
}

void
SoX3DEvents::removeObject(void * object)
{
  if (!cascade) return;
  for (size_t i = cascade->waiting.size(); i > 0; i--) {
    if (cascade->waiting[i - 1].second == object) cascade->waiting.erase(cascade->waiting.begin() + (i - 1));
  }
}

void
SoX3DEvents::keep(SoNode * node)
{
  if (!cascade->active) SoX3DEvents::start(SbTime::getTimeOfDay());
  if (!cascade->keptset.insert(node).second) return;
  node->ref();
  cascade->kept.push_back(node);
}

void
SoX3DEvents::start(const SbTime & time)
{
  if (cascade->active) return;
  cascade->active = TRUE;
  cascade->time = time;
  cascade->sending = TRUE;
  cascade->sensor.schedule();
}

SoX3DEvents::Scope::Scope(const SbTime & time)
{
  SoDB::startNotify();
  SoX3DEvents::start(time);
}

SoX3DEvents::Scope::~Scope()
{
  SoDB::endNotify();
}

SbTime
SoX3DEvents::getTime(void)
{
  return cascade->active ? cascade->time : SbTime::getTimeOfDay();
}

// Whether the node is in the field, and the notification is not from a route between their fields.
static SbBool
is_contained(const SoBase * base, SoField * field)
{
  SbBool contained = FALSE;
  if (field->isOfType(SoSFNode::getClassTypeId())) {
    contained = static_cast<SoSFNode *>(field)->getValue() == base;
  }
  else if (field->isOfType(SoMFNode::getClassTypeId())) {
    const SoMFNode * nodes = static_cast<SoMFNode *>(field);
    for (int i = 0; i < nodes->getNum() && !contained; i++) contained = (*nodes)[i] == base;
  }
  if (!contained) return FALSE;
  // A route can be from the same node.
  SoFieldList connections;
  const int num = field->getConnections(connections);
  for (int i = 0; i < num; i++) if (connections[i]->getContainer() == base) return FALSE;
  return TRUE;
}

void
SoX3DFieldSensor::notify(SoNotList * list)
{
  SoField * field = this->getAttachedField();
  if (list->getLastField() != field) return;
  const SoNotRec * record = list->getLastRec();
  const SoNotRec * source = record ? record->getPrevious() : NULL;
  if (source && is_contained(source->getBase(), field)) return;
  // The same for the fields from which this one gets its values. It is only possible for fields with nodes.
  if (source && (field->isOfType(SoSFNode::getClassTypeId()) || field->isOfType(SoMFNode::getClassTypeId()))) {
    for (record = source, source = source->getPrevious(); source; record = source, source = source->getPrevious()) {
      const SoBase * base = record->getBase();
      if (!base->isOfType(SoFieldContainer::getClassTypeId())) continue;
      SoFieldList fields;
      const int num = static_cast<const SoFieldContainer *>(base)->getAllFields(fields);
      for (int i = 0; i < num; i++) if (is_contained(source->getBase(), fields[i])) return;
    }
  }
  this->schedule();
}

#endif // HAVE_X3D
