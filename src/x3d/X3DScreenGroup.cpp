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
  \class SoX3DScreenGroup SoX3DScreenGroup.h Inventor/X3Dnodes/SoX3DScreenGroup.h
  \brief The SoX3DScreenGroup class is the X3D ScreenGroup node.

  \ingroup coin_X3Dnodes

  Its children have a scale such that one unit is as large as one pixel. See ISO/IEC 19775-1,
  36.4.5.

  This is so at the origin of the group, and for what is parallel to the window, as in an
  SoX3DBillboard with the axis 0 0 0. The group moves and turns with the groups it is in, and
  can be behind other objects.

  Actions which do not know the view use the one the group was last drawn with.
*/

#include <Inventor/X3Dnodes/SoX3DScreenGroup.h>

#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/elements/SoCacheElement.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoViewVolumeElement.h>
#include <Inventor/elements/SoViewportRegionElement.h>
#include <Inventor/misc/SoState.h>
#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DScreenP.h"

class SoX3DScreenGroupP {
public:
  SoX3DScreenGroupP(void) : scale(1.0f, 1.0f, 1.0f) { }

  SbVec3f get(void) {
    this->lock();
    const SbVec3f result = this->scale;
    this->unlock();
    return result;
  }
  void set(const SbVec3f & newscale) {
    this->lock();
    this->scale = newscale;
    this->unlock();
  }

private:
  SbVec3f scale; // when it was last rendered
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

SbBool
SoX3DScreen::getScale(SoState * state, SbVec3f & scale)
{
  if (!state->isElementEnabled(SoViewVolumeElement::getClassStackIndex()) ||
      !state->isElementEnabled(SoViewportRegionElement::getClassStackIndex()) ||
      !state->isElementEnabled(SoModelMatrixElement::getClassStackIndex())) return FALSE;
  // Without a camera, the element has a standard volume, which is not that of a node.
  const SoReplacedElement * element = static_cast<const SoReplacedElement *>(state->getConstElement(SoViewVolumeElement::getClassStackIndex()));
  if (element->getNodeId() == 0) return FALSE;
  const SbViewVolume & volume = SoViewVolumeElement::get(state);
  const short pixels = SoViewportRegionElement::get(state).getViewportSizePixels()[1];
  if (!(volume.getDepth() > 0.0f) || !(volume.getHeight() > 0.0f) || pixels < 1) return FALSE;
  const SbMatrix & matrix = SoModelMatrixElement::get(state);
  SbVec3f origin;
  matrix.multVecMatrix(SbVec3f(0.0f, 0.0f, 0.0f), origin);
  float size = volume.getHeight() / pixels;
  if (volume.getProjectionType() == SbViewVolume::PERSPECTIVE) {
    const float distance = (origin - volume.getProjectionPoint()).dot(volume.getProjectionDirection());
    // It is not visible in front of the near plane.
    size *= SbMax(distance / volume.getNearDist(), 1.0f);
  }
  for (int i = 0; i < 3; i++) {
    const float length = SbVec3f(matrix[i][0], matrix[i][1], matrix[i][2]).length();
    if (!(length > 0.0f)) return FALSE;
    scale[i] = size / length;
  }
  return TRUE;
}

SbVec3f
SoX3DScreen::getOrigin(SoState * state)
{
  SbVec3f origin, point;
  SoModelMatrixElement::get(state).multVecMatrix(SbVec3f(0.0f, 0.0f, 0.0f), origin);
  SoViewVolumeElement::get(state).projectToScreen(origin, point);
  const SbVec2s size = SoViewportRegionElement::get(state).getViewportSizePixels();
  return SbVec3f(point[0] * size[0], point[1] * size[1], point[2]);
}

SO_NODE_SOURCE(SoX3DScreenGroup);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DScreenGroup::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DScreenGroup);
}

/*!
  Constructor.
*/
SoX3DScreenGroup::SoX3DScreenGroup(void)
{
  PRIVATE(this) = new SoX3DScreenGroupP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DScreenGroup);
  SO_X3D_ADD_FIELDS_ScreenGroup();
}

/*!
  Destructor.
*/
SoX3DScreenGroup::~SoX3DScreenGroup()
{
  delete PRIVATE(this);
}

// Doc in parent
SbMatrix
SoX3DScreenGroup::makeMatrix(SoState * state) const
{
  SbVec3f scale;
  if (!state || !SoX3DScreen::getScale(state, scale)) scale = PRIVATE(this)->get();
  else if (state->getAction()->isOfType(SoGLRenderAction::getClassTypeId())) PRIVATE(this)->set(scale);
  SbMatrix matrix;
  matrix.setScale(scale);
  return matrix;
}

// Doc in parent
void
SoX3DScreenGroup::getBoundingBox(SoGetBoundingBoxAction * action)
{
  // The size changes with the view.
  SoCacheElement::invalidate(action->getState());
  inherited::getBoundingBox(action);
}

#undef PRIVATE

#endif // HAVE_X3D
