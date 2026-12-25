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

#include "x3d/SoX3DLayoutElementP.h"

#include <cmath>

#include <Inventor/SbLine.h>
#include <Inventor/SbViewVolume.h>
#include <Inventor/actions/SoAudioRenderAction.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoHandleEventAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoViewVolumeElement.h>
#include <Inventor/elements/SoViewportRegionElement.h>
#include <Inventor/fields/SoMFFloat.h>
#include <Inventor/system/gl.h>

#include "x3d/SoX3DCubeMapsP.h"
#include "x3d/SoX3DLayersP.h"

static SoX3DLayers::Current &
get_current(void)
{
  static thread_local SoX3DLayers::Current current;
  return current;
}

const SoX3DLayers::Current &
SoX3DLayers::get(void)
{
  return get_current();
}

SoX3DLayers::Scope::Scope(const Current & current)
  : old(get_current())
{
  get_current() = current;
}

SoX3DLayers::Scope::~Scope()
{
  get_current() = this->old;
}

SO_ELEMENT_SOURCE(SoX3DLayoutElement);

void
SoX3DLayoutElement::initClass(void)
{
  SO_ELEMENT_INIT_CLASS(SoX3DLayoutElement, inherited);
  SO_ENABLE(SoAudioRenderAction, SoX3DLayoutElement);
  SO_ENABLE(SoCallbackAction, SoX3DLayoutElement);
  SO_ENABLE(SoGLRenderAction, SoX3DLayoutElement);
  SO_ENABLE(SoGetBoundingBoxAction, SoX3DLayoutElement);
  SO_ENABLE(SoGetMatrixAction, SoX3DLayoutElement);
  SO_ENABLE(SoGetPrimitiveCountAction, SoX3DLayoutElement);
  SO_ENABLE(SoHandleEventAction, SoX3DLayoutElement);
  SO_ENABLE(SoRayPickAction, SoX3DLayoutElement);
}

SoX3DLayoutElement::~SoX3DLayoutElement()
{
}

SoX3DLayoutElement::Values::Values(void)
  : hassurface(FALSE), hasclip(FALSE), cliprectangle(0.0f, 0.0f, 0.0f, 0.0f), haslayout(FALSE),
    center(0.0f, 0.0f), size(0.0f, 0.0f), scale(1.0f, 1.0f)
{
}

SbBool
SoX3DLayoutElement::Values::operator==(const Values & other) const
{
  if (this->hassurface != other.hassurface || this->hasclip != other.hasclip || this->haslayout != other.haslayout) return FALSE;
  if (this->hassurface && !(this->surface == other.surface)) return FALSE;
  if (this->hasclip && this->cliprectangle != other.cliprectangle) return FALSE;
  return !this->haslayout || (this->center == other.center && this->size == other.size && this->scale == other.scale);
}

void
SoX3DLayoutElement::Values::clip(const SbVec4f & rectangle)
{
  SbVec4f result;
  for (int i = 0; i < 4; i++) result[i] = std::floor(rectangle[i] + 0.5f);
  for (int i = 0; i < 2 && this->hasclip; i++) {
    result[i] = SbMax(result[i], this->cliprectangle[i]);
    result[i + 2] = SbMin(result[i + 2], this->cliprectangle[i + 2]);
  }
  for (int i = 0; i < 2; i++) result[i + 2] = SbMax(result[i + 2], result[i]);
  this->hasclip = TRUE;
  this->cliprectangle = result;
}

const SoX3DLayoutElement::Values &
SoX3DLayoutElement::get(SoState * state)
{
  static const Values standard;
  if (!state->isElementEnabled(classStackIndex)) return standard;
  return static_cast<const SoX3DLayoutElement *>(SoElement::getConstElement(state, classStackIndex))->values;
}

void
SoX3DLayoutElement::set(SoState * state, const Values & values)
{
  if (!state->isElementEnabled(classStackIndex)) return;
  SoX3DLayoutElement * element = static_cast<SoX3DLayoutElement *>(SoElement::getElement(state, classStackIndex));
  if (element) element->values = values;
}

const SbViewportRegion &
SoX3DLayoutElement::getSurface(SoState * state)
{
  static const SbViewportRegion standard(100, 100);
  const Values & values = SoX3DLayoutElement::get(state);
  if (values.hassurface) return values.surface;
  return state->isElementEnabled(SoViewportRegionElement::getClassStackIndex()) ? SoViewportRegionElement::get(state) : standard;
}

