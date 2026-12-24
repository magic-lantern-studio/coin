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
  \class SoX3DComposedGeometryNode SoX3DComposedGeometryNode.h Inventor/X3Dnodes/SoX3DComposedGeometryNode.h
  \brief The SoX3DComposedGeometryNode class is the base class for X3D geometry made of faces.

  \ingroup coin_X3Dnodes

  The subclasses only differ in how the faces are specified. See ISO/IEC
  19775-1, 11.3.2.

  Faces with a coordinate index which is out of range are not drawn.
*/

/*!
  \var SoMFNode SoX3DComposedGeometryNode::attrib
  Vertex attributes for shader nodes. Not used yet.
*/

/*!
  \var SoSFBool SoX3DComposedGeometryNode::ccw
  Whether the vertices of a face are counterclockwise when seen from the front.
  Default value is \c TRUE.
*/

/*!
  \var SoSFNode SoX3DComposedGeometryNode::color
  The colors, as an SoX3DColor or SoX3DColorRGBA node.
*/

/*!
  \var SoSFBool SoX3DComposedGeometryNode::colorPerVertex
  Whether there is one color for each vertex, or for each face.
*/

/*!
  \var SoSFNode SoX3DComposedGeometryNode::coord
  The coordinates, as an SoX3DCoordinate node.
*/

/*!
  \var SoSFNode SoX3DComposedGeometryNode::fogCoord
  Fog depth of the vertices. Not used yet.
*/

/*!
  \var SoSFNode SoX3DComposedGeometryNode::normal
  The normals, as an SoX3DNormal node. If \c NULL, they are generated.
*/

/*!
  \var SoSFBool SoX3DComposedGeometryNode::normalPerVertex
  Whether there is one normal for each vertex, or for each face.
*/

/*!
  \var SoSFBool SoX3DComposedGeometryNode::solid
  If \c TRUE, which is the default, only the front of the faces is drawn.
*/

/*!
  \var SoSFNode SoX3DComposedGeometryNode::texCoord
  The texture coordinates. If \c NULL, they are generated from the bounding
  box.
*/

#include <Inventor/X3Dnodes/SoX3DComposedGeometryNode.h>

#include <Inventor/SoPrimitiveVertex.h>
#include <Inventor/X3Dnodes/SoX3DMultiTextureCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DTextureCoordinateGenerator.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/bundles/SoMaterialBundle.h>
#include <Inventor/bundles/SoTextureCoordinateBundle.h>
#include <Inventor/details/SoFaceDetail.h>
#include <Inventor/details/SoPointDetail.h>
#include <Inventor/elements/SoGLMultiTextureCoordinateElement.h>
#include <Inventor/elements/SoLazyElement.h>
#include <Inventor/elements/SoOverrideElement.h>
#include <Inventor/elements/SoTextureCombineElement.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/system/gl.h>

#include "coindefs.h"
#include "rendering/SoGL.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DTextureUnitsP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DComposedGeometryNodeP {
public:
  SoX3DComposedGeometryNodeP(void) : valid(FALSE) { }
  SoX3DMesh mesh;
  SbBool valid;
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

SO_NODE_ABSTRACT_SOURCE(SoX3DComposedGeometryNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DComposedGeometryNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DComposedGeometryNode);
}

/*!
  Constructor.
*/
SoX3DComposedGeometryNode::SoX3DComposedGeometryNode(void)
{
  PRIVATE(this) = new SoX3DComposedGeometryNodeP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DComposedGeometryNode);
  SO_X3D_ADD_FIELDS_X3DComposedGeometryNode();
}

/*!
  Destructor.
*/
SoX3DComposedGeometryNode::~SoX3DComposedGeometryNode()
{
  delete PRIVATE(this);
}

/*!
  \fn void SoX3DComposedGeometryNode::createFaces(SoX3DMesh & mesh)
  Implemented in subclasses to add the faces to \a mesh, and call its end()
  method.
*/

