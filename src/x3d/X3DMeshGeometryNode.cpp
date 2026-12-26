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

/*!
  \class SoX3DMeshGeometryNode SoX3DMeshGeometryNode.h Inventor/X3Dnodes/SoX3DMeshGeometryNode.h
  \brief The SoX3DMeshGeometryNode class is the base class for X3D geometry which is made of polygons.

  \ingroup coin_X3Dnodes

  This is not a node type of the standard. Subclasses have the fields, and make
  the faces.
*/

#include <Inventor/X3Dnodes/SoX3DMeshGeometryNode.h>

#include <Inventor/SoPrimitiveVertex.h>
#include <Inventor/X3Dnodes/SoX3DMultiTextureCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DTextureCoordinate.h>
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
#include <Inventor/misc/SoState.h>
#include <Inventor/system/gl.h>

#include "coindefs.h"
#include "rendering/SoGL.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DTextureUnitsP.h"
#include "x3d/SoX3DVertexAttributesP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DMeshGeometryNodeP {
public:
  SoX3DMeshGeometryNodeP(void) : valid(FALSE) { }
  SoX3DMesh mesh;
  SoX3DMeshGeometryNode::Properties properties; // those of the mesh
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

SO_NODE_ABSTRACT_SOURCE(SoX3DMeshGeometryNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DMeshGeometryNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DMeshGeometryNode);
}

/*!
  Constructor.
*/
SoX3DMeshGeometryNode::SoX3DMeshGeometryNode(void)
{
  PRIVATE(this) = new SoX3DMeshGeometryNodeP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DMeshGeometryNode);
}

/*!
  Destructor.
*/
SoX3DMeshGeometryNode::~SoX3DMeshGeometryNode()
{
  delete PRIVATE(this);
}

/*!
  \fn void SoX3DMeshGeometryNode::getProperties(Properties & properties)
  Implemented in subclasses to get the values of the fields.
*/

/*!
  \fn void SoX3DMeshGeometryNode::createFaces(SoX3DMesh & mesh)
  Implemented in subclasses to add the faces to \a mesh, and call its end()
  method.
*/

/*!
  Must be called when the mesh has to change for another reason than that a field has.
*/
void
SoX3DMeshGeometryNode::invalidateMesh(void)
{
  PRIVATE(this)->valid = FALSE;
}

// Makes the mesh if something has changed. The assumption is that the scene
// graph is not modified while it is being traversed.
const SoX3DMesh &
SoX3DMeshGeometryNode::getMesh(void)
{
  PRIVATE(this)->lock();
  Properties properties;
  this->getProperties(properties);
  const SoX3DMesh::Source source(properties.coord, properties.color, properties.normal, properties.texcoord);
  if (!PRIVATE(this)->valid || !(PRIVATE(this)->mesh.source == source)) {
    PRIVATE(this)->mesh.begin(source, properties.ccw);
    this->createFaces(PRIVATE(this)->mesh);
    PRIVATE(this)->properties = properties;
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

// Sets the coordinates, texture coordinates and colors in the state. Returns
// whether the color indices can be used.
SbBool
SoX3DMeshGeometryNode::traverseProperties(SoAction * action)
{
  const SoX3DMesh & mesh = this->getMesh();
  const Properties & properties = PRIVATE(this)->properties;
  if (properties.coord) apply(action, properties.coord);
  this->setupTextureCoordinates(action, mesh);
  const SbBool colors = mesh.source.numcolors > 0 && SoX3DTextureUnits::useColors(action);
  if (colors) apply(action, properties.color);
  return colors;
}

// Every texture unit is set, since the state may have coordinates from
// elsewhere in the scene, which are not for the indices of this mesh.
void
SoX3DMeshGeometryNode::setupTextureCoordinates(SoAction * action, const SoX3DMesh & mesh)
{
  SoState * state = action->getState();
  if (!state->isElementEnabled(SoMultiTextureCoordinateElement::getClassStackIndex())) return;

  SoNode * node = PRIVATE(this)->properties.texcoord;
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
    if ((!usenode || node->isOfType(SoX3DTextureCoordinate::getClassTypeId())) && SoX3DTextureUnits::is3D(state, unit)) {
      this->setupTexture3(action, unit, FALSE); // two dimensions are not enough
    }
    else if (usenode) {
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
SoX3DMeshGeometryNode::GLRender(SoGLRenderAction * action)
{
  const SoX3DMesh & mesh = this->getMesh();
  const int num = mesh.getNumTriangles() * 3;
  if (num == 0) return;

  SoState * state = action->getState();
  state->push();
  const SbBool colors = this->traverseProperties(action);
  this->setupShapeHints(state, PRIVATE(this)->properties.ccw, PRIVATE(this)->properties.solid);

  if (this->shouldGLRender(action)) {
    SoMaterialBundle mb(action);
    SoTextureCoordinateBundle tb(action, TRUE);
    const SbBool textures = tb.needCoordinates();
    const SbBool normals = !mb.isColorOnly() || tb.isFunction();
    mb.sendFirst();

    const SoX3DVertexAttributes attributes(state, this);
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
      attributes.send(corner.coord, point);
    }
    glEnd();
    sogl_autocache_update(state, mesh.getNumTriangles(), FALSE);
  }
  state->pop();
}

// Doc in parent
void
SoX3DMeshGeometryNode::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  if (!this->shouldPrimitiveCount(action)) return;
  action->addNumTriangles(this->getMesh().getNumTriangles());
}

// Doc in parent
void
SoX3DMeshGeometryNode::callback(SoCallbackAction * action)
{
  SoState * state = action->getState();
  state->push();
  (void) this->traverseProperties(action); // makes the mesh
  this->setupShapeHints(state, PRIVATE(this)->properties.ccw, PRIVATE(this)->properties.solid);
  inherited::callback(action);
  state->pop();
}

// Doc in parent
void
SoX3DMeshGeometryNode::rayPick(SoRayPickAction * action)
{
  (void) this->getMesh();
  SoState * state = action->getState();
  state->push();
  this->setupShapeHints(state, PRIVATE(this)->properties.ccw, PRIVATE(this)->properties.solid);
  inherited::rayPick(action);
  state->pop();
}

// Doc in parent
void
SoX3DMeshGeometryNode::generatePrimitives(SoAction * action)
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

    // Picked points have texture coordinates also without a texture. The callback action is for
    // the pick sensors.
    const SoMultiTextureCoordinateElement * pickcoords = NULL;
    if (action->isOfType(SoRayPickAction::getClassTypeId()) || action->isOfType(SoCallbackAction::getClassTypeId())) {
      pickcoords = SoMultiTextureCoordinateElement::getInstance(state);
      if (pickcoords->getType(0) != SoMultiTextureCoordinateElement::EXPLICIT ||
          pickcoords->getNum(0) == 0) pickcoords = NULL;
    }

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
      else if (pickcoords && corner.texcoord < pickcoords->getNum(0)) {
        vertex.setTextureCoords(pickcoords->get4(0, corner.texcoord));
      }
      this->shapeVertex(&vertex);
    }
    this->endShape();
  }
  state->pop();
}

// Doc in parent
void
SoX3DMeshGeometryNode::computeBBox(SoAction * COIN_UNUSED_ARG(action), SbBox3f & box, SbVec3f & center)
{
  // An empty box is left as it is.
  this->getMesh().extendBox(box);
  if (!box.isEmpty()) center = box.getCenter();
}

// Doc in parent
void
SoX3DMeshGeometryNode::notify(SoNotList * list)
{
  // Also called when the coordinate, color and other nodes change.
  PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
