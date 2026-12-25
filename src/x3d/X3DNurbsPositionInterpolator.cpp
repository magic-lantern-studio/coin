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
  \class SoX3DNurbsPositionInterpolator SoX3DNurbsPositionInterpolator.h Inventor/X3Dnodes/SoX3DNurbsPositionInterpolator.h
  \brief The SoX3DNurbsPositionInterpolator class is the X3D NurbsPositionInterpolator node.

  \ingroup coin_X3Dnodes

  It moves along a NURBS curve. See ISO/IEC 19775-1, 27.4.8, and SoX3DNurbsCurve.
*/

/*!
  \var SoSFNode SoX3DNurbsPositionInterpolator::metadata
  Information about the node.
*/

/*!
  \var SoSFNode SoX3DNurbsPositionInterpolator::controlPoint
  The control points. Any coordinate node can be used.
*/

/*!
  \var SoMFDouble SoX3DNurbsPositionInterpolator::knot
  The knots, in ascending order. There is one for each control point, and as many more as the order. If the number is not right, a uniform vector is used.
*/

/*!
  \var SoSFInt32 SoX3DNurbsPositionInterpolator::order
  The degree plus one. It can be from 2 to 32.
*/

/*!
  \var SoMFDouble SoX3DNurbsPositionInterpolator::weight
  The weight of each control point. If there are not enough, all of them are one.
*/

/*!
  \var SoSFFloat SoX3DNurbsPositionInterpolator::set_fraction
  Event with the parameter of the curve. It is compared to the knots. Values outside of their range are for the ends.
*/

/*!
  \var SoSFVec3f SoX3DNurbsPositionInterpolator::value_changed
  Event sent with the position.
*/

#include <Inventor/X3Dnodes/SoX3DNurbsPositionInterpolator.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DNurbsP.h"

class SoX3DNurbsPositionInterpolatorP : public SoX3DEventInput {
public:
  SoX3DNurbsPositionInterpolatorP(SoField * input, SoSensorCB * callback, void * closure)
    : SoX3DEventInput(input, callback, closure), offset(0.0, 0.0, 0.0), valid(FALSE), usable(FALSE) { }

  SoX3DNurbsNet net;
  SbVec3d offset;
  SbBool valid;
  SbBool usable;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DNurbsPositionInterpolator);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNurbsPositionInterpolator::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DNurbsPositionInterpolator);
}

/*!
  Constructor.
*/
SoX3DNurbsPositionInterpolator::SoX3DNurbsPositionInterpolator(void)
{
  PRIVATE(this) = NULL;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNurbsPositionInterpolator);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_NurbsPositionInterpolator();
  PRIVATE(this) = new SoX3DNurbsPositionInterpolatorP(&this->set_fraction, [](void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    static_cast<SoX3DNurbsPositionInterpolator *>(closure)->interpolate();
  }, this);
}

/*!
  Destructor.
*/
SoX3DNurbsPositionInterpolator::~SoX3DNurbsPositionInterpolator()
{
  delete PRIVATE(this);
}

// Sends the events for set_fraction.
void
SoX3DNurbsPositionInterpolator::interpolate(void)
{
  if (!PRIVATE(this)->valid) {
    PRIVATE(this)->valid = TRUE;
    SoX3DNurbsNet::Values values;
    SoX3DNurbsNet::getPoints(this->controlPoint.getValue(), values, PRIVATE(this)->offset);
    const std::vector<double> weights(this->weight.getValues(0), this->weight.getValues(0) + this->weight.getNum());
    PRIVATE(this)->usable = PRIVATE(this)->net.setCurve("SoX3DNurbsPositionInterpolator", values, weights, this->order.getValue(), this->knot, FALSE);
  }
  if (!PRIVATE(this)->usable) return;
  const SoX3DNurbsBasis & basis = PRIVATE(this)->net.getBasis(0);
  const float fraction = this->set_fraction.getValue();
  const double u = fraction >= basis.getFirst() ? SbMin(double(fraction), basis.getLast()) : basis.getFirst();
  const int span = basis.findSpan(u);
  SoX3DNurbsNet::Value value, du, dv;
  PRIVATE(this)->net.get(span, u, 0, 0.0, value, du, dv);
  if (SoX3DEvents::canSend(&this->value_changed)) this->value_changed = SbVec3f(value.get() + PRIVATE(this)->offset);
}

// Doc in parent
void
SoX3DNurbsPositionInterpolator::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

// Doc in parent
void
SoX3DNurbsPositionInterpolator::notify(SoNotList * list)
{
  const SoField * field = list->getLastField();
  if (PRIVATE(this) && field != &this->set_fraction && field != &this->value_changed) PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
