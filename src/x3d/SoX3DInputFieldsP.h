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
