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
