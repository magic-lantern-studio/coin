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
  \class SoX3DAppearance SoX3DAppearance.h Inventor/X3Dnodes/SoX3DAppearance.h
  \brief The SoX3DAppearance class is the X3D Appearance node.

  \ingroup coin_X3Dnodes

  It specifies how the geometry of an SoX3DShape is drawn. See ISO/IEC 19775-1,
  12.4.1.
*/

/*!
  \var SoSFNode SoX3DAppearance::metadata
  Information about the node.
*/

/*!
  \var SoSFNode SoX3DAppearance::fillProperties
  How surfaces are filled, as an SoX3DFillProperties node.
*/

/*!
  \var SoSFNode SoX3DAppearance::lineProperties
  How lines are drawn, as an SoX3DLineProperties node.
*/

/*!
  \var SoSFNode SoX3DAppearance::material
  The material. If \c NULL, the shape is white and is not lit.
*/

/*!
  \var SoMFNode SoX3DAppearance::shaders
  Shaders, as nodes which are derived from SoX3DShaderNode. The first one which works is
  used.
*/

/*!
  \var SoSFNode SoX3DAppearance::texture
  The texture.
*/

/*!
  \var SoSFNode SoX3DAppearance::textureTransform
  The transformation of the texture coordinates.
*/

#include <Inventor/X3Dnodes/SoX3DAppearance.h>

#include <Inventor/X3Dnodes/SoX3DMultiTexture.h>
#include <Inventor/X3Dnodes/SoX3DMultiTextureTransform.h>
#include <Inventor/X3Dnodes/SoX3DShaderNode.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/actions/SoSearchAction.h>
#include <Inventor/elements/SoLazyElement.h>
#include <Inventor/elements/SoOverrideElement.h>
#include <Inventor/misc/SoState.h>

#include "x3d/SoX3DChildListP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DTextureUnitsP.h"

class SoX3DAppearanceP : public SoX3DChildList {
public:
  SoX3DAppearanceP(SoNode * node) : children(node), packedcolor(0) { }
  SoChildList children;
  uint32_t packedcolor; // SoLazyElement keeps a pointer to it
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DAppearance);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DAppearance::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DAppearance);
}

/*!
  Constructor.
*/
SoX3DAppearance::SoX3DAppearance(void)
{
  PRIVATE(this) = new SoX3DAppearanceP(this);
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DAppearance);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_Appearance();
}

/*!
  Destructor.
*/
SoX3DAppearance::~SoX3DAppearance()
{
  // Without this, the list would notify this node when it is destroyed.
  PRIVATE(this)->invalidate();
  PRIVATE(this)->update(PRIVATE(this)->children, std::vector<SoNode *>());
  delete PRIVATE(this);
}

// Doc in parent
SoChildList *
SoX3DAppearance::getChildren(void) const
{
  if (!PRIVATE(this)->isValid()) {
    std::vector<SoNode *> nodes;
    if (this->fillProperties.getValue()) nodes.push_back(this->fillProperties.getValue());
    if (this->lineProperties.getValue()) nodes.push_back(this->lineProperties.getValue());
    if (this->material.getValue()) nodes.push_back(this->material.getValue());
    if (this->texture.getValue()) nodes.push_back(this->texture.getValue());
    if (this->textureTransform.getValue()) nodes.push_back(this->textureTransform.getValue());
    for (int i = 0; i < this->shaders.getNum(); i++) {
      if (this->shaders[i]) nodes.push_back(this->shaders[i]);
    }
    PRIVATE(this)->update(PRIVATE(this)->children, nodes);
  }
  return &PRIVATE(this)->children;
}

