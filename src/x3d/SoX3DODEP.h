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
