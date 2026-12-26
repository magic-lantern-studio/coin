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
  \class SoX3DShape SoX3DShape.h Inventor/X3Dnodes/SoX3DShape.h
  \brief The SoX3DShape class is the X3D Shape node.

  \ingroup coin_X3Dnodes

  It draws geometry with a given appearance. The SoGroup methods which change the
  children, like addChild(), can not be used. Set the fields instead. Render
  caching, bounding box caching and culling work as documented for SoSeparator.
  See ISO/IEC 19775-1, 12.4.5.
*/

/*!
  \var SoSFNode SoX3DShape::metadata
  Information about the node.
*/

/*!
  \var SoSFNode SoX3DShape::appearance
  The appearance, as an SoX3DAppearance node. If \c NULL, the shape is white and
  is not lit.
*/

/*!
  \var SoSFVec3f SoX3DShape::bboxCenter
  Center of the bounding box given by the author of the scene. This is only a
  hint, which Coin does not use: it computes the actual bounding box.
*/

/*!
  \var SoSFVec3f SoX3DShape::bboxSize
  Size of the bounding box given by the author of the scene, see \a bboxCenter.
  The default value, (-1, -1, -1), means it is not specified.
*/

/*!
  \var SoSFNode SoX3DShape::geometry
  The geometry to draw.
*/

#include <Inventor/X3Dnodes/SoX3DShape.h>

#include <Inventor/X3Dnodes/SoX3DAppearance.h>
#include <Inventor/X3Dnodes/SoX3DFillProperties.h>
#include <Inventor/X3Dnodes/SoX3DLineGeometryNode.h>
#include <Inventor/X3Dnodes/SoX3DScreenFontStyle.h>
#include <Inventor/X3Dnodes/SoX3DText.h>
#include <Inventor/X3Dnodes/SoX3DTwoSidedMaterial.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/elements/SoCacheElement.h>
#include <Inventor/elements/SoGLLazyElement.h>
#include <Inventor/elements/SoLazyElement.h>
#include <Inventor/elements/SoMultiTextureEnabledElement.h>
#include <Inventor/elements/SoOverrideElement.h>
#include <Inventor/elements/SoTextureOverrideElement.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/system/gl.h>

#include "x3d/SoX3DCubeMapsP.h"
#include "x3d/SoX3DChildListP.h"
#include "x3d/SoX3DGeoP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DParticleGeometryP.h"
#include "x3d/SoX3DSidesP.h"
#include "x3d/SoX3DTraversalP.h"

class SoX3DShapeP : public SoX3DChildList {
public:
  uint32_t hatchcolor; // SoLazyElement keeps a pointer to it
  SoX3DTraversal::Sharing sharing;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DShape);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DShape::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DShape);
}

/*!
  Constructor.
*/
SoX3DShape::SoX3DShape(void)
{
  PRIVATE(this) = new SoX3DShapeP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DShape);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DShapeNode();
}

/*!
  Destructor.
*/
SoX3DShape::~SoX3DShape()
{
  delete PRIVATE(this);
}

// The node which is drawn with the appearance. In a subclass, it does not have to be the one in the field.
SoNode *
SoX3DShape::getDrawn(void) const
{
  const SoChildList * list = this->getChildren();
  SoNode * node = list->getLength() ? (*list)[list->getLength() - 1] : NULL;
  return node == this->appearance.getValue() ? NULL : node;
}

// Text with a size in pixels has images of its own, instead of the texture. Without a material, the
// shape is white and is not lit.
void
SoX3DShape::setupColor(SoState * state)
{
  static const uint32_t white = 0xffffffff;
  SoNode * text = this->getDrawn();
  text = text && text->isOfType(SoX3DText::getClassTypeId()) ? static_cast<SoX3DText *>(text)->fontStyle.getValue() : NULL;
  if (text && text->isOfType(SoX3DScreenFontStyle::getClassTypeId()) && state->isElementEnabled(SoTextureOverrideElement::getClassStackIndex())) {
    SoMultiTextureEnabledElement::disableAll(state);
    SoTextureOverrideElement::setImageOverride(state, TRUE);
  }
  if (!state->isElementEnabled(SoLazyElement::getClassStackIndex())) return;

  SoNode * node = this->appearance.getValue();
  if (node && (!node->isOfType(SoX3DAppearance::getClassTypeId()) ||
               static_cast<SoX3DAppearance *>(node)->material.getValue())) return;

  const uint32_t overridden = SoOverrideElement::getFlags(state);
  if (!(overridden & SoOverrideElement::LIGHT_MODEL)) {
    SoLazyElement::setLightModel(state, SoLazyElement::BASE_COLOR);
  }
  if (!(overridden & SoOverrideElement::DIFFUSE_COLOR)) {
    SoLazyElement::setPacked(state, this, 1, &white, FALSE);
  }
}

