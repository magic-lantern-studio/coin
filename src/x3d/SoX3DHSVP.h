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
