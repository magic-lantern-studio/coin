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
  \class SoX3DLOD SoX3DLOD.h Inventor/X3Dnodes/SoX3DLOD.h
  \brief The SoX3DLOD class is the X3D LOD node.

  \ingroup coin_X3Dnodes

  A group with versions of the same object, where the first ones have more detail.
  The distance to the viewer decides which one is used. See ISO/IEC 19775-1, 23.4.3.

  The first child is used if there are no ranges. The bounding box has all of the
  children, so that it does not depend on the view.
*/

/*!
  \var SoSFVec3f SoX3DLOD::center
  The point which distances to the viewer are measured from.
*/

/*!
  \var SoSFBool SoX3DLOD::forceTransitions
  Whether no level can be skipped. They never are, so this has no effect.
*/

/*!
  \var SoSFInt32 SoX3DLOD::level_changed
  Event with the index of the child which is used, when that is another one.
*/

/*!
  \var SoMFFloat SoX3DLOD::range
  The distances where the next child is used, in increasing order.
*/

#include <Inventor/X3Dnodes/SoX3DLOD.h>

#include <atomic>

#include <Inventor/SbMatrix.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoViewingMatrixElement.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/sensors/SoOneShotSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DLODP {
public:
  SoX3DLODP(SoX3DLOD * node) : level(-1), master(node), sent(-1), sensor(sendCB, this) { }

  std::atomic<int> level; // which was last rendered

  // Events can not be sent while the scene is being rendered.
  void setLevel(const int newlevel) {
    if (this->level.exchange(newlevel) != newlevel) this->sensor.schedule();
  }

private:
  static void sendCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    SoX3DLODP * thisp = static_cast<SoX3DLODP *>(closure);
    if (thisp->sent == thisp->level) return;
    thisp->sent = thisp->level;
    const SoX3DEvents::Scope scope(SbTime::getTimeOfDay());
    thisp->master->level_changed = thisp->sent;
  }

  SoX3DLOD * master;
  int sent;
  SoOneShotSensor sensor;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DLOD);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DLOD::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DLOD);
}

/*!
  Constructor.
*/
SoX3DLOD::SoX3DLOD(void)
{
  PRIVATE(this) = new SoX3DLODP(this);
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DLOD);
  SO_X3D_ADD_FIELDS_LOD();
}

/*!
  Destructor.
*/
SoX3DLOD::~SoX3DLOD()
{
  delete PRIVATE(this);
}

// Doc in parent
int
SoX3DLOD::getCurrentChoice(void) const
{
  return SbMax(int(PRIVATE(this)->level), 0);
}

// Doc in parent
int
SoX3DLOD::chooseChild(SoAction * action)
{
  SoState * state = action->getState();
  if (this->getNumChildren() == 0 || !state->isElementEnabled(SoViewingMatrixElement::getClassStackIndex()) ||
      !state->isElementEnabled(SoModelMatrixElement::getClassStackIndex())) return this->getCurrentChoice();

  const SbMatrix & viewing = SoViewingMatrixElement::get(state);
  const SbBool rendering = action->isOfType(SoGLRenderAction::getClassTypeId());
  // This is when there is no camera, as when a part of the scene is searched.
  if (!rendering && viewing == SbMatrix::identity()) return this->getCurrentChoice();

  int level = 0;
  const SbMatrix toeye = SoModelMatrixElement::get(state) * viewing;
  if (toeye.det4() != 0.0f) {
    SbVec3f viewer;
    toeye.inverse().multVecMatrix(SbVec3f(0.0f, 0.0f, 0.0f), viewer);
    const float distance = (viewer - this->center.getValue()).length();
    while (level < this->range.getNum() && distance >= this->range[level]) level++;
  }
  level = SbMin(level, this->getNumChildren() - 1);
  if (rendering) PRIVATE(this)->setLevel(level);
  return level;
}

// Doc in parent
void
SoX3DLOD::getBoundingBox(SoGetBoundingBoxAction * action)
{
  SoX3DGroupingNode::getBoundingBox(action);
}

#undef PRIVATE

#endif // HAVE_X3D
