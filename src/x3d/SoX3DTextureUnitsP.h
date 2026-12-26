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
