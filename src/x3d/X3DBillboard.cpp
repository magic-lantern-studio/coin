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
  \class SoX3DBillboard SoX3DBillboard.h Inventor/X3Dnodes/SoX3DBillboard.h
  \brief The SoX3DBillboard class is the X3D Billboard node.

  \ingroup coin_X3Dnodes

  A group which turns its children so that their z axis points at the viewer. See
  ISO/IEC 19775-1, 23.4.1.

  Its bounding box is for all directions, so it is larger than the children. Without
  a view, such as when an SoGetMatrixAction is applied, the direction is the one the
  node was last rendered with.
*/

/*!
  \var SoSFVec3f SoX3DBillboard::axisOfRotation
  The axis the children are turned around. If it is 0 0 0, they are turned to have
  the same up direction as the viewer. Default value is 0 1 0.
*/

#include <Inventor/X3Dnodes/SoX3DBillboard.h>

#include <cmath>

#include <Inventor/SbBox3f.h>
#include <Inventor/SbMatrix.h>
#include <Inventor/SbRotation.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoViewingMatrixElement.h>
#include <Inventor/misc/SoChildList.h>
#include <Inventor/misc/SoState.h>

#include "x3d/SoX3DMacrosP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DBillboardP {
public:
  SoX3DBillboardP(void) : rotation(SbRotation::identity()) { }

  SbRotation get(void) {
    this->lock();
    const SbRotation result = this->rotation;
    this->unlock();
    return result;
  }
  void set(const SbRotation & newrotation) {
    this->lock();
    this->rotation = newrotation;
    this->unlock();
  }

private:
  SbRotation rotation; // when it was last rendered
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

// SbVec3f::normalize() has a warning if the length is zero.
static SbBool
make_unit(SbVec3f & v)
{
  const float length = v.length();
  if (!(length > 1e-6f)) return FALSE;
  v /= length;
  return TRUE;
}

// The rotation for a viewer at a position, both in the local coordinate system.
static SbRotation
face_viewer(SbVec3f viewer, SbVec3f up, SbVec3f axis)
{
  SbVec3f z(0.0f, 0.0f, 1.0f);
  if (!make_unit(viewer)) return SbRotation::identity();
  if (make_unit(axis)) {
    // What is left when the part along the axis is removed.
    viewer -= axis * viewer.dot(axis);
    z -= axis * z.dot(axis);
    if (!make_unit(viewer) || !make_unit(z)) return SbRotation::identity();
    return SbRotation(axis, std::atan2(z.cross(viewer).dot(axis), z.dot(viewer)));
  }
  SbVec3f x = up.cross(viewer);
  if (!make_unit(x)) return SbRotation(z, viewer);
  const SbVec3f y = viewer.cross(x);
  const SbMatrix matrix(x[0], x[1], x[2], 0.0f, y[0], y[1], y[2], 0.0f,
                        viewer[0], viewer[1], viewer[2], 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
  return SbRotation(matrix);
}

SO_NODE_SOURCE(SoX3DBillboard);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DBillboard::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DBillboard);
}

/*!
  Constructor.
*/
SoX3DBillboard::SoX3DBillboard(void)
{
  PRIVATE(this) = new SoX3DBillboardP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DBillboard);
  SO_X3D_ADD_FIELDS_Billboard();
}

/*!
  Destructor.
*/
SoX3DBillboard::~SoX3DBillboard()
{
  delete PRIVATE(this);
}

// Doc in parent
SbMatrix
SoX3DBillboard::makeMatrix(SoState * state) const
{
  SbRotation rotation = PRIVATE(this)->get();
  if (state && state->isElementEnabled(SoViewingMatrixElement::getClassStackIndex())) {
    const SbMatrix & viewing = SoViewingMatrixElement::get(state);
    const SbMatrix toeye = SoModelMatrixElement::get(state) * viewing;
    const SbBool rendering = state->getAction()->isOfType(SoGLRenderAction::getClassTypeId());
    // The viewing matrix is the identity when there is no camera.
    if ((rendering || viewing != SbMatrix::identity()) && toeye.det4() != 0.0f) {
      const SbMatrix inverse = toeye.inverse();
      SbVec3f viewer, up;
      inverse.multVecMatrix(SbVec3f(0.0f, 0.0f, 0.0f), viewer);
      inverse.multDirMatrix(SbVec3f(0.0f, 1.0f, 0.0f), up);
      rotation = face_viewer(viewer, up, this->axisOfRotation.getValue());
      if (rendering) PRIVATE(this)->set(rotation);
    }
  }
  SbMatrix matrix;
  matrix.setRotate(rotation);
  return matrix;
}

// The box is stored in caches which do not depend on the view.

// Doc in parent
void
SoX3DBillboard::getBoundingBox(SoGetBoundingBoxAction * action)
{
  SbVec3f axis = this->axisOfRotation.getValue();
  const SbBool hasaxis = make_unit(axis);
  SbBox3f box;
  const SoChildList * children = this->getChildren();
  for (int i = 0; i < children->getLength(); i++) {
    SoGetBoundingBoxAction child(action->getViewportRegion());
    child.apply((*children)[i]);
    const SbBox3f childbox = child.getBoundingBox();
    if (childbox.isEmpty()) continue;
    for (int j = 0; j < 8; j++) {
      const SbVec3f corner(childbox.getMin()[0] + (j & 1 ? childbox.getMax()[0] - childbox.getMin()[0] : 0.0f),
                           childbox.getMin()[1] + (j & 2 ? childbox.getMax()[1] - childbox.getMin()[1] : 0.0f),
                           childbox.getMin()[2] + (j & 4 ? childbox.getMax()[2] - childbox.getMin()[2] : 0.0f));
      // It moves in a circle around the axis, or on a sphere if there is none.
      const SbVec3f middle = hasaxis ? axis * corner.dot(axis) : SbVec3f(0.0f, 0.0f, 0.0f);
      const float radius = (corner - middle).length();
      SbVec3f size(radius, radius, radius);
      for (int k = 0; k < 3 && hasaxis; k++) size[k] *= std::sqrt(SbMax(1.0f - axis[k] * axis[k], 0.0f));
      box.extendBy(middle - size);
      box.extendBy(middle + size);
    }
  }
  if (box.isEmpty()) return;
  action->extendBy(box);
  action->setCenter(box.getCenter(), TRUE);
}

#undef PRIVATE

#endif // HAVE_X3D