void
SoX3DLayoutElement::clip(SoState * state, const SoMFFloat & boundary)
{
  float parts[4] = { 0.0f, 1.0f, 0.0f, 1.0f };
  for (int i = 0; i < 4 && boundary.getNum() >= 4; i++) parts[i] = SbClamp(boundary[i], 0.0f, 1.0f);
  const SbViewportRegion & surface = SoX3DLayoutElement::getSurface(state);
  const SbVec2s origin = surface.getViewportOriginPixels(), pixels = surface.getViewportSizePixels();
  Values values = SoX3DLayoutElement::get(state);
  values.clip(SbVec4f(origin[0] + parts[0] * pixels[0], origin[1] + parts[2] * pixels[1],
                      origin[0] + parts[1] * pixels[0], origin[1] + parts[3] * pixels[1]));
  SoX3DLayoutElement::set(state, values);
}

SbBool
SoX3DLayoutElement::getWorldRay(SoRayPickAction * action, SbVec3f & position, SbVec3f & direction)
{
  const SbMatrix matrix = SoModelMatrixElement::get(action->getState());
  if (!action->hasWorldSpaceRay() || matrix.det4() == 0.0f) return FALSE;
  // The action only gives it in the coordinate system of an object. Each shape sets its own.
  action->setObjectSpace();
  const SbLine line = action->getLine();
  matrix.multVecMatrix(line.getPosition(), position);
  matrix.multDirMatrix(line.getDirection(), direction);
  (void) direction.normalize();
  return TRUE;
}

SbBool
SoX3DLayoutElement::isPickInside(SoRayPickAction * action)
{
  SoState * state = action->getState();
  const Values & values = SoX3DLayoutElement::get(state);
  SbVec3f position, direction;
  if (!values.hasclip || !getWorldRay(action, position, direction)) return TRUE;
  const SbViewVolume & volume = SoViewVolumeElement::get(state);
  if (!(volume.getDepth() > 0.0f)) return TRUE;
  const SbViewportRegion & region = SoViewportRegionElement::get(state);
  SbVec3f point;
  volume.projectToScreen(position, point);
  // A pixel at the right edge is outside. Half of one is more than the error of all this.
  for (int i = 0; i < 2; i++) {
    const float pixel = region.getViewportOriginPixels()[i] + point[i] * region.getViewportSizePixels()[i];
    if (pixel < values.cliprectangle[i] - 0.5f || pixel >= values.cliprectangle[i + 2] - 0.5f) return FALSE;
  }
  return TRUE;
}

SoX3DLayoutElement::Scissor::Scissor(SoState * state)
{
  const Values & values = SoX3DLayoutElement::get(state);
  this->enabled = values.hasclip && !SoX3DCubeMaps::isRendering(); // that is not the window
  if (!this->enabled) return;
  const SbVec4f & rectangle = values.cliprectangle;
  glPushAttrib(GL_SCISSOR_BIT);
  glEnable(GL_SCISSOR_TEST);
  glScissor(GLint(rectangle[0]), GLint(rectangle[1]), GLsizei(rectangle[2] - rectangle[0]), GLsizei(rectangle[3] - rectangle[1]));
}

SoX3DLayoutElement::Scissor::~Scissor()
{
  if (this->enabled) glPopAttrib();
}

// Doc in parent
void
SoX3DLayoutElement::init(SoState * state)
{
  inherited::init(state);
  this->values = Values();
}

// Doc in parent
void
SoX3DLayoutElement::push(SoState * state)
{
  inherited::push(state);
  this->values = static_cast<const SoX3DLayoutElement *>(this->getNextInStack())->values;
}

// Doc in parent
SbBool
SoX3DLayoutElement::matches(const SoElement * element) const
{
  return this->values == static_cast<const SoX3DLayoutElement *>(element)->values;
}

// Doc in parent
SoElement *
SoX3DLayoutElement::copyMatchInfo(void) const
{
  SoX3DLayoutElement * element = static_cast<SoX3DLayoutElement *>(this->getTypeId().createInstance());
  element->values = this->values;
  return element;
}

#endif // HAVE_X3D
