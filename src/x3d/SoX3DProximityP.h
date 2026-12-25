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

#ifndef COIN_SOX3DPROXIMITYP_H
#define COIN_SOX3DPROXIMITYP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <cmath>

#include <Inventor/SbMatrix.h>
#include <Inventor/SbTime.h>
#include <Inventor/SbVec3f.h>

#include "x3d/SoX3DViewP.h"

// The box of a proximity sensor.
class SoX3DProximity {
public:
  SoX3DProximity(const SbVec3f & boxcenter, const SbVec3f & boxsize) : center(boxcenter), size(boxsize) { }

  SbBool contains(const SbVec3f & point) const {
    const SbVec3f offset = point - this->center;
    for (int i = 0; i < 3; i++) {
      if (!(this->size[i] > 0.0f) || !(std::fabs(offset[i]) <= this->size[i] / 2)) return FALSE;
    }
    return TRUE;
  }

  // The time when the viewer passed the side of the box, if it moved in a straight
  // line since the last time.
  SbTime getTime(const SoX3DView & view, const SbMatrix & instance, const SbBool entering) const {
    if (!view.hasprevious) return view.time;
    const SbMatrix inverse = instance.inverse();
    SbVec3f from, to;
    inverse.multVecMatrix(view.previousposition, from);
    view.cameratoscene.multVecMatrix(SbVec3f(0.0f, 0.0f, 0.0f), to);
    inverse.multVecMatrix(to, to);
    if (this->contains(from) == entering) return view.time; // the box has moved
    // The part of the way which is in the box.
    float first = 0.0f, last = 1.0f;
    for (int i = 0; i < 3; i++) {
      const float middle = this->center[i], half = this->size[i] / 2;
      const float move = to[i] - from[i];
      if (move == 0.0f) continue;
      const float a = (middle - half - from[i]) / move, b = (middle + half - from[i]) / move;
      first = SbMax(first, SbMin(a, b));
      last = SbMin(last, SbMax(a, b));
    }
    const double part = SbClamp(entering ? first : last, 0.0f, 1.0f);
    return view.previoustime + (view.time - view.previoustime) * part;
  }

private:
  SbVec3f center, size;
};

#endif // !COIN_SOX3DPROXIMITYP_H
