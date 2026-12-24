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

#ifndef COIN_SBMATRIX3_H
#define COIN_SBMATRIX3_H

#include <Inventor/SbBasic.h>

// 3x3 matrices, stored in row-major order as in X3D. A default constructed
// matrix is the identity matrix.

#define SB_MATRIX3_DECLARE(_class_, _type_) \
class _class_ { \
public: \
  _class_(void) { this->makeIdentity(); } \
  _class_(const _type_ a11, const _type_ a12, const _type_ a13, \
          const _type_ a21, const _type_ a22, const _type_ a23, \
          const _type_ a31, const _type_ a32, const _type_ a33) { \
    this->matrix[0][0] = a11; this->matrix[0][1] = a12; this->matrix[0][2] = a13; \
    this->matrix[1][0] = a21; this->matrix[1][1] = a22; this->matrix[1][2] = a23; \
    this->matrix[2][0] = a31; this->matrix[2][1] = a32; this->matrix[2][2] = a33; \
  } \
  void makeIdentity(void) { \
    for (int i = 0; i < 3; i++) { \
      for (int j = 0; j < 3; j++) this->matrix[i][j] = _type_(i == j ? 1 : 0); \
    } \
  } \
  _type_ * operator [](const int row) { return this->matrix[row]; } \
  const _type_ * operator [](const int row) const { return this->matrix[row]; } \
  friend int operator ==(const _class_ & m1, const _class_ & m2) { \
    for (int i = 0; i < 3; i++) { \
      for (int j = 0; j < 3; j++) { \
        if (m1.matrix[i][j] != m2.matrix[i][j]) return FALSE; \
      } \
    } \
    return TRUE; \
  } \
  friend int operator !=(const _class_ & m1, const _class_ & m2) { \
    return !(m1 == m2); \
  } \
private: \
  _type_ matrix[3][3]; \
}

SB_MATRIX3_DECLARE(SbMatrix3f, float);
SB_MATRIX3_DECLARE(SbMatrix3d, double);

#undef SB_MATRIX3_DECLARE

#endif // !COIN_SBMATRIX3_H
