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
