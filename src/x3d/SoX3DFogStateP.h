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

#ifndef COIN_SOX3DFOGSTATEP_H
#define COIN_SOX3DFOGSTATEP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <cmath>

#include <Inventor/elements/SoEnvironmentElement.h>
#include <Inventor/fields/SoSFColor.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFString.h>
#include <Inventor/misc/SoState.h>

// What Fog and LocalFog have in common. The visibility is in the coordinate system of the
// viewer. Without it, the fog is not used.
inline void
so_x3d_set_fog(SoState * state, SoNode * node, const SoSFColor & color, const SoSFString & fogtype, const float visibility)
{
  if (!(visibility > 0.0f)) return;
  float intensity, oldvisibility, start;
  SbColor ambient, oldcolor;
  SbVec3f attenuation;
  int32_t type;
  SoEnvironmentElement::get(state, intensity, ambient, attenuation, type, oldcolor, oldvisibility, start);
  type = fogtype.getValue() == "EXPONENTIAL" ? SoEnvironmentElement::FOG : SoEnvironmentElement::HAZE;
  SoEnvironmentElement::set(state, node, intensity, ambient, attenuation, type, color.getValue(), visibility, 0.0f);
}

#endif // !COIN_SOX3DFOGSTATEP_H
