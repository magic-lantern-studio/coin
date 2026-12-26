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

#ifndef COIN_SOX3DODEP_H
#define COIN_SOX3DODEP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#ifdef HAVE_X3D_PHYSICS

#include <cmath>
#include <cstdarg>

#include <Inventor/SbDPRotation.h>
#include <Inventor/SbVec3d.h>

#include <ode/ode.h>

// The library can stop the program if it gets a value which is not valid, so all of them must be checked
// before. Also used for NaN.
inline double
so_x3d_limit(const double value, const double low, const double high, const double otherwise)
{
  if (std::isnan(value)) return otherwise;
  return value < low ? low : (value > high ? high : value);
}

inline SbVec3d
so_x3d_limit(const SbVec3d & value, const double most)
{
  return SbVec3d(so_x3d_limit(value[0], -most, most, 0.0), so_x3d_limit(value[1], -most, most, 0.0), so_x3d_limit(value[2], -most, most, 0.0));
}

inline SbDPRotation
so_x3d_limit(const SbDPRotation & value)
{
  const double * q = value.getValue();
  const double length = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
  if (!std::isfinite(length) || length < 1e-6) return SbDPRotation::identity();
  return SbDPRotation(q[0] / length, q[1] / length, q[2] / length, q[3] / length);
}

// While it exists, what would stop the program throws an SoX3DODEGuard::Failure instead. The objects of the
// library must not be used after that, not even to destroy them. Messages are not shown.
class SoX3DODEGuard {
public:
  struct Failure { };
  SoX3DODEGuard(void) : error(dGetErrorHandler()), debug(dGetDebugHandler()), message(dGetMessageHandler()) {
    dSetErrorHandler(SoX3DODEGuard::fail);
    dSetDebugHandler(SoX3DODEGuard::fail);
    dSetMessageHandler(SoX3DODEGuard::ignore);
  }
  ~SoX3DODEGuard() {
    dSetErrorHandler(this->error);
    dSetDebugHandler(this->debug);
    dSetMessageHandler(this->message);
  }

private:
  SoX3DODEGuard(const SoX3DODEGuard &); // not implemented
  SoX3DODEGuard & operator=(const SoX3DODEGuard &);

  static void fail(int, const char *, va_list) { throw Failure(); }
  static void ignore(int, const char *, va_list) { }

  dMessageFunction * error;
  dMessageFunction * debug;
  dMessageFunction * message;
};

// The real part is the last one in Coin, and the first one in the library.
inline void
so_x3d_to_ode(const SbDPRotation & rotation, dQuaternion q)
{
  const double * values = rotation.getValue();
  q[0] = dReal(values[3]);
  for (int i = 0; i < 3; i++) q[i + 1] = dReal(values[i]);
}

#endif // HAVE_X3D_PHYSICS

#endif // !COIN_SOX3DODEP_H
