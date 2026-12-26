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

#ifndef COIN_SOX3DTEXTUREUNITSP_H
#define COIN_SOX3DTEXTUREUNITSP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <Inventor/SbImage.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoGLMultiTextureImageElement.h>
#include <Inventor/elements/SoLazyElement.h>
#include <Inventor/elements/SoMultiTextureEnabledElement.h>
#include <Inventor/elements/SoOverrideElement.h>
#include <Inventor/elements/SoTextureCombineElement.h>
#include <Inventor/elements/SoTextureUnitElement.h>
#include <Inventor/misc/SoGLImage.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/nodes/SoNode.h>

// Several textures are applied with one texture unit each. The texture nodes
// use the current unit, which is an element in the state.
class SoX3DTextureUnits {
public:
  // The unit is 0 for actions which do not use the element.
  static int get(SoState * state) {
    return state->isElementEnabled(SoTextureUnitElement::getClassStackIndex()) ?
      SoTextureUnitElement::get(state) : 0;
  }

  static void set(SoState * state, SoNode * node, const int unit) {
    if (state->isElementEnabled(SoTextureUnitElement::getClassStackIndex())) {
      SoTextureUnitElement::set(state, node, unit);
    }
  }

  // The last unit with a texture, or 0 if there are none.
  static int getLast(SoState * state) {
    int last = 0;
    if (state->isElementEnabled(SoTextureUnitElement::getClassStackIndex()) &&
        state->isElementEnabled(SoMultiTextureEnabledElement::getClassStackIndex())) {
      (void) SoMultiTextureEnabledElement::getEnabledUnits(state, last);
    }
    return last > 0 ? last : 0;
  }

  static SbBool isCubeMap(SoState * state, const int unit) {
    return state->isElementEnabled(SoMultiTextureEnabledElement::getClassStackIndex()) &&
      SoMultiTextureEnabledElement::getMode(state, unit) == SoMultiTextureEnabledElement::CUBEMAP;
  }

  // Whether the texture needs coordinates with three dimensions.
  static SbBool is3D(SoState * state, const int unit) {
    return isCubeMap(state, unit) ||
      (state->isElementEnabled(SoMultiTextureEnabledElement::getClassStackIndex()) &&
       SoMultiTextureEnabledElement::getMode(state, unit) == SoMultiTextureEnabledElement::TEXTURE3D);
  }

  // Whether the colors of vertices are used. A single texture with colors replaces them.
  static SbBool useColors(SoAction * action) {
    SoState * state = action->getState();
    if (!state->isElementEnabled(SoLazyElement::getClassStackIndex()) ||
        SoOverrideElement::getDiffuseColorOverride(state)) return FALSE;

    // SoX3DMultiTexture always sets the combine element.
    if (state->isElementEnabled(SoTextureCombineElement::getClassStackIndex()) &&
        !SoTextureCombineElement::isDefault(state, 0)) return TRUE;
    return SoX3DTextureUnits::getNumComponents(action, 0) < 3;
  }

  // The number of components of the image in a unit, or 0 if there is none.
  static int getNumComponents(SoAction * action, const int unit) {
    SoState * state = action->getState();
    if (!state->isElementEnabled(SoMultiTextureImageElement::getClassStackIndex()) ||
        !state->isElementEnabled(SoMultiTextureEnabledElement::getClassStackIndex()) ||
        !SoMultiTextureEnabledElement::get(state, unit)) return 0;

    SbVec2s size;
    int num = 0;
    if (action->isOfType(SoGLRenderAction::getClassTypeId())) {
      // The element does not have the image itself in this case.
      SoMultiTextureImageElement::Model model;
      SbColor blendcolor;
      SoGLImage * image = SoGLMultiTextureImageElement::get(state, unit, model, blendcolor);
      if (image && image->getImage()) (void) image->getImage()->getValue(size, num);
    }
    else (void) SoMultiTextureImageElement::getImage(state, unit, size, num);
    return num;
  }

  // Applies a node to the units from first to the last one with a texture.
  static void apply(SoAction * action, SoNode * node, const int first) {
    SoState * state = action->getState();
    const int last = getLast(state);
    if (first > last) return;

    const int unit = get(state);
    const SbBool rendering = action->isOfType(SoGLRenderAction::getClassTypeId());
    for (int i = first; i <= last; i++) {
      set(state, node, i);
      if (rendering) node->GLRender(static_cast<SoGLRenderAction *>(action));
      else node->doAction(action);
    }
    set(state, node, unit);
  }
};

#endif // !COIN_SOX3DTEXTUREUNITSP_H
