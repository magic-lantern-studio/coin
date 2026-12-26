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