// Makes the mesh if something has changed. The assumption is that the scene
// graph is not modified while it is being traversed.
const SoX3DMesh &
SoX3DComposedGeometryNode::getMesh(void)
{
  const SoX3DMesh::Source source(this->coord.getValue(), this->color.getValue(),
                                 this->normal.getValue(), this->texCoord.getValue());
  PRIVATE(this)->lock();
  if (!PRIVATE(this)->valid || !(PRIVATE(this)->mesh.source == source)) {
    PRIVATE(this)->mesh.begin(source, this->ccw.getValue());
    this->createFaces(PRIVATE(this)->mesh);
    PRIVATE(this)->valid = TRUE;
  }
  PRIVATE(this)->unlock();
  return PRIVATE(this)->mesh;
}

static void
apply(SoAction * action, SoNode * node)
{
  if (action->isOfType(SoGLRenderAction::getClassTypeId())) {
    node->GLRender(static_cast<SoGLRenderAction *>(action));
  }
  else node->doAction(action);
}

// Whether the color node is used. A single texture with colors replaces it.
static SbBool
use_colors(SoAction * action)
{
  SoState * state = action->getState();
  if (!state->isElementEnabled(SoLazyElement::getClassStackIndex()) ||
      SoOverrideElement::getDiffuseColorOverride(state)) return FALSE;

  // SoX3DMultiTexture always sets the combine element.
  if (state->isElementEnabled(SoTextureCombineElement::getClassStackIndex()) &&
      !SoTextureCombineElement::isDefault(state, 0)) return TRUE;
  return SoX3DTextureUnits::getNumComponents(action, 0) < 3;
}

// Sets the coordinates, texture coordinates and colors in the state. Returns
// whether the color indices can be used.
SbBool
SoX3DComposedGeometryNode::traverseProperties(SoAction * action)
{
  const SoX3DMesh & mesh = this->getMesh();
  if (this->coord.getValue()) apply(action, this->coord.getValue());
  this->setupTextureCoordinates(action, mesh);
  const SbBool colors = mesh.source.numcolors > 0 && use_colors(action);
  if (colors) apply(action, this->color.getValue());
  return colors;
}

// Every texture unit is set, since the state may have coordinates from
// elsewhere in the scene, which are not for the indices of this mesh.
void
SoX3DComposedGeometryNode::setupTextureCoordinates(SoAction * action, const SoX3DMesh & mesh)
{
  SoState * state = action->getState();
  if (!state->isElementEnabled(SoMultiTextureCoordinateElement::getClassStackIndex())) return;

  SoNode * node = this->texCoord.getValue();
  const SoMFNode * nodes = NULL;
  if (node && node->isOfType(SoX3DMultiTextureCoordinate::getClassTypeId())) {
    nodes = &static_cast<SoX3DMultiTextureCoordinate *>(node)->texCoord;
  }
  const SbBool rendering = action->isOfType(SoGLRenderAction::getClassTypeId());
  const int oldunit = SoX3DTextureUnits::get(state);
  const int last = SoX3DTextureUnits::getLast(state);
  for (int unit = 0; unit <= last; unit++) {
    // The last one is used for the rest of the units.
    if (nodes) node = nodes->getNum() ? (*nodes)[SbMin(unit, nodes->getNum() - 1)] : NULL;
    // No coordinates are used if any of the nodes lacks them, but those which
    // are computed are.
    const SbBool usenode = node && (mesh.source.numtexcoords > 0 ||
      node->isOfType(SoX3DTextureCoordinateGenerator::getClassTypeId()));
    if (usenode) {
      SoX3DTextureUnits::set(state, this, unit);
      apply(action, node);
    }
    else if (!mesh.texcoords.empty()) {
      if (rendering) SoGLMultiTextureCoordinateElement::setTexGen(state, this, unit, NULL);
      SoMultiTextureCoordinateElement::set2(state, this, unit, int(mesh.texcoords.size()),
                                            &mesh.texcoords[0]);
    }
  }
  SoX3DTextureUnits::set(state, this, oldunit);
}