static SbBool
has_faces(SoNode * node)
{
  if (node->isOfType(SoX3DParticleGeometry::getClassTypeId())) return static_cast<SoX3DParticleGeometry *>(node)->hasFaces();
  return !node->isOfType(SoX3DLineGeometryNode::getClassTypeId());
}

// Returns NULL if there are none, or if the shape has no surface.
SoX3DFillProperties *
SoX3DShape::getFillProperties(void) const
{
  SoNode * node = this->appearance.getValue();
  SoNode * shape = this->getDrawn();
  if (!node || !node->isOfType(SoX3DAppearance::getClassTypeId()) || !shape ||
      !has_faces(shape)) return NULL;
  node = static_cast<SoX3DAppearance *>(node)->fillProperties.getValue();
  return node && node->isOfType(SoX3DFillProperties::getClassTypeId()) ? static_cast<SoX3DFillProperties *>(node) : NULL;
}

// Whether the back has another material. Lines and points do not have one.
SbBool
SoX3DShape::hasBackMaterial(void) const
{
  SoNode * node = this->appearance.getValue();
  SoNode * shape = this->getDrawn();
  if (!node || !node->isOfType(SoX3DAppearance::getClassTypeId()) || !shape ||
      !has_faces(shape)) return FALSE;
  node = static_cast<SoX3DAppearance *>(node)->material.getValue();
  return node && node->isOfType(SoX3DTwoSidedMaterial::getClassTypeId()) &&
    static_cast<SoX3DTwoSidedMaterial *>(node)->separateBackColor.getValue();
}

// Whether the images of its texture are being drawn, which must not have this shape.
SbBool
SoX3DShape::isLeftOut(void) const
{
  if (!SoX3DCubeMaps::isRendering()) return FALSE;
  SoNode * node = this->appearance.getValue();
  return node && node->isOfType(SoX3DAppearance::getClassTypeId()) &&
    SoX3DCubeMaps::isFor(static_cast<SoX3DAppearance *>(node)->texture.getValue());
}

// Draws the appearance and the geometry.
void
SoX3DShape::renderChildren(SoGLRenderAction * action, const SbBool inpath)
{
  if (!this->hasBackMaterial()) {
    if (inpath) inherited::GLRenderInPath(action);
    else {
      SoState * state = action->getState();
      if (PRIVATE(this)->sharing.isWaiting() && this->renderCaching.getValue() == AUTO) {
        state->push();
        if (state->isCacheOpen() || !this->cullTest(state)) SoGroup::GLRender(action);
        state->pop();
      }
      else inherited::GLRenderBelowPath(action);
    }
    return;
  }
  SoState * state = action->getState();
  GLint oldface = GL_BACK;
  glGetIntegerv(GL_CULL_FACE_MODE, &oldface);
  for (int i = 0; i < 2; i++) {
    const SoX3DSides::Scope scope(i ? SoX3DSides::FRONT : SoX3DSides::BACK);
    state->push();
    glCullFace(i ? GL_BACK : GL_FRONT);
    if (inpath) inherited::GLRenderInPath(action);
    else inherited::GLRenderBelowPath(action);
    state->pop();
  }
  glCullFace(GLenum(oldface));
}

// Draws the lines over the shape.
void
SoX3DShape::renderHatch(SoGLRenderAction * action, const SoX3DFillProperties * properties)
{
  // This must be in the same pass as the shape if that is transparent.
  SoState * state = action->getState();
  state->push();
  this->applyOffset(state);
  const uint32_t overridden = SoOverrideElement::getFlags(state);
  SoMultiTextureEnabledElement::disableAll(state);
  if (!(overridden & SoOverrideElement::LIGHT_MODEL)) SoLazyElement::setLightModel(state, SoLazyElement::BASE_COLOR);
  if (!(overridden & SoOverrideElement::DIFFUSE_COLOR)) {
    PRIVATE(this)->hatchcolor = properties->hatchColor.getValue().getPackedValue(0.0f);
    SoLazyElement::setPacked(state, this, 1, &PRIVATE(this)->hatchcolor, FALSE);
    SoOverrideElement::setDiffuseColorOverride(state, this, TRUE); // the shape can have others
  }
  // This element uses the same for transparency, and sets it when it is sent first.
  const SoGLLazyElement * lazy = SoGLLazyElement::getInstance(state);
  lazy->send(state, SoLazyElement::ALL_MASK);
  glPolygonStipple(properties->getPattern());
  glEnable(GL_POLYGON_STIPPLE);
  this->getChildren()->traverse(action, this->getChildren()->getLength() - 1);
  glDisable(GL_POLYGON_STIPPLE);
  lazy->reset(state, SoLazyElement::TRANSPARENCY_MASK);
  state->pop();
}