// Textures are multiplied with the diffuse color. The standard says that the
// color of a single texture replaces it instead, as does alpha.
void
SoX3DAppearance::setupTexture(SoAction * action)
{
  SoState * state = action->getState();
  SoNode * node = this->texture.getValue();
  if (!node || node->isOfType(SoX3DMultiTexture::getClassTypeId()) ||
      !state->isElementEnabled(SoLazyElement::getClassStackIndex()) ||
      SoOverrideElement::getDiffuseColorOverride(state)) return;

  const int numcomponents = SoX3DTextureUnits::getNumComponents(action, 0);
  if (numcomponents < 2) return;

  const SbColor color = numcomponents >= 3 ? SbColor(1.0f, 1.0f, 1.0f) :
    SoLazyElement::getDiffuse(state, 0);
  const float transparency = numcomponents == 3 ? SoLazyElement::getTransparency(state, 0) : 0.0f;
  PRIVATE(this)->packedcolor = color.getPackedValue(transparency);
  SoLazyElement::setPacked(state, this, 1, &PRIVATE(this)->packedcolor, transparency > 0.0f);
}

// Doc in parent
void
SoX3DAppearance::doAction(SoAction * action)
{
  int numindices;
  const int * indices;
  if (action->getPathCode(numindices, indices) == SoAction::IN_PATH) {
    this->getChildren()->traverseInPath(action, numindices, indices);
  }
  else {
    this->getChildren()->traverse(action);
  }
}

// What the actions which use the state have in common.
void
SoX3DAppearance::setupState(SoAction * action)
{
  SoX3DAppearance::doAction(action);
  // A single transform is for all of the textures.
  SoNode * transform = this->textureTransform.getValue();
  if (transform && !transform->isOfType(SoX3DMultiTextureTransform::getClassTypeId())) {
    SoX3DTextureUnits::apply(action, transform, 1);
  }
  this->setupTexture(action);
}

// Doc in parent
void
SoX3DAppearance::callback(SoCallbackAction * action)
{
  this->setupState(action);
}

// Doc in parent
void
SoX3DAppearance::GLRender(SoGLRenderAction * action)
{
  this->setupState(action);
  if (this->shaders.getNum() > 0) this->useShader(action);
}

// Uses the first shader which works.
void
SoX3DAppearance::useShader(SoGLRenderAction * action)
{
  SbBool found = FALSE;
  for (int i = 0; i < this->shaders.getNum(); i++) {
    SoNode * node = this->shaders[i];
    if (!node || !node->isOfType(SoX3DShaderNode::getClassTypeId())) continue;
    SoX3DShaderNode * shader = static_cast<SoX3DShaderNode *>(node);
    const SbBool used = !found && shader->use(action);
    shader->setSelected(used);
    if (used) found = TRUE;
  }
  for (int i = 0; i < this->shaders.getNum() && !found; i++) {
    SoNode * node = this->shaders[i];
    if (node && node->isOfType(SoX3DShaderNode::getClassTypeId())) static_cast<SoX3DShaderNode *>(node)->reportLanguage();
  }
}

// Doc in parent
void
SoX3DAppearance::rayPick(SoRayPickAction * action)
{
  this->setupState(action);
}

// Doc in parent
void
SoX3DAppearance::getMatrix(SoGetMatrixAction * action)
{
  SoX3DAppearance::doAction(action);
}

// Doc in parent
void
SoX3DAppearance::search(SoSearchAction * action)
{
  inherited::search(action);
  if (!action->isFound()) SoX3DAppearance::doAction(action);
}

// Doc in parent
SbBool
SoX3DAppearance::readInstance(SoInput * in, unsigned short flags)
{
  const SbBool ok = inherited::readInstance(in, flags);
  PRIVATE(this)->invalidate();
  return ok;
}

// Doc in parent
void
SoX3DAppearance::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->invalidate();
}

// Doc in parent
void
SoX3DAppearance::notify(SoNotList * list)
{
  // The children notify both the child list's parent, which is this node, and
  // the field. Only the latter is needed.
  if (PRIVATE(this)->isUpdating() || list->getLastRec()->getType() == SoNotRec::PARENT) return;

  SoField * field = list->getLastField();
  if (field == &this->fillProperties || field == &this->lineProperties || field == &this->material ||
      field == &this->texture || field == &this->textureTransform || field == &this->shaders) {
    PRIVATE(this)->invalidate();
    // Update the list right away, so that paths through this node are correct
    // when an action is applied to them. A connected field must not be
    // evaluated during notification.
    if (!field->isConnected()) (void) this->getChildren();
  }
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
