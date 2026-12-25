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

#include "x3d/SoX3DTextureSettingsP.h"

#include <cstring>

#include <Inventor/X3Dnodes/SoX3DTextureProperties.h>
#include <Inventor/errors/SoDebugError.h>

static SoGLImage::Wrap
get_wrap(const SbString & mode)
{
  if (mode == "CLAMP") return SoGLImage::CLAMP;
  if (mode == "CLAMP_TO_EDGE") return SoGLImage::CLAMP_TO_EDGE;
  if (mode == "CLAMP_TO_BOUNDARY") return SoGLImage::CLAMP_TO_BORDER;
  if (mode != "REPEAT") {
    static SbBool first = TRUE;
    if (first) {
      first = FALSE;
      SoDebugError::postWarning("SoX3DTextureProperties",
                                "Texture boundary mode \"%s\" is not supported, "
                                "using \"REPEAT\".", mode.getString());
    }
  }
  return SoGLImage::REPEAT;
}

SoX3DTextureSettings::SoX3DTextureSettings(SoNode * node)
  : properties(NULL)
{
  if (node && node->isOfType(SoX3DTextureProperties::getClassTypeId())) {
    this->properties = static_cast<SoX3DTextureProperties *>(node);
  }
}

SoGLImage::Wrap
SoX3DTextureSettings::getWrap(const int axis, const SbBool repeat) const
{
  if (!this->properties) return repeat ? SoGLImage::REPEAT : SoGLImage::CLAMP_TO_EDGE;
  return get_wrap(axis == 0 ? this->properties->boundaryModeS.getValue() :
                  axis == 1 ? this->properties->boundaryModeT.getValue() :
                  this->properties->boundaryModeR.getValue());
}

SoMultiTextureImageElement::Wrap
SoX3DTextureSettings::getElementWrap(const SoGLImage::Wrap wrap)
{
  return wrap == SoGLImage::REPEAT ? SoMultiTextureImageElement::REPEAT :
    wrap == SoGLImage::CLAMP_TO_BORDER ? SoMultiTextureImageElement::CLAMP_TO_BORDER :
    SoMultiTextureImageElement::CLAMP;
}

// Without a properties node, the texture quality in the state decides.
uint32_t
SoX3DTextureSettings::getFlags(void) const
{
  const SoX3DTextureProperties * p = this->properties;
  if (!p) return SoGLImage::USE_QUALITY_VALUE;
  uint32_t flags = 0;

  const SbString & mag = p->magnificationFilter.getValue();
  if (mag != "FASTEST" && mag != "NEAREST_PIXEL") flags |= SoGLImage::LINEAR_MAG_FILTER;

  // SoGLImage uses LINEAR_MIPMAP_FILTER for the filter within a mipmap level
  // and LINEAR_MIN_FILTER for the one between them. Without mipmaps, the latter
  // is for the texture itself.
  const SbString & min = p->minificationFilter.getValue();
  const SbBool nearest =
    min == "FASTEST" || strncmp(min.getString(), "NEAREST_PIXEL", 13) == 0;
  if (!p->generateMipMaps.getValue() || min == "AVG_PIXEL" || min == "NEAREST_PIXEL") {
    flags |= SoGLImage::NO_MIPMAP;
    if (!nearest) flags |= SoGLImage::LINEAR_MIN_FILTER;
  }
  else {
    if (!nearest) flags |= SoGLImage::LINEAR_MIPMAP_FILTER;
    if (min != "FASTEST" && !strstr(min.getString(), "NEAREST_MIPMAP")) {
      flags |= SoGLImage::LINEAR_MIN_FILTER;
    }
  }

  const SbString & compression = p->textureCompression.getValue();
  if (compression == "LOW" || compression == "MEDIUM" || compression == "HIGH") {
    flags |= SoGLImage::COMPRESSED;
  }
  return flags;
}

#endif // HAVE_X3D
