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

/*!
  \class SoX3DMultiTexture SoX3DMultiTexture.h Inventor/X3Dnodes/SoX3DMultiTexture.h
  \brief The SoX3DMultiTexture class is the X3D MultiTexture node.

  \ingroup coin_X3Dnodes

  Several textures which are combined. See ISO/IEC 19775-1, 18.4.3.

  Unlike a single texture, those with colors do not replace the color of the
  material, but are combined with it as given by the modes.

  The fixed OpenGL pipeline can not do all of the modes.
  "MODULATEALPHA_ADDCOLOR", "MODULATEINVALPHA_ADDCOLOR" and
  "MODULATEINVCOLOR_ADDALPHA" are the same as "ADD", and the source "SPECULAR" is
  the same as "DIFFUSE". For "REPLACE", the standard says that the result is the
  second argument, which would make the texture invisible. It is the texture here.
*/

/*!
  \var SoSFFloat SoX3DMultiTexture::alpha
  Alpha of the constant color, see \a color.
*/

/*!
  \var SoSFColor SoX3DMultiTexture::color
  The constant color, for the source "FACTOR" and the mode "BLENDFACTORALPHA".
*/

/*!
  \var SoMFString SoX3DMultiTexture::function
  A function for the second argument of each texture: "", "COMPLEMENT" or
  "ALPHAREPLICATE".
*/

/*!
  \var SoMFString SoX3DMultiTexture::mode
  How to combine each texture with the second argument. The default is
  "MODULATE". It can be two modes with a comma between them, for color and alpha.
*/

/*!
  \var SoMFString SoX3DMultiTexture::source
  The second argument for each texture: "" for the result of the previous one,
  "DIFFUSE", "SPECULAR" or "FACTOR".
*/

/*!
  \var SoMFNode SoX3DMultiTexture::texture
  The textures.
*/

#include <Inventor/X3Dnodes/SoX3DMultiTexture.h>

#include <cstring>
#include <string>

#include <Inventor/SbColor4f.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoGLCacheContextElement.h>
#include <Inventor/elements/SoMultiTextureEnabledElement.h>
#include <Inventor/elements/SoTextureCombineElement.h>
#include <Inventor/elements/SoTextureOverrideElement.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/misc/SoState.h>

#include "glue/glp.h"
#include "rendering/SoGL.h"
#include "x3d/SoX3DMacrosP.h"

typedef SoTextureCombineElement Combine;

// How the color or the alpha of a texture unit is made.
struct CombineStage {
  Combine::Operation operation;
  Combine::Source source[3];
  Combine::Operand operand[3];
  float scale;
};

struct Mode {
  const char * name;
  Combine::Operation operation;
  float scale;
  Combine::Source third; // for INTERPOLATE
};

static const Mode modes[] = {
  { "MODULATE", Combine::MODULATE, 1.0f, Combine::CONSTANT },
  { "MODULATE2X", Combine::MODULATE, 2.0f, Combine::CONSTANT },
  { "MODULATE4X", Combine::MODULATE, 4.0f, Combine::CONSTANT },
  { "REPLACE", Combine::REPLACE, 1.0f, Combine::CONSTANT },
  { "SELECTARG1", Combine::REPLACE, 1.0f, Combine::CONSTANT },
  { "SELECTARG2", Combine::REPLACE, 1.0f, Combine::CONSTANT },
  { "ADD", Combine::ADD, 1.0f, Combine::CONSTANT },
  { "ADDSIGNED", Combine::ADD_SIGNED, 1.0f, Combine::CONSTANT },
  { "ADDSIGNED2X", Combine::ADD_SIGNED, 2.0f, Combine::CONSTANT },
  { "SUBTRACT", Combine::SUBTRACT, 1.0f, Combine::CONSTANT },
  { "ADDSMOOTH", Combine::INTERPOLATE, 1.0f, Combine::TEXTURE },
  { "BLENDDIFFUSEALPHA", Combine::INTERPOLATE, 1.0f, Combine::PRIMARY_COLOR },
  { "BLENDTEXTUREALPHA", Combine::INTERPOLATE, 1.0f, Combine::TEXTURE },
  { "BLENDFACTORALPHA", Combine::INTERPOLATE, 1.0f, Combine::CONSTANT },
  { "BLENDCURRENTALPHA", Combine::INTERPOLATE, 1.0f, Combine::PREVIOUS },
  { "DOTPRODUCT3", Combine::DOT3_RGBA, 1.0f, Combine::CONSTANT }
};

static void
warn(const char * what, const char * value, const char * used)
{
  static SbBool first = TRUE;
  if (!first) return;
  first = FALSE;
  SoDebugError::postWarning("SoX3DMultiTexture",
                            "The %s \"%s\" is not supported, using \"%s\". (This is only "
                            "shown once, but there could be more cases of it.)",
                            what, value, used);
}

static const Mode &
find_mode(const std::string & name)
{
  const char * used = name.compare(0, 8, "MODULATE") == 0 &&
    name.find("_ADD") != std::string::npos ? "ADD" : "MODULATE";
  for (int i = 0; i < 2; i++) {
    const char * wanted = i == 0 ? name.c_str() : used;
    for (size_t j = 0; j < sizeof(modes) / sizeof(modes[0]); j++) {
      if (strcmp(modes[j].name, wanted) == 0) return modes[j];
    }
    warn("mode", name.c_str(), used);
  }
  return modes[0];
}

