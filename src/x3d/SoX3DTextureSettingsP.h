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

#ifndef COIN_SOX3DTEXTURESETTINGSP_H
#define COIN_SOX3DTEXTURESETTINGSP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <Inventor/SbBasic.h>
#include <Inventor/elements/SoMultiTextureImageElement.h>
#include <Inventor/misc/SoGLImage.h>

class SoNode;
class SoX3DTextureProperties;

// What the fields of a TextureProperties node mean for SoGLImage.
class SoX3DTextureSettings {
public:
  // The node can be NULL.
  SoX3DTextureSettings(SoNode * node);

  // For the S, T or R axis. The repeat field of the texture is only used without
  // properties.
  SoGLImage::Wrap getWrap(const int axis, const SbBool repeat) const;
  static SoMultiTextureImageElement::Wrap getElementWrap(const SoGLImage::Wrap wrap);

  uint32_t getFlags(void) const;

private:
  const SoX3DTextureProperties * properties;
};

#endif // !COIN_SOX3DTEXTURESETTINGSP_H
