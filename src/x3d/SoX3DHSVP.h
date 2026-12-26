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

#ifndef COIN_SOX3DHSVP_H
#define COIN_SOX3DHSVP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <Inventor/SbColor.h>

// Interpolates between two colors as an SoX3DColorInterpolator does.
inline SbColor
so_x3d_interpolate_hsv(const SbColor & from, const SbColor & to, const float weight)
{
  float a[3], b[3];
  from.getHSVValue(a);
  to.getHSVValue(b);

  // Gray has no hue and black has no saturation either, so use those of the
  // other color.
  if (a[2] == 0.0f) a[1] = b[1];
  if (b[2] == 0.0f) b[1] = a[1];
  if (a[1] == 0.0f || a[2] == 0.0f) a[0] = b[0];
  if (b[1] == 0.0f || b[2] == 0.0f) b[0] = a[0];

  // Hue is an angle, where 1 is a full circle. Go the shortest way.
  if (b[0] - a[0] > 0.5f) a[0] += 1.0f;
  else if (a[0] - b[0] > 0.5f) b[0] += 1.0f;

  float hsv[3];
  for (int i = 0; i < 3; i++) hsv[i] = a[i] + (b[i] - a[i]) * weight;
  if (hsv[0] >= 1.0f) hsv[0] -= 1.0f;
  SbColor color;
  color.setHSVValue(hsv);
  return color;
}

#endif // !COIN_SOX3DHSVP_H