// Doc in parent
void
SoX3DComposedGeometryNode::GLRender(SoGLRenderAction * action)
{
  const SoX3DMesh & mesh = this->getMesh();
  const int num = mesh.getNumTriangles() * 3;
  if (num == 0) return;

  SoState * state = action->getState();
  state->push();
  const SbBool colors = this->traverseProperties(action);
  this->setupShapeHints(state, this->ccw.getValue(), this->solid.getValue());

  if (this->shouldGLRender(action)) {
    SoMaterialBundle mb(action);
    SoTextureCoordinateBundle tb(action, TRUE);
    const SbBool textures = tb.needCoordinates();
    const SbBool normals = !mb.isColorOnly() || tb.isFunction();
    mb.sendFirst();

    const SoX3DMesh::Corner * corners = &mesh.corners[0];
    int color = 0;
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < num; i++) {
      const SoX3DMesh::Corner & corner = corners[i];
      const SbVec3f & point = mesh.coords[corner.coord];
      const SbVec3f & normal = mesh.normals[corner.normal];
      if (colors && corner.color != color) {
        color = corner.color;
        mb.send(color, TRUE);
      }
      if (normals) glNormal3fv(normal.getValue());
      if (textures) tb.send(corner.texcoord, point, normal);
      glVertex3fv(point.getValue());
    }
    glEnd();
    sogl_autocache_update(state, mesh.getNumTriangles(), FALSE);
  }
  state->pop();
}

// Doc in parent
void
SoX3DComposedGeometryNode::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  if (!this->shouldPrimitiveCount(action)) return;
  action->addNumTriangles(this->getMesh().getNumTriangles());
}

// Doc in parent
void
SoX3DComposedGeometryNode::callback(SoCallbackAction * action)
{
  SoState * state = action->getState();
  state->push();
  (void) this->traverseProperties(action);
  this->setupShapeHints(state, this->ccw.getValue(), this->solid.getValue());
  inherited::callback(action);
  state->pop();
}

// Doc in parent
void
SoX3DComposedGeometryNode::rayPick(SoRayPickAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->setupShapeHints(state, this->ccw.getValue(), this->solid.getValue());
  inherited::rayPick(action);
  state->pop();
}

// Doc in parent
void
SoX3DComposedGeometryNode::generatePrimitives(SoAction * action)
{
  const SoX3DMesh & mesh = this->getMesh();
  const int num = mesh.getNumTriangles() * 3;
  if (num == 0) return;

  SoState * state = action->getState();
  state->push();
  const SbBool colors = this->traverseProperties(action);
  {
    SoTextureCoordinateBundle tb(action, FALSE);
    SoPrimitiveVertex vertex;
    SoPointDetail pointdetail;
    SoFaceDetail facedetail;
    vertex.setDetail(&pointdetail);

    this->beginShape(action, TRIANGLES, &facedetail);
    for (int i = 0; i < num; i++) {
      const SoX3DMesh::Corner & corner = mesh.corners[i];
      const SbVec3f & point = mesh.coords[corner.coord];
      const SbVec3f & normal = mesh.normals[corner.normal];
      facedetail.setFaceIndex(mesh.faces[i / 3]);
      pointdetail.setCoordinateIndex(corner.coord);
      pointdetail.setMaterialIndex(corner.color);
      pointdetail.setNormalIndex(corner.normal);
      pointdetail.setTextureCoordIndex(corner.texcoord);
      vertex.setPoint(point);
      vertex.setNormal(normal);
      vertex.setMaterialIndex(colors ? corner.color : 0);
      if (tb.needCoordinates()) {
        vertex.setTextureCoords(tb.isFunction() ? tb.get(point, normal) : tb.get(corner.texcoord));
      }
      this->shapeVertex(&vertex);
    }
    this->endShape();
  }
  state->pop();
}

// Doc in parent
void
SoX3DComposedGeometryNode::computeBBox(SoAction * COIN_UNUSED_ARG(action), SbBox3f & box, SbVec3f & center)
{
  // An empty box is left as it is.
  this->getMesh().extendBox(box);
  if (!box.isEmpty()) center = box.getCenter();
}

// Doc in parent
void
SoX3DComposedGeometryNode::notify(SoNotList * list)
{
  // Also called when the coordinate, color and other nodes change.
  PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