// The first argument is the texture. Sets whiteconstant if the constant color
// has to be white.
static CombineStage
make_stage(const Mode & mode, const Combine::Source source, const SbString & function,
           const SbBool isalpha, SbBool & whiteconstant)
{
  const Combine::Operand plain = isalpha ? Combine::SRC_ALPHA : Combine::SRC_COLOR;
  const Combine::Operand complement =
    isalpha ? Combine::ONE_MINUS_SRC_ALPHA : Combine::ONE_MINUS_SRC_COLOR;

  CombineStage stage;
  stage.operation = mode.operation;
  stage.scale = mode.scale;
  stage.source[0] = Combine::TEXTURE;
  stage.operand[0] = plain;
  stage.source[1] = source;
  stage.operand[1] = function == "COMPLEMENT" ? complement :
    function == "ALPHAREPLICATE" ? Combine::SRC_ALPHA : plain;
  stage.source[2] = mode.third;
  stage.operand[2] = Combine::SRC_ALPHA;

  if (strcmp(mode.name, "SELECTARG2") == 0) {
    stage.source[0] = stage.source[1];
    stage.operand[0] = stage.operand[1];
  }
  else if (strcmp(mode.name, "ADDSMOOTH") == 0) {
    // a + (1 - a) * b is an interpolation between white and b.
    if (source == Combine::CONSTANT) stage.operation = Combine::ADD;
    else {
      stage.source[0] = Combine::CONSTANT;
      stage.operand[2] = plain;
      whiteconstant = TRUE;
    }
  }
  else if (isalpha && mode.operation == Combine::DOT3_RGBA) {
    stage.operation = Combine::REPLACE; // the color stage also sets alpha
  }
  return stage;
}

SO_NODE_SOURCE(SoX3DMultiTexture);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DMultiTexture::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DMultiTexture);
  // It is only enabled for rendering otherwise.
  SO_ENABLE(SoCallbackAction, SoTextureCombineElement);
}

/*!
  Constructor.
*/
SoX3DMultiTexture::SoX3DMultiTexture(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DMultiTexture);
  SO_X3D_ADD_FIELDS_MultiTexture();
}

/*!
  Destructor.
*/
SoX3DMultiTexture::~SoX3DMultiTexture()
{
}

// Doc in parent
const SoMFNode &
SoX3DMultiTexture::getChannels(void) const
{
  return this->texture;
}

// Doc in parent
void
SoX3DMultiTexture::doAction(SoAction * action)
{
  SoState * state = action->getState();
  if (state->isElementEnabled(SoTextureOverrideElement::getClassStackIndex()) &&
      SoTextureOverrideElement::getImageOverride(state)) return;
  inherited::doAction(action);
}

// Doc in parent. The combine element must be set before the texture.
SbBool
SoX3DMultiTexture::setupChannel(SoAction * action, const int unit)
{
  SoState * state = action->getState();
  if (action->isOfType(SoGLRenderAction::getClassTypeId())) {
    const cc_glglue * glue = cc_glglue_instance(SoGLCacheContextElement::get(state));
    const int maxunits = cc_glglue_max_texture_units(glue);
    if (unit >= maxunits) {
      static SbBool first = TRUE;
      if (first) {
        first = FALSE;
        SoDebugError::postWarning("SoX3DMultiTexture",
                                  "There are more than %d textures, which is what OpenGL "
                                  "supports. The rest are not used.", maxunits);
      }
      return FALSE;
    }
    if (!cc_glglue_glversion_matches_at_least(glue, 1, 3, 0)) return TRUE;
  }

  const std::string name = unit < this->mode.getNum() && this->mode[unit].getLength() ?
    this->mode[unit].getString() : "MODULATE";
  if (name == "OFF") {
    if (state->isElementEnabled(SoMultiTextureEnabledElement::getClassStackIndex())) {
      SoMultiTextureEnabledElement::set(state, this, unit, FALSE);
    }
    return FALSE;
  }
  if (!state->isElementEnabled(SoTextureCombineElement::getClassStackIndex())) return TRUE;

  Combine::Source source = Combine::PREVIOUS;
  if (unit < this->source.getNum()) {
    const SbString & value = this->source[unit];
    if (value == "FACTOR") source = Combine::CONSTANT;
    else if (value == "DIFFUSE") source = Combine::PRIMARY_COLOR;
    else if (value.getLength()) {
      source = Combine::PRIMARY_COLOR;
      warn("source", value.getString(), "DIFFUSE");
    }
  }
  const SbString function = unit < this->function.getNum() ? this->function[unit] : SbString();

  const size_t comma = name.find_first_of(",/");
  const std::string rgbname = name.substr(0, comma);
  std::string alphaname = rgbname;
  if (comma != std::string::npos) {
    const size_t start = name.find_first_not_of(" ", comma + 1);
    if (start != std::string::npos) alphaname = name.substr(start);
  }

  SbBool white = FALSE;
  const CombineStage rgb = make_stage(find_mode(rgbname), source, function, FALSE, white);
  const CombineStage alphastage = make_stage(find_mode(alphaname), source, function, TRUE, white);
  const SbColor4f constant = white ? SbColor4f(1.0f, 1.0f, 1.0f, 1.0f) :
    SbColor4f(this->color.getValue(), this->alpha.getValue());
  SoTextureCombineElement::set(state, this, unit, rgb.operation, alphastage.operation,
                               rgb.source, alphastage.source, rgb.operand, alphastage.operand,
                               constant, rgb.scale, alphastage.scale);
  return TRUE;
}

#endif // HAVE_X3D
