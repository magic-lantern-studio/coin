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
  \class SoX3DLineGeometryNode SoX3DLineGeometryNode.h Inventor/X3Dnodes/SoX3DLineGeometryNode.h
  \brief The SoX3DLineGeometryNode class is the base class of X3D lines and points.

  \ingroup coin_X3Dnodes

  Only the emissive color of the material is used, unless there are colors.
  Subclasses implement getProperties() and createLines().
*/

#include <Inventor/X3Dnodes/SoX3DLineGeometryNode.h>

#include <Inventor/SoPrimitiveVertex.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/bundles/SoMaterialBundle.h>
#include <Inventor/caches/SoBoundingBoxCache.h>
#include <Inventor/details/SoLineDetail.h>
#include <Inventor/details/SoPointDetail.h>
#include <Inventor/elements/SoMultiTextureEnabledElement.h>
#include <Inventor/elements/SoOverrideElement.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/system/gl.h>

#include "coindefs.h"
#include "rendering/SoGL.h"
#include "x3d/SoX3DColorPackerP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DVertexAttributesP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DLineGeometryNodeP {
public:
  SoX3DLineGeometryNodeP(void) : valid(FALSE) { }
  SoX3DPolylines lines;
  SoX3DLineGeometryNode::Properties properties; // those of the lines
  SbBool valid;
  SoX3DColorPacker packer;
#ifdef COIN_THREADSAFE
  SbMutex mutex;
  void lock(void) { this->mutex.lock(); }
  void unlock(void) { this->mutex.unlock(); }
#else // !COIN_THREADSAFE
  void lock(void) { }
  void unlock(void) { }
#endif // !COIN_THREADSAFE
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_ABSTRACT_SOURCE(SoX3DLineGeometryNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DLineGeometryNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DLineGeometryNode);
}

/*!
  Constructor.
*/
SoX3DLineGeometryNode::SoX3DLineGeometryNode(void)
{
  PRIVATE(this) = new SoX3DLineGeometryNodeP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DLineGeometryNode);
}

/*!
  Destructor.
*/
SoX3DLineGeometryNode::~SoX3DLineGeometryNode()
{
  delete PRIVATE(this);
}

/*!
  \fn void SoX3DLineGeometryNode::getProperties(Properties & properties)
  Implemented in subclasses to get the coordinates, and the colors if any.
*/

/*!
  \fn void SoX3DLineGeometryNode::createLines(SoX3DPolylines & lines)
  Implemented in subclasses to add the vertices to \a lines.
*/

/*!
  Returns \c TRUE if each vertex is a point. The default is lines.
*/
SbBool
SoX3DLineGeometryNode::isPoints(void) const
{
  return FALSE;
}

// Makes the lines if something has changed.
const SoX3DPolylines &
SoX3DLineGeometryNode::getLines(void)
{
  PRIVATE(this)->lock();
  Properties properties = { NULL, NULL };
  this->getProperties(properties);
  const SoX3DMesh::Source source(properties.coord, properties.color, NULL, NULL);
  if (!PRIVATE(this)->valid || !(PRIVATE(this)->lines.source == source)) {
    PRIVATE(this)->lines.begin(source);
    this->createLines(PRIVATE(this)->lines);
    PRIVATE(this)->properties = properties;
    PRIVATE(this)->valid = TRUE;
  }
  PRIVATE(this)->unlock();
  return PRIVATE(this)->lines;
}

void
SoX3DLineGeometryNode::setupState(SoAction * action)
{
  static const SbColor black(0.0f, 0.0f, 0.0f);
  SoState * state = action->getState();

  const SoX3DPolylines & lines = this->getLines();
  const Properties & properties = PRIVATE(this)->properties;
  if (properties.coord) properties.coord->doAction(action);

  if (state->isElementEnabled(SoMultiTextureEnabledElement::getClassStackIndex())) {
    SoMultiTextureEnabledElement::disableAll(state);
  }
  if (!state->isElementEnabled(SoLazyElement::getClassStackIndex())) return;
  if (lines.source.numcolors && !SoOverrideElement::getDiffuseColorOverride(state)) {
    SoLazyElement::setLightModel(state, SoLazyElement::BASE_COLOR);
    properties.color->doAction(action);
  }
  else if (SoLazyElement::getLightModel(state) != SoLazyElement::BASE_COLOR) {
    // Only leaves the emissive color. It is not set as the diffuse color with
    // lighting off, since SoLazyElement identifies that by the node, and this
    // node can be used with several materials.
    SoLazyElement::setAmbient(state, &black);
    SoLazyElement::setSpecular(state, &black);
    SoLazyElement::setDiffuse(state, this, 1, &black, PRIVATE(this)->packer.get());
  }
}

