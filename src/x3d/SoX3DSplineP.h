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

#ifndef COIN_SOX3DSPLINEP_H
#define COIN_SOX3DSPLINEP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <cmath>

#include <Inventor/SbVec2f.h>
#include <Inventor/SbVec3f.h>

// Hermite splines through the values of an interpolator, see ISO/IEC 19775-1, 19.2.4.
template <class Type> class SoX3DSpline {
public:
  const float * keys;
  const Type * values;
  const Type * velocities; // there are 0, 2 or as many as there are values
  int num;
  int numvelocities;
  SbBool closed;
  SbBool normalize;

  // The value between that with the index and the next one.
  Type get(const int index, const float s) const {
    const float s2 = s * s, s3 = s2 * s;
    return this->values[index] * (2.0f * s3 - 3.0f * s2 + 1.0f) + this->values[index + 1] * (3.0f * s2 - 2.0f * s3) +
      this->getTangent(index, TRUE) * (s3 - 2.0f * s2 + s) + this->getTangent(index + 1, FALSE) * (s3 - s2);
  }

private:
  static float length(const float value) { return std::fabs(value); }
  static float length(const SbVec2f & value) { return value.length(); }
  static float length(const SbVec3f & value) { return value.length(); }

  // NULL if it has to be computed.
  const Type * getVelocity(const int index) const {
    if (this->numvelocities == this->num) return this->velocities + index;
    if (this->numvelocities == 2 && index == 0) return this->velocities;
    if (this->numvelocities == 2 && index == this->num - 1) return this->velocities + 1;
    return NULL;
  }

  SbBool isClosed(void) const {
    return this->closed && this->num > 2 && this->values[0] == this->values[this->num - 1] &&
      !(this->getVelocity(0) && this->getVelocity(this->num - 1));
  }

  Type getTangent(const int index, const SbBool leaving) const {
    const int last = this->num - 1;
    const SbBool atend = index == 0 || index == last;
    const Type * velocity = this->getVelocity(index);
    // The first and the last value are the same one if it is closed.
    const int before = index == 0 ? last - 1 : index - 1, after = index == last ? 1 : index + 1;
    Type tangent = this->values[index] * 0.0f;
    if (velocity) {
      tangent = *velocity;
      const float size = length(tangent);
      if (this->normalize && size > 0.0f) {
        float total = 0.0f;
        for (int i = 0; i < last; i++) total += length(this->values[i + 1] - this->values[i]);
        tangent = tangent * (total / size);
      }
    }
    else if (!atend || this->isClosed()) tangent = (this->values[after] - this->values[before]) * 0.5f;
    if (atend && !this->isClosed()) return tangent;

    // The standard has these factors for keys which do not have the same distance.
    const float previous = index == 0 ? this->keys[last] - this->keys[last - 1] : this->keys[index] - this->keys[index - 1];
    const float next = index == last ? this->keys[1] - this->keys[0] : this->keys[index + 1] - this->keys[index];
    const float sum = previous + next;
    return sum > 0.0f ? tangent * (2.0f * (leaving ? previous : next) / sum) : tangent;
  }
};

#endif // !COIN_SOX3DSPLINEP_H
