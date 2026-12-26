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

#include "x3d/SoX3DMaterialStateP.h"

#include <Inventor/elements/SoOverrideElement.h>
#include <Inventor/nodes/SoNode.h>

void
SoX3DMaterialState::set(SoState * state, SoNode * node, const Fields & fields, const SbBool othertransparent)
{
  const uint32_t overridden = SoOverrideElement::getFlags(state);
  const SbBool override = node->isOverride();
  uint32_t mask = 0;

  // The flags for diffuse color and transparency are the same bit, so test
  // all of them before setting any.
#define USE_MATERIAL_PART(_field_, _flag_, _mask_, _setoverride_) \
  if (!fields._field_.isIgnored() && !(overridden & SoOverrideElement::_flag_)) { \
    mask |= SoLazyElement::_mask_; \
    if (override) SoOverrideElement::_setoverride_(state, node, TRUE); \
  }
  USE_MATERIAL_PART(diffuseColor, AMBIENT_COLOR, AMBIENT_MASK, setAmbientColorOverride)
  USE_MATERIAL_PART(diffuseColor, DIFFUSE_COLOR, DIFFUSE_MASK, setDiffuseColorOverride)
  USE_MATERIAL_PART(emissiveColor, EMISSIVE_COLOR, EMISSIVE_MASK, setEmissiveColorOverride)
  USE_MATERIAL_PART(specularColor, SPECULAR_COLOR, SPECULAR_MASK, setSpecularColorOverride)
  USE_MATERIAL_PART(shininess, SHININESS, SHININESS_MASK, setShininessOverride)
  USE_MATERIAL_PART(transparency, TRANSPARENCY, TRANSPARENCY_MASK, setTransparencyOverride)
#undef USE_MATERIAL_PART

  if (!mask) return;

  this->transparency = SbClamp(fields.transparency.getValue(), 0.0f, 1.0f);
  SbColor ambient = fields.diffuseColor.getValue();
  if (!fields.ambientIntensity.isIgnored()) ambient *= fields.ambientIntensity.getValue();

  SoLazyElement::setMaterials(state, node, mask,
                              this->packer.get(),
                              &fields.diffuseColor.getValue(), 1,
                              &this->transparency, 1,
                              ambient,
                              fields.emissiveColor.getValue(),
                              fields.specularColor.getValue(),
                              SbClamp(fields.shininess.getValue(), 0.0f, 1.0f),
                              this->transparency > 0.0f || othertransparent);
}

#endif // HAVE_X3D
