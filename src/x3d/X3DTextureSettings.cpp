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
