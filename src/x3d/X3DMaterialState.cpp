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
