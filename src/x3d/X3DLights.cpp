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

#include "x3d/SoX3DLightsP.h"

#include <Inventor/SbColor4f.h>
#include <Inventor/elements/SoGLLightIdElement.h>
#include <Inventor/elements/SoLightElement.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoViewingMatrixElement.h>
#include <Inventor/lists/SoNodeList.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/system/gl.h>

// Grouping nodes and the scene add the lights before the other children are
// traversed. They must not be added again when they are reached.
SbBool
SoX3DLights::isAdded(SoState * state, const SoNode * light)
{
  const SoNodeList & lights = SoLightElement::getLights(state);
  if (lights.find(light) < 0) return FALSE;
  const SbMatrix matrix = SoModelMatrixElement::get(state) * SoViewingMatrixElement::get(state);
  for (int i = 0; i < lights.getLength(); i++) {
    if (lights[i] == light && SoLightElement::getMatrix(state, i).equals(matrix, 1e-4f)) return TRUE;
  }
  return FALSE;
}

void
SoX3DLights::setAmbient(SoState * state, const SbColor & color, const float intensity)
{
  const int index = SoGLLightIdElement::get(state);
  if (index < 0) return; // too many lights
  const SbColor ambient = color * intensity;
  const float values[] = { ambient[0], ambient[1], ambient[2], 1.0f };
  glLightfv(GLenum(GL_LIGHT0 + index), GL_AMBIENT, values);
}

void
SoX3DLights::setAttenuation(SoState * state, const SbVec3f & attenuation)
{
  const int index = SoGLLightIdElement::get(state);
  if (index < 0) return;
  const GLenum light = GLenum(GL_LIGHT0 + index);
  // The standard has 0 0 0 as the same as 1 0 0.
  const SbBool none = attenuation == SbVec3f(0.0f, 0.0f, 0.0f);
  glLightf(light, GL_CONSTANT_ATTENUATION, none ? 1.0f : attenuation[0]);
  glLightf(light, GL_LINEAR_ATTENUATION, attenuation[1]);
  glLightf(light, GL_QUADRATIC_ATTENUATION, attenuation[2]);
}

#endif // HAVE_X3D
