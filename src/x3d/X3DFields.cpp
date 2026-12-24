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

#include <climits>

#include <Inventor/SbVec2s.h>
#include <Inventor/SoInput.h>
#include <Inventor/SoOutput.h>
#include <Inventor/errors/SoReadError.h>
#include <Inventor/X3Dfields/SoMFImage.h>
#include <Inventor/X3Dfields/SoMFMatrix3d.h>
#include <Inventor/X3Dfields/SoMFMatrix3f.h>
#include <Inventor/X3Dfields/SoMFMatrix4d.h>
#include <Inventor/X3Dfields/SoSFMatrix3d.h>
#include <Inventor/X3Dfields/SoSFMatrix3f.h>
#include <Inventor/X3Dfields/SoSFMatrix4d.h>

#include "fields/SoSubFieldP.h"

// The X3D field types Coin does not have already. The names of the field
// types are the same as in X3D. (X3D's SFMatrix4f is SoSFMatrix.)

template <int N, class Matrix> static SbBool
read_matrix(SoInput * in, Matrix & m)
{
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (!in->read(m[i][j])) return FALSE;
    }
  }
  return TRUE;
}

template <int N, class Matrix> static void
write_matrix(SoOutput * out, const Matrix & m)
{
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (!out->isBinary() && (i || j)) out->write(' ');
      out->write(m[i][j]);
    }
  }
}

#define X3D_MATRIX_FIELD_SOURCE(_suffix_, _valtype_, _size_) \
SO_SFIELD_SOURCE(SoSF##_suffix_, _valtype_, const _valtype_ &) \
SO_MFIELD_SOURCE(SoMF##_suffix_, _valtype_, const _valtype_ &) \
void SoSF##_suffix_::initClass(void) \
{ \
  SO_SFIELD_INTERNAL_INIT_CLASS(SoSF##_suffix_); \
} \
void SoMF##_suffix_::initClass(void) \
{ \
  SO_MFIELD_INTERNAL_INIT_CLASS(SoMF##_suffix_); \
} \
SbBool SoSF##_suffix_::readValue(SoInput * in) \
{ \
  return read_matrix<_size_>(in, this->value); \
} \
void SoSF##_suffix_::writeValue(SoOutput * out) const \
{ \
  write_matrix<_size_>(out, this->getValue()); \
} \
SbBool SoMF##_suffix_::read1Value(SoInput * in, int idx) \
{ \
  return read_matrix<_size_>(in, this->values[idx]); \
} \
void SoMF##_suffix_::write1Value(SoOutput * out, int idx) const \
{ \
  write_matrix<_size_>(out, (*this)[idx]); \
}

X3D_MATRIX_FIELD_SOURCE(Matrix3f, SbMatrix3f, 3)
X3D_MATRIX_FIELD_SOURCE(Matrix3d, SbMatrix3d, 3)
X3D_MATRIX_FIELD_SOURCE(Matrix4d, SbDPMatrix, 4)

// *************************************************************************

/*!
  \class SoMFImage SoMFImage.h Inventor/X3Dfields/SoMFImage.h
  \brief The SoMFImage class is a container for SbImage values.

  \ingroup coin_fields

  Each value is stored on file in the same format as in SoSFImage.
*/

SO_MFIELD_SOURCE(SoMFImage, SbImage, const SbImage &)

/*!
  \copydetails SoField::initClass(void)
*/
void
SoMFImage::initClass(void)
{
  SO_MFIELD_INTERNAL_INIT_CLASS(SoMFImage);
}

SbBool
SoMFImage::read1Value(SoInput * in, int idx)
{
  SbVec2s size;
  int nc;
  if (!in->read(size[0]) || !in->read(size[1]) || !in->read(nc)) {
    SoReadError::post(in, "Premature end of file");
    return FALSE;
  }

  const SbBool empty = size[0] == 0 && size[1] == 0 && nc == 0;
  if (!empty &&
      (size[0] <= 0 || size[1] <= 0 || nc <= 0 || nc > 4 ||
       size[0] > INT_MAX / nc / size[1])) {
    SoReadError::post(in, "Invalid image specification %dx%dx%d",
                      size[0], size[1], nc);
    return FALSE;
  }

  SbImage & image = this->values[idx];
  image.setValue(size, nc, NULL);
  if (empty) return TRUE;

  unsigned char * pixels = image.getValue(size, nc);
  const int numbytes = int(size[0]) * int(size[1]) * nc;

  if (in->isBinary()) {
    unsigned char pad[4];
    const int padsize = (4 - numbytes % 4) % 4;
    if (!in->readBinaryArray(pixels, numbytes) ||
        (padsize && !in->readBinaryArray(pad, padsize))) {
      SoReadError::post(in, "Premature end of file");
      return FALSE;
    }
    return TRUE;
  }

  for (int i = 0; i < numbytes; i += nc) {
    unsigned int pixel;
    if (!in->read(pixel)) {
      SoReadError::post(in, "Premature end of file");
      return FALSE;
    }
    for (int j = 0; j < nc; j++) {
      pixels[i + j] = static_cast<unsigned char>((pixel >> (8 * (nc - j - 1))) & 0xff);
    }
  }
  return TRUE;
}

void
SoMFImage::write1Value(SoOutput * out, int idx) const
{
  SbVec2s size;
  int nc;
  const unsigned char * pixels = (*this)[idx].getValue(size, nc);
  if (!pixels) {
    size.setValue(0, 0);
    nc = 0;
  }
  const int numbytes = int(size[0]) * int(size[1]) * nc;

  out->write(size[0]);
  if (!out->isBinary()) out->write(' ');
  out->write(size[1]);
  if (!out->isBinary()) out->write(' ');
  out->write(nc);

  if (out->isBinary()) {
    const unsigned char pad[4] = { 0, 0, 0, 0 };
    const int padsize = (4 - numbytes % 4) % 4;
    if (numbytes) out->writeBinaryArray(pixels, numbytes);
    if (padsize) out->writeBinaryArray(pad, padsize);
    return;
  }

  for (int i = 0; i < numbytes; i += nc) {
    unsigned int pixel = 0;
    for (int j = 0; j < nc; j++) pixel = (pixel << 8) | pixels[i + j];
    if ((i / nc) % 8 == 0) {
      out->write('\n');
      out->indent();
    }
    else {
      out->write(' ');
    }
    out->write(pixel);
  }
}

#endif // HAVE_X3D
