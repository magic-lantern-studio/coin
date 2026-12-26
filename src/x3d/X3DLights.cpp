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
