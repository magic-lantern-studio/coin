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

#ifndef COIN_SOX3DMATERIALSTATEP_H
#define COIN_SOX3DMATERIALSTATEP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <Inventor/fields/SoSFColor.h>
#include <Inventor/fields/SoSFFloat.h>

#include "x3d/SoX3DColorPackerP.h"

class SoNode;
class SoState;

// Sets the values of a material in the state. SoLazyElement keeps a pointer to the
// transparency, so this must live as long as the node.
class SoX3DMaterialState {
public:
  struct Fields {
    const SoSFFloat & ambientIntensity;
    const SoSFColor & diffuseColor;
    const SoSFColor & emissiveColor;
    const SoSFFloat & shininess;
    const SoSFColor & specularColor;
    const SoSFFloat & transparency;
  };

  SoX3DMaterialState(void) : transparency(0.0f) { }
  // The last argument is for shapes with another side which is transparent.
  void set(SoState * state, SoNode * node, const Fields & fields, const SbBool othertransparent = FALSE);

private:
  float transparency;
  SoX3DColorPacker packer;
};

#endif // !COIN_SOX3DMATERIALSTATEP_H
