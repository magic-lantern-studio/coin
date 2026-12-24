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

#ifndef COIN_SOX3DINPUTFIELDSP_H
#define COIN_SOX3DINPUTFIELDSP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <memory>
#include <vector>

#include <Inventor/fields/SoField.h>
#include <Inventor/sensors/SoFieldSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"

// For the input-only fields, like set_coordIndex, which just set another
// field. Events are processed immediately.
class SoX3DInputFields {
public:
  void add(SoField * input, SoField * target) {
    this->links.push_back(std::unique_ptr<Link>(new Link(input, target)));
    this->links.back()->sensor.attach(input);
  }
  // Copying the event fields of a node should not trigger the events.
  void detach(void) {
    for (size_t i = 0; i < this->links.size(); i++) this->links[i]->sensor.detach();
  }
  void attach(void) {
    for (size_t i = 0; i < this->links.size(); i++) {
      this->links[i]->sensor.attach(this->links[i]->input);
    }
  }

private:
  struct Link {
    Link(SoField * inputfield, SoField * targetfield)
      : input(inputfield), target(targetfield), sensor(Link::changed, this) {
      this->sensor.setPriority(0);
    }
    static void changed(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
      Link * link = static_cast<Link *>(closure);
      if (SoX3DEvents::canSend(link->target)) link->target->copyFrom(*link->input);
    }
    SoField * input;
    SoField * target;
    SoFieldSensor sensor;
  };
  std::vector<std::unique_ptr<Link> > links;
};

#endif // !COIN_SOX3DINPUTFIELDSP_H
