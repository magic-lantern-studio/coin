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

/*!
  \class SoX3DSquadOrientationInterpolator SoX3DSquadOrientationInterpolator.h Inventor/X3Dnodes/SoX3DSquadOrientationInterpolator.h
  \brief The SoX3DSquadOrientationInterpolator class is the X3D SquadOrientationInterpolator node.

  \ingroup coin_X3Dnodes

  It interpolates smoothly between rotations, with spherical cubic interpolation. See
  ISO/IEC 19775-1, 19.4.13.
*/

/*!
  \var SoMFRotation SoX3DSquadOrientationInterpolator::keyValue
  The rotation for each key.
*/

/*!
  \var SoSFBool SoX3DSquadOrientationInterpolator::normalizeVelocity
  Not used, as the node has no velocities.
*/

/*!
  \var SoSFRotation SoX3DSquadOrientationInterpolator::value_changed
  Event sent with the interpolated rotation.
*/

#include <Inventor/X3Dnodes/SoX3DSquadOrientationInterpolator.h>

#include <cmath>

#include <Inventor/SbVec4f.h>

#include "x3d/SoX3DMacrosP.h"

// The product of the inverse of a unit quaternion with another one.
static SbVec4f
divide(const SbVec4f & a, const SbVec4f & b)
{
  const SbVec3f u(-a[0], -a[1], -a[2]), v(b[0], b[1], b[2]);
  const SbVec3f result = v * a[3] + u * b[3] + u.cross(v);
  return SbVec4f(result[0], result[1], result[2], a[3] * b[3] - u.dot(v));
}

static SbVec3f
get_logarithm(const SbVec4f & q)
{
  const SbVec3f axis(q[0], q[1], q[2]);
  const float length = axis.length();
  return length > 0.0f ? axis * (std::atan2(length, q[3]) / length) : axis;
}

// Without choosing the shortest way, as that would not be smooth.
static SbVec4f
slerp(const SbVec4f & from, const SbVec4f & to, const float weight)
{
  const float angle = std::acos(SbClamp(from.dot(to), -1.0f, 1.0f)), sine = std::sin(angle);
  if (sine < 1e-5f) return from * (1.0f - weight) + to * weight;
  return from * (std::sin((1.0f - weight) * angle) / sine) + to * (std::sin(weight * angle) / sine);
}

// The additional value which makes it smooth at q.
static SbVec4f
get_control(const SbVec4f & before, const SbVec4f & q, const SbVec4f & after)
{
  const SbVec3f v = (get_logarithm(divide(q, before)) + get_logarithm(divide(q, after))) * -0.25f;
  const float angle = v.length();
  const SbVec3f u = angle > 0.0f ? v * (std::sin(angle) / angle) : v;
  const float w = std::cos(angle);
  const SbVec3f axis(q[0], q[1], q[2]);
  const SbVec3f result = u * q[3] + axis * w + axis.cross(u);
  return SbVec4f(result[0], result[1], result[2], q[3] * w - axis.dot(u));
}

SO_NODE_SOURCE(SoX3DSquadOrientationInterpolator);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSquadOrientationInterpolator::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSquadOrientationInterpolator);
}

/*!
  Constructor.
*/
SoX3DSquadOrientationInterpolator::SoX3DSquadOrientationInterpolator(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSquadOrientationInterpolator);
  SO_X3D_ADD_FIELDS_SquadOrientationInterpolator();
}

/*!
  Destructor.
*/
SoX3DSquadOrientationInterpolator::~SoX3DSquadOrientationInterpolator()
{
}

// Doc in parent
void
SoX3DSquadOrientationInterpolator::interpolate(const float fraction)
{
  float weight;
  const int i = this->findInterval(fraction, this->keyValue.getNum(), weight);
  if (i < 0) return;

  const SbRotation * values = this->keyValue.getValues(0);
  if (weight == 0.0f) {
    this->value_changed.setValue(values[i]);
    return;
  }
  // The two values, and those before and after them, if there are any. Quaternions with
  // the opposite sign are the same rotation, so the closest ones are used.
  const int last = SbMin(this->key.getNum(), this->keyValue.getNum()) - 1;
  SbVec4f q[4];
  for (int j = 0; j < 4; j++) {
    q[j] = SbVec4f(values[SbClamp(i - 1 + j, 0, last)].getValue());
    if (j > 0 && q[j].dot(q[j - 1]) < 0.0f) q[j].negate();
  }
  const SbVec4f from = i > 0 ? get_control(q[0], q[1], q[2]) : q[1];
  const SbVec4f to = i + 1 < last ? get_control(q[1], q[2], q[3]) : q[2];
  const SbVec4f result = slerp(slerp(q[1], q[2], weight), slerp(from, to, weight), 2.0f * weight * (1.0f - weight));
  this->value_changed.setValue(SbRotation(result.getValue()));
}

#endif // HAVE_X3D
