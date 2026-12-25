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
  \class SoX3DVolumeDataNode SoX3DVolumeDataNode.h Inventor/X3Dnodes/SoX3DVolumeDataNode.h
  \brief The SoX3DVolumeDataNode class is the base class of all X3D nodes with volumes.

  \ingroup coin_X3Dnodes

  See ISO/IEC 19775-1, 41.3.2. The data is an X3D texture with three dimensions. Its first
  image is at the lowest z coordinate, so images follow in the direction of the z axis.

  Volumes are drawn by a shader, which follows the ray of each pixel through the data. They
  are drawn after everything which is not transparent. Shapes which are not transparent
  hide the part of the volume behind them, also if they are inside it. Clip planes cut
  volumes. Fog and lights are used as for other shapes. Volumes are not sorted with other
  transparent objects which intersect them. With SoGLRenderAction::SORTED_LAYERS_BLEND they
  are not drawn, like all nodes which are drawn after the scene.

  The opacity of a voxel is for a distance which is as long as its shortest side. So data with
  more voxels in the same size looks denser. There is one step for this distance. The value of an SoComplexity node in front of the scene
  can change this: 0 makes the steps twice as long, and 1 half as long.

  The data needs one byte for each component in the memory of the graphics hardware, so
  512 x 512 x 512 voxels with one component need 128 MB. If the data is too large for OpenGL,
  a smaller copy is used, with a warning. Shaders of OpenGL 2.1 are needed.

  Picking uses the bounds of the volume.
*/

/*!
  \var SoSFNode SoX3DVolumeDataNode::metadata
  Information about the node.
*/

/*!
  \var SoSFVec3f SoX3DVolumeDataNode::bboxCenter
  Center of the bounding box given by the author of the scene. This is only a hint, which
  Coin does not use.
*/

/*!
  \var SoSFVec3f SoX3DVolumeDataNode::bboxSize
  Size of the bounding box given by the author of the scene, see \a bboxCenter.
*/

/*!
  \var SoSFVec3f SoX3DVolumeDataNode::dimensions
  The size of the volume, which is around the origin. With one dimension of 0 it is a
  plane, with two a line and with three a point.
*/

#include <Inventor/X3Dnodes/SoX3DVolumeDataNode.h>

#include <Inventor/SbBox3f.h>
#include <Inventor/SoPrimitiveVertex.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoCacheElement.h>
#include <Inventor/elements/SoGLCacheContextElement.h>
#include <Inventor/elements/SoShapeStyleElement.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DVolumeDataNodeP {
public:
  SoX3DVolumeShader::Renderer renderer;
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

SO_NODE_ABSTRACT_SOURCE(SoX3DVolumeDataNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DVolumeDataNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DVolumeDataNode);
}

/*!
  Constructor.
*/
SoX3DVolumeDataNode::SoX3DVolumeDataNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DVolumeDataNode);
  PRIVATE(this) = new SoX3DVolumeDataNodeP;
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DVolumeDataNode();
}

/*!
  Destructor.
*/
SoX3DVolumeDataNode::~SoX3DVolumeDataNode()
{
  delete PRIVATE(this);
}

/*!
  \fn void SoX3DVolumeDataNode::setupShader(SoX3DVolumeShader & shader) const
  Adds the data and the styles. \a shader is an internal class.
*/

// Negative dimensions make no sense.
static SbVec3f
get_dimensions(const SoSFVec3f & field)
{
  const SbVec3f & value = field.getValue();
  return SbVec3f(SbMax(value[0], 0.0f), SbMax(value[1], 0.0f), SbMax(value[2], 0.0f));
}

// Doc in parent
void
SoX3DVolumeDataNode::GLRender(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  const unsigned int flags = SoShapeStyleElement::get(state)->getFlags();
  if (flags & (SoShapeStyleElement::INVISIBLE | SoShapeStyleElement::SHADOWMAP)) return;
  if (flags & SoShapeStyleElement::BBOXCMPLX) {
    if (!action->handleTransparency(FALSE)) this->GLRenderBoundingBox(action);
    return;
  }
  // The picture depends on the viewer and what is drawn already.
  if (state->isCacheOpen()) SoCacheElement::invalidate(state);
  SoGLCacheContextElement::shouldAutoCache(state, SoGLCacheContextElement::DONT_AUTO_CACHE);
  // WEIGHTED_BLEND has buffers for which the shader is not made, so it is drawn after them.
  if (action->getTransparencyType() != SoGLRenderAction::WEIGHTED_BLEND && action->handleTransparency(TRUE)) return;
  if (!action->isRenderingDelayedPaths() && !action->isRenderingTranspPaths()) {
    // The action does not sort transparent objects.
    action->addDelayedPath(action->getCurPath()->copy());
    return;
  }

  SoX3DVolumeShader shader(get_dimensions(this->dimensions));
  this->setupShader(shader);
  if (shader.isReady()) {
    PRIVATE(this)->lock();
    shader.render(action, this, PRIVATE(this)->renderer);
    PRIVATE(this)->unlock();
  }
}

// Doc in parent
void
SoX3DVolumeDataNode::generatePrimitives(SoAction * action)
{
  const SbVec3f size = get_dimensions(this->dimensions), half = size * 0.5f;
  int numflat = 0;
  for (int i = 0; i < 3; i++) if (!(size[i] > 0.0f)) numflat++;
  SoPrimitiveVertex vertex;
  if (numflat >= 2) {
    this->beginShape(action, numflat == 3 ? SoShape::POINTS : SoShape::LINES);
    vertex.setPoint(-half);
    this->shapeVertex(&vertex);
    if (numflat == 2) {
      vertex.setPoint(half);
      this->shapeVertex(&vertex);
    }
    this->endShape();
    return;
  }
  this->beginShape(action, SoShape::QUADS);
  for (int axis = 0; axis < 3; axis++) {
    if (numflat == 1 && size[axis] > 0.0f) continue;
    const int u = (axis + 1) % 3, v = (axis + 2) % 3;
    for (int side = numflat == 1 ? 1 : 0; side < 2; side++) {
      SbVec3f normal(0.0f, 0.0f, 0.0f);
      normal[axis] = side ? 1.0f : -1.0f;
      vertex.setNormal(normal);
      for (int i = 0; i < 4; i++) {
        const int corner = side ? i : 3 - i; // counterclockwise from outside
        SbVec3f point;
        point[axis] = side ? half[axis] : -half[axis];
        point[u] = corner == 1 || corner == 2 ? half[u] : -half[u];
        point[v] = corner >= 2 ? half[v] : -half[v];
        vertex.setPoint(point);
        this->shapeVertex(&vertex);
      }
    }
  }
  this->endShape();
}

// Doc in parent
void
SoX3DVolumeDataNode::computeBBox(SoAction * action, SbBox3f & box, SbVec3f & center)
{
  const SbVec3f half = get_dimensions(this->dimensions) * 0.5f;
  box.setBounds(-half, half);
  center.setValue(0.0f, 0.0f, 0.0f);
}

#undef PRIVATE

#endif // HAVE_X3D