// Doc in parent
SoChildList *
SoX3DShape::getChildren(void) const
{
  if (!PRIVATE(this)->isValid()) {
    std::vector<SoNode *> nodes;
    if (this->appearance.getValue()) nodes.push_back(this->appearance.getValue());
    if (this->geometry.getValue()) nodes.push_back(this->geometry.getValue());
    PRIVATE(this)->update(*SoGroup::children, nodes);
  }
  return SoGroup::children;
}

// Doc in parent
void
SoX3DShape::doAction(SoAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->setupColor(state);
  this->applyOffset(state);
  (void) this->getChildren();
  inherited::doAction(action);
  state->pop();
}

// Doc in parent
void
SoX3DShape::callback(SoCallbackAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->setupColor(state);
  this->applyOffset(state);
  (void) this->getChildren();
  inherited::callback(action);
  state->pop();
}

// Doc in parent
void
SoX3DShape::GLRenderBelowPath(SoGLRenderAction * action)
{
  if (this->isLeftOut()) {
    // A render cache of what is around it must not be used for other frames.
    SoCacheElement::setInvalid(TRUE);
    if (action->getState()->isCacheOpen()) SoCacheElement::invalidate(action->getState());
    return;
  }
  SoState * state = action->getState();
  state->push();
  this->setupColor(state);
  this->applyOffset(state);
  (void) this->getChildren();
  const SoX3DFillProperties * fill = this->getFillProperties();
  if (!fill || fill->filled.getValue()) this->renderChildren(action, FALSE);
  state->pop();
  if (fill && fill->hatched.getValue()) this->renderHatch(action, fill);
}

// Doc in parent
void
SoX3DShape::GLRenderInPath(SoGLRenderAction * action)
{
  if (this->isLeftOut()) {
    // A render cache of what is around it must not be used for other frames.
    SoCacheElement::setInvalid(TRUE);
    if (action->getState()->isCacheOpen()) SoCacheElement::invalidate(action->getState());
    return;
  }
  SoState * state = action->getState();
  state->push();
  this->setupColor(state);
  this->applyOffset(state);
  (void) this->getChildren();
  const SoX3DFillProperties * fill = this->getFillProperties();
  if (!fill || fill->filled.getValue()) this->renderChildren(action, TRUE);
  state->pop();
  if (fill && fill->hatched.getValue()) this->renderHatch(action, fill);
}

// Geographic coordinates are relative to a place near them, so that single precision is enough.
void
SoX3DShape::applyOffset(SoState * state)
{
  SbDPMatrix matrix;
  if (SoX3DGeo::getOffset(this->getDrawn(), matrix)) SoX3DGeo::apply(state, this, matrix);
}

// Doc in parent
void
SoX3DShape::getMatrix(SoGetMatrixAction * action)
{
  (void) this->getChildren();
  SbDPMatrix matrix;
  if (action->getCurPathCode() == SoAction::IN_PATH && SoX3DGeo::getOffset(this->getDrawn(), matrix)) {
    SoX3DGeo::apply(action, matrix);
  }
  inherited::getMatrix(action);
}

// Doc in parent
void
SoX3DShape::getBoundingBox(SoGetBoundingBoxAction * action)
{
  SbDPMatrix matrix;
  if (!SoX3DGeo::getOffset(this->getDrawn(), matrix)) {
    inherited::getBoundingBox(action);
    return;
  }
  SoX3DGeo::extendBox(action, [&]() {
    SoState * state = action->getState();
    state->push();
    SoX3DGeo::apply(state, this, matrix);
    this->inherited::getBoundingBox(action);
    state->pop();
  });
}

// Doc in parent
void
SoX3DShape::rayPick(SoRayPickAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyOffset(state);
  inherited::rayPick(action);
  state->pop();
}

// Doc in parent
void
SoX3DShape::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyOffset(state);
  inherited::getPrimitiveCount(action);
  state->pop();
}

// SoGroup reads, writes, counts and copies its child list. Here the children
// are in fields, so use what SoNode does for its fields instead.

// Doc in parent
void
SoX3DShape::write(SoWriteAction * action)
{
  SoNode::write(action);
}

// Doc in parent
void
SoX3DShape::addWriteReference(SoOutput * out, SbBool isfromfield)
{
  SoNode::addWriteReference(out, isfromfield);
}

// Doc in parent
SbBool
SoX3DShape::readInstance(SoInput * in, unsigned short flags)
{
  const SbBool ok = SoNode::readInstance(in, flags);
  PRIVATE(this)->invalidate();
  return ok;
}

// Doc in parent
void
SoX3DShape::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  SoNode::copyContents(from, copyconnections);
  PRIVATE(this)->invalidate();
}

// Doc in parent
void
SoX3DShape::notify(SoNotList * list)
{
  // The children notify both the child list's parent, which is this node, and
  // the field. Only the latter is needed.
  if (PRIVATE(this)->isUpdating() || list->getLastRec()->getType() == SoNotRec::PARENT) return;

  SoField * field = list->getLastField();
  if (field == &this->appearance || field == &this->geometry) {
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
