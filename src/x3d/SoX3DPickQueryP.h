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

#ifndef COIN_SOX3DPICKQUERYP_H
#define COIN_SOX3DPICKQUERYP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <Inventor/SbMatrix.h>
#include <Inventor/SbVec3f.h>
#include <Inventor/fields/SoMFVec3f.h>
#include <vector>

#include "x3d/SoX3DPickerP.h"

// What a pick sensor is asked for, and what it has found.
class SoX3DPickQuery {
public:
  SoX3DPickQuery(SoX3DPicker & scenepicker) : picker(scenepicker), bounds(TRUE) { }

  // Sends an event with something for each hit, if it is not the same as before.
  void send(SoMFVec3f & field, SbVec3f SoX3DPicker::Hit::*member) const {
    std::vector<SbVec3f> values;
    for (size_t i = 0; i < this->hits.size(); i++) values.push_back(this->hits[i].*member);
    const int num = int(values.size());
    SbBool same = field.getNum() == num;
    for (int i = 0; i < num && same; i++) same = field[i] == values[i];
    if (same) return;
    const SbBool notify = field.enableNotify(FALSE);
    field.setNum(num);
    if (num) field.setValues(0, num, &values[0]);
    (void) field.enableNotify(notify);
    field.touch();
  }

  SoX3DPicker & picker;
  SoX3DPicker::Objects objects;
  SbMatrix matrix; // of the sensor
  SbBool bounds;   // only use the bounding boxes
  SoX3DPicker::Hits hits;
};

#endif // !COIN_SOX3DPICKQUERYP_H
