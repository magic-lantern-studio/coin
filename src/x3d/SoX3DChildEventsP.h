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

#ifndef COIN_SOX3DCHILDEVENTSP_H
#define COIN_SOX3DCHILDEVENTSP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <Inventor/X3Dnodes/SoX3DChildrenNode.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"

// The addChildren and removeChildren events of the nodes which have them.
class SoX3DChildEvents {
public:
  SoX3DChildEvents(SoX3DChildrenNode * node, SoMFNode * added, SoMFNode * removed)
    : master(node), add(added), remove(removed), addsensor(addCB, this), removesensor(removeCB, this)
  {
    // Priority 0 means the events are processed immediately.
    this->addsensor.setPriority(0);
    this->removesensor.setPriority(0);
  }

  // The events are not processed while this is detached.
  void attach(void) {
    this->addsensor.attach(this->add);
    this->removesensor.attach(this->remove);
  }
  void detach(void) {
    this->addsensor.detach();
    this->removesensor.detach();
  }

private:
  static void addCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    const SoX3DChildEvents * thisp = static_cast<SoX3DChildEvents *>(closure);
    for (int i = 0; i < thisp->add->getNum(); i++) {
      SoNode * node = (*thisp->add)[i];
      if (node && thisp->master->findChild(node) < 0) thisp->master->addChild(node);
    }
  }
  static void removeCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    const SoX3DChildEvents * thisp = static_cast<SoX3DChildEvents *>(closure);
    for (int i = 0; i < thisp->remove->getNum(); i++) {
      SoNode * node = (*thisp->remove)[i];
      const int index = node ? thisp->master->findChild(node) : -1;
      if (index >= 0) thisp->master->removeChild(index);
    }
  }

  SoX3DChildrenNode * master;
  SoMFNode * add;
  SoMFNode * remove;
  SoX3DFieldSensor addsensor; // a change of the nodes is not an event
  SoX3DFieldSensor removesensor;
};

#endif // !COIN_SOX3DCHILDEVENTSP_H
