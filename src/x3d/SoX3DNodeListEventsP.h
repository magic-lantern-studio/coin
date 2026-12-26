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

#ifndef COIN_SOX3DNODELISTEVENTSP_H
#define COIN_SOX3DNODELISTEVENTSP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <Inventor/fields/SoMFNode.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"

// The events which add nodes to a field, or remove them from it. SoX3DChildEvents is for
// those with the children of a group.
class SoX3DNodeListEvents {
public:
  SoX3DNodeListEvents(SoMFNode * added, SoMFNode * removed, SoMFNode * targetfield)
    : add(added), remove(removed), target(targetfield), addsensor(addCB, this), removesensor(removeCB, this)
  {
    // Priority 0 means the events are processed immediately.
    this->addsensor.setPriority(0);
    this->removesensor.setPriority(0);
    this->attach();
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
    const SoX3DNodeListEvents * thisp = static_cast<SoX3DNodeListEvents *>(closure);
    if (!SoX3DEvents::canSend(thisp->target)) return;
    for (int i = 0; i < thisp->add->getNum(); i++) {
      SoNode * node = (*thisp->add)[i];
      if (node && thisp->target->findNode(node) < 0) thisp->target->addNode(node);
    }
  }
  static void removeCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    const SoX3DNodeListEvents * thisp = static_cast<SoX3DNodeListEvents *>(closure);
    if (!SoX3DEvents::canSend(thisp->target)) return;
    for (int i = 0; i < thisp->remove->getNum(); i++) {
      SoNode * node = (*thisp->remove)[i];
      const int index = node ? thisp->target->findNode(node) : -1;
      if (index >= 0) thisp->target->removeNode(index);
    }
  }

  SoMFNode * add;
  SoMFNode * remove;
  SoMFNode * target;
  SoX3DFieldSensor addsensor; // a change of the nodes is not an event
  SoX3DFieldSensor removesensor;
};

#endif // !COIN_SOX3DNODELISTEVENTSP_H
