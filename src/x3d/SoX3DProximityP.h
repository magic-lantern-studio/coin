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
