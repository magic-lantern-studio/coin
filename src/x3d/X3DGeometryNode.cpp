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
  \class SoX3DGeometryNode SoX3DGeometryNode.h Inventor/X3Dnodes/SoX3DGeometryNode.h
  \brief The SoX3DGeometryNode class is the base class for X3D geometry.

  \ingroup coin_X3Dnodes
*/

/*!
  \var SoSFNode SoX3DGeometryNode::metadata
  Information about the node.
*/

#include <Inventor/X3Dnodes/SoX3DGeometryNode.h>

#include <Inventor/SbBox3f.h>
#include <Inventor/SbVec4f.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoGLMultiTextureCoordinateElement.h>
#include <Inventor/elements/SoLazyElement.h>
#include <Inventor/elements/SoOverrideElement.h>
#include <Inventor/elements/SoShapeHintsElement.h>
#include <Inventor/system/gl.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DPerThreadP.h"
#include "x3d/SoX3DSidesP.h"
#include "x3d/SoX3DTextureUnitsP.h"

// Texture coordinates for textures with three dimensions, from the box around a shape.
class SoX3DGeometryNodeP {
public:
  struct Setup {
    SbVec3f factor, offset;
    SbVec4f result;
  };
  SoX3DPerThread<Setup> setup;

  static const SbVec4f & generate(void * userdata, const SbVec3f & point, const SbVec3f &) {
    Setup * setup = static_cast<Setup *>(userdata);
    for (int i = 0; i < 3; i++) setup->result[i] = point[i] * setup->factor[i] + setup->offset[i];
    setup->result[3] = 1.0f;
    return setup->result;
  }
  // Has OpenGL compute the same.
  static void texgen(void * userdata);
};

void
SoX3DGeometryNodeP::texgen(void * userdata)
{
  static const GLenum axes[] = { GL_S, GL_T, GL_R, GL_Q };
  const Setup * setup = static_cast<Setup *>(userdata);
  for (int i = 0; i < 4; i++) {
    GLfloat plane[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    if (i < 3) {
      plane[i] = setup->factor[i];
      plane[3] = setup->offset[i];
    }
    glTexGeni(axes[i], GL_TEXTURE_GEN_MODE, GL_OBJECT_LINEAR);
    glTexGenfv(axes[i], GL_OBJECT_PLANE, plane);
  }
}

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_ABSTRACT_SOURCE(SoX3DGeometryNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGeometryNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DGeometryNode);
}

/*!
  Constructor.
*/
SoX3DGeometryNode::SoX3DGeometryNode(void)
{
  PRIVATE(this) = new SoX3DGeometryNodeP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGeometryNode);
  SO_X3D_ADD_FIELDS_X3DNode();
}

/*!
  Destructor.
*/
SoX3DGeometryNode::~SoX3DGeometryNode()
{
  delete PRIVATE(this);
}

/*!
  Sets up vertex ordering, and back face culling if \a solid is \c TRUE. Call
  this between a push and a pop of \a state.
*/
void
SoX3DGeometryNode::setupShapeHints(SoState * state, const SbBool ccw, const SbBool solid)
{
  if (SoOverrideElement::getFlags(state) & SoOverrideElement::SHAPE_HINTS) return;
  SoShapeHintsElement::set(state, this,
                           ccw ? SoShapeHintsElement::COUNTERCLOCKWISE :
                           SoShapeHintsElement::CLOCKWISE,
                           solid ? SoShapeHintsElement::SOLID :
                           SoShapeHintsElement::UNKNOWN_SHAPE_TYPE,
                           SoShapeHintsElement::FACE_TYPE_AS_IS);
  // SoX3DShape has set which faces are culled.
  const SoX3DSides::Side side = SoX3DSides::get();
  if (side == SoX3DSides::BOTH) return;
  if (!solid) SoLazyElement::setBackfaceCulling(state, TRUE);
  else if (side == SoX3DSides::BACK) glCullFace(GL_FRONT_AND_BACK);
}

/*!
  Like the method in SoShape, but also \c FALSE for the front of a shape whose back was not
  drawn. Such a shape is drawn later, with both sides.
*/
SbBool
SoX3DGeometryNode::shouldGLRender(SoGLRenderAction * action)
{
  const SoX3DSides::Side side = SoX3DSides::get();
  if (side == SoX3DSides::FRONT && SoX3DSides::isSkipped()) return FALSE;
  const SbBool result = inherited::shouldGLRender(action);
  if (side == SoX3DSides::BACK && !result) SoX3DSides::setSkipped();
  return result;
}

/*!
  Sets up the texture coordinates for all textures with three dimensions. Call this
  between a push and a pop of the state. It is for shapes which render coordinates with
  two dimensions, as these are replaced by OpenGL.
*/
void
SoX3DGeometryNode::setupTextures3(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  const int last = SoX3DTextureUnits::getLast(state);
  for (int unit = 0; unit <= last; unit++) {
    if (SoX3DTextureUnits::is3D(state, unit)) this->setupTexture3(action, unit, TRUE);
  }
}

/*!
  Sets up the texture coordinates for a texture with three dimensions. They are computed
  from the bounding box of the shape, by OpenGL if \a useopengl is \c TRUE, and by a
  function in the state if not. For a cube map, they are the points themselves.
*/
void
SoX3DGeometryNode::setupTexture3(SoAction * action, const int unit, const SbBool useopengl)
{
  SbBox3f box;
  SbVec3f center;
  this->computeBBox(action, box, center);
  if (box.isEmpty()) return;
  SoX3DGeometryNodeP::Setup * setup = PRIVATE(this)->setup.get();
  const SbBool cubemap = SoX3DTextureUnits::isCubeMap(action->getState(), unit);
  const SbVec3f & lowest = box.getMin(), & highest = box.getMax();
  for (int i = 0; i < 3; i++) {
    const float size = highest[i] - lowest[i];
    const SbBool reverse = i == 2; // from the front to the back
    setup->factor[i] = size > 0.0f ? (reverse ? -1.0f : 1.0f) / size : 0.0f;
    setup->offset[i] = -(reverse ? highest : lowest)[i] * setup->factor[i];
    if (cubemap) {
      setup->factor[i] = 1.0f;
      setup->offset[i] = 0.0f;
    }
  }
  if (action->isOfType(SoGLRenderAction::getClassTypeId())) {
    SoGLMultiTextureCoordinateElement::setTexGen(action->getState(), this, unit, useopengl ? SoX3DGeometryNodeP::texgen : NULL,
                                                 setup, SoX3DGeometryNodeP::generate, setup);
  }
  else {
    SoMultiTextureCoordinateElement::setFunction(action->getState(), this, unit, SoX3DGeometryNodeP::generate, setup);
  }
}

#undef PRIVATE

#endif // HAVE_X3D
