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
  \class SoX3DNurbsOrientationInterpolator SoX3DNurbsOrientationInterpolator.h Inventor/X3Dnodes/SoX3DNurbsOrientationInterpolator.h
  \brief The SoX3DNurbsOrientationInterpolator class is the X3D NurbsOrientationInterpolator node.

  \ingroup coin_X3Dnodes

  The orientation of something which moves along a NURBS curve. See ISO/IEC 19775-1, 27.4.6, and SoX3DNurbsPositionInterpolator.

  It is the shortest turn from the positive z axis to the direction of the curve. The standard does not say which axis is used. This one is
  the same as in other browsers.
*/

/*!
  \var SoSFNode SoX3DNurbsOrientationInterpolator::metadata
  Information about the node.
*/

/*!
  \var SoSFNode SoX3DNurbsOrientationInterpolator::controlPoint
  The control points. Any coordinate node can be used.
*/

/*!
  \var SoMFDouble SoX3DNurbsOrientationInterpolator::knot
  The knots, in ascending order. There is one for each control point, and as many more as the order. If the number is not right, a uniform vector is used.
*/

/*!
  \var SoSFInt32 SoX3DNurbsOrientationInterpolator::order
  The degree plus one. It can be from 2 to 32.
*/

/*!
  \var SoMFDouble SoX3DNurbsOrientationInterpolator::weight
  The weight of each control point. If there are not enough, all of them are one.
*/

/*!
  \var SoSFFloat SoX3DNurbsOrientationInterpolator::set_fraction
  Event with the parameter of the curve. It is compared to the knots. Values outside of their range are for the ends.
*/

/*!
  \var SoSFRotation SoX3DNurbsOrientationInterpolator::value_changed
  Event sent with the orientation.
*/

#include <Inventor/X3Dnodes/SoX3DNurbsOrientationInterpolator.h>

#include <Inventor/SbRotation.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DNurbsP.h"

class SoX3DNurbsOrientationInterpolatorP : public SoX3DEventInput {
public:
  SoX3DNurbsOrientationInterpolatorP(SoField * input, SoSensorCB * callback, void * closure)
    : SoX3DEventInput(input, callback, closure), offset(0.0, 0.0, 0.0), valid(FALSE), usable(FALSE) { }

  SoX3DNurbsNet net;
  SbVec3d offset;
  SbBool valid;
  SbBool usable;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DNurbsOrientationInterpolator);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNurbsOrientationInterpolator::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DNurbsOrientationInterpolator);
}

/*!
  Constructor.
*/
SoX3DNurbsOrientationInterpolator::SoX3DNurbsOrientationInterpolator(void)
{
  PRIVATE(this) = NULL;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNurbsOrientationInterpolator);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_NurbsOrientationInterpolator();
  PRIVATE(this) = new SoX3DNurbsOrientationInterpolatorP(&this->set_fraction, [](void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    static_cast<SoX3DNurbsOrientationInterpolator *>(closure)->interpolate();
  }, this);
}

/*!
  Destructor.
*/
SoX3DNurbsOrientationInterpolator::~SoX3DNurbsOrientationInterpolator()
{
  delete PRIVATE(this);
}

// Sends the events for set_fraction.
void
SoX3DNurbsOrientationInterpolator::interpolate(void)
{
  if (!PRIVATE(this)->valid) {
    PRIVATE(this)->valid = TRUE;
    SoX3DNurbsNet::Values values;
    SoX3DNurbsNet::getPoints(this->controlPoint.getValue(), values, PRIVATE(this)->offset);
    const std::vector<double> weights(this->weight.getValues(0), this->weight.getValues(0) + this->weight.getNum());
    PRIVATE(this)->usable = PRIVATE(this)->net.setCurve("SoX3DNurbsOrientationInterpolator", values, weights, this->order.getValue(), this->knot, FALSE);
  }
  if (!PRIVATE(this)->usable) return;
  const SoX3DNurbsBasis & basis = PRIVATE(this)->net.getBasis(0);
  const float fraction = this->set_fraction.getValue();
  const double u = fraction >= basis.getFirst() ? SbMin(double(fraction), basis.getLast()) : basis.getFirst();
  const int span = basis.findSpan(u);
  SoX3DNurbsNet::Value value, du, dv;
  PRIVATE(this)->net.get(span, u, 0, 0.0, value, du, dv);
  if (du.get().length() == 0.0) {
    // Control points at the same place. The direction beside it is used.
    PRIVATE(this)->net.get(span, u + ((basis.getStart(span) + basis.getEnd(span)) / 2.0 - u) * 1e-3, 0, 0.0, value, du, dv);
  }
  SbVec3d direction = du.get();
  const double length = direction.length();
  if (!(length > 0.0)) return;
  direction /= length;
  if (SoX3DEvents::canSend(&this->value_changed)) {
    this->value_changed = SbRotation(SbVec3f(0.0f, 0.0f, 1.0f), SbVec3f(direction));
  }
}

// Doc in parent
void
SoX3DNurbsOrientationInterpolator::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

// Doc in parent
void
SoX3DNurbsOrientationInterpolator::notify(SoNotList * list)
{
  const SoField * field = list->getLastField();
  if (PRIVATE(this) && field != &this->set_fraction && field != &this->value_changed) PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