// Doc in parent
void
SoX3DLineGeometryNode::GLRender(SoGLRenderAction * action)
{
  const SoX3DPolylines & lines = this->getLines();
  if (lines.vertices.empty()) return;

  SoState * state = action->getState();
  state->push();
  this->setupState(action);

  if (this->shouldGLRender(action)) {
    SoMaterialBundle mb(action);
    mb.sendFirst();
    if (!mb.isColorOnly()) glNormal3f(0.0f, 0.0f, 1.0f);

    const SoX3DVertexAttributes attributes(state, this);
    const SbBool points = this->isPoints();
    int color = 0, vertex = 0;
    // The indices can not be used if the color node is overridden.
    const SbBool colors = !SoOverrideElement::getDiffuseColorOverride(state);
    if (points) glBegin(GL_POINTS);
    for (int i = 0; i < lines.getNumLines(); i++) {
      if (!points) glBegin(GL_LINE_STRIP);
      for (; vertex < lines.ends[i]; vertex++) {
        const SoX3DPolylines::Vertex & v = lines.vertices[vertex];
        if (colors && v.color != color) {
          color = v.color;
          mb.send(color, TRUE);
        }
        attributes.send(v.coord, lines.coords[v.coord]);
      }
      if (!points) glEnd();
    }
    if (points) glEnd();
    sogl_autocache_update(state, int(lines.vertices.size()), FALSE);
  }
  state->pop();
}

// Doc in parent
void
SoX3DLineGeometryNode::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  if (!this->shouldPrimitiveCount(action)) return;
  const SoX3DPolylines & lines = this->getLines();
  if (this->isPoints()) {
    action->addNumPoints(int(lines.vertices.size()));
    return;
  }
  int num = 0;
  for (int i = 0; i < lines.getNumLines(); i++) {
    num += SbMax(lines.ends[i] - (i ? lines.ends[i - 1] : 0) - 1, 0);
  }
  action->addNumLines(num);
}

// Doc in parent
void
SoX3DLineGeometryNode::callback(SoCallbackAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->setupState(action);
  inherited::callback(action);
  state->pop();
}

// Doc in parent
void
SoX3DLineGeometryNode::getBoundingBox(SoGetBoundingBoxAction * action)
{
  inherited::getBoundingBox(action);
  // Lets pick and view volume tests allow for line and point size.
  SoBoundingBoxCache::setHasLinesOrPoints(action->getState());
}

// Doc in parent
void
SoX3DLineGeometryNode::generatePrimitives(SoAction * action)
{
  const SoX3DPolylines & lines = this->getLines();
  if (lines.vertices.empty()) return;

  SoPrimitiveVertex vertex;
  SoPointDetail pointdetail;
  SoLineDetail linedetail;
  vertex.setDetail(&pointdetail);

  SoState * state = action->getState();
  const SbBool colors = state->isElementEnabled(SoLazyElement::getClassStackIndex()) &&
    !SoOverrideElement::getDiffuseColorOverride(state);
  const SbBool points = this->isPoints();
  int index = 0;
  if (points) this->beginShape(action, POINTS);
  for (int i = 0; i < lines.getNumLines(); i++) {
    if (!points) {
      linedetail.setLineIndex(i);
      linedetail.setPartIndex(0);
      this->beginShape(action, LINE_STRIP, &linedetail);
    }
    for (int first = index; index < lines.ends[i]; index++) {
      const SoX3DPolylines::Vertex & v = lines.vertices[index];
      pointdetail.setCoordinateIndex(v.coord);
      pointdetail.setMaterialIndex(v.color);
      vertex.setPoint(lines.coords[v.coord]);
      vertex.setMaterialIndex(colors ? v.color : 0);
      if (index > first) linedetail.setPartIndex(index - first - 1);
      this->shapeVertex(&vertex);
    }
    if (!points) this->endShape();
  }
  if (points) this->endShape();
}

// Doc in parent
void
SoX3DLineGeometryNode::computeBBox(SoAction * COIN_UNUSED_ARG(action), SbBox3f & box, SbVec3f & center)
{
  // An empty box is left as it is.
  this->getLines().extendBox(box);
  if (!box.isEmpty()) center = box.getCenter();
}

// Doc in parent
void
SoX3DLineGeometryNode::notify(SoNotList * list)
{
  // Also called when the coordinate, color and other nodes change.
  PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
