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

#include <set>

#include <Inventor/C/tidbits.h>
#include <Inventor/SoDB.h>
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
    else {
      thisp->active = FALSE;
      thisp->sent.clear();
    }
  }

  SoOneShotSensor sensor;
  SbBool active;
  SbBool sending;
  SbTime time;
  std::set<const void *> sent;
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

#endif // HAVE_X3D
