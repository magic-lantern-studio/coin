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
  \class SoX3DNurbsSurfaceInterpolator SoX3DNurbsSurfaceInterpolator.h Inventor/X3Dnodes/SoX3DNurbsSurfaceInterpolator.h
  \brief The SoX3DNurbsSurfaceInterpolator class is the X3D NurbsSurfaceInterpolator node.

  \ingroup coin_X3Dnodes

  It moves on a NURBS surface. See ISO/IEC 19775-1, 27.4.10, and SoX3DNurbsPatchSurface.
*/

/*!
  \var SoSFNode SoX3DNurbsSurfaceInterpolator::metadata
  Information about the node.
*/

/*!
  \var SoSFNode SoX3DNurbsSurfaceInterpolator::controlPoint
  The control points, first those along u with the lowest v. Any coordinate node can be used.
*/

/*!
  \var SoSFInt32 SoX3DNurbsSurfaceInterpolator::uDimension
  The number of control points along u.
*/

/*!
  \var SoMFDouble SoX3DNurbsSurfaceInterpolator::uKnot
  The knots, in ascending order. There is one for each control point, and as many more as the order. If the number is not right, a uniform vector is used.
*/

/*!
  \var SoSFInt32 SoX3DNurbsSurfaceInterpolator::uOrder
  The degree plus one. It can be from 2 to 32.
*/

/*!
  \var SoSFInt32 SoX3DNurbsSurfaceInterpolator::vDimension
  See \a uDimension.
*/

/*!
  \var SoMFDouble SoX3DNurbsSurfaceInterpolator::vKnot
  See \a uKnot.
*/

/*!
  \var SoSFInt32 SoX3DNurbsSurfaceInterpolator::vOrder
  See \a uOrder.
*/

/*!
  \var SoMFDouble SoX3DNurbsSurfaceInterpolator::weight
  The weight of each control point. If there are not enough, all of them are one.
*/

/*!
  \var SoSFVec2f SoX3DNurbsSurfaceInterpolator::set_fraction
  Event with the parameters u and v. They are compared to the knots. Values outside of their range are for the borders.
*/

/*!
  \var SoSFVec3f SoX3DNurbsSurfaceInterpolator::position_changed
  Event sent with the position.
*/

/*!
  \var SoSFVec3f SoX3DNurbsSurfaceInterpolator::normal_changed
  Event sent with the normal, which is on the front of the surface.
*/

#include <Inventor/X3Dnodes/SoX3DNurbsSurfaceInterpolator.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DNurbsP.h"

class SoX3DNurbsSurfaceInterpolatorP : public SoX3DEventInput {
public:
  SoX3DNurbsSurfaceInterpolatorP(SoField * input, SoSensorCB * callback, void * closure)
    : SoX3DEventInput(input, callback, closure), offset(0.0, 0.0, 0.0), valid(FALSE), usable(FALSE) { }

  SoX3DNurbsNet net;
  SbVec3d offset;
  SbBool valid;
  SbBool usable;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DNurbsSurfaceInterpolator);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNurbsSurfaceInterpolator::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DNurbsSurfaceInterpolator);
}

/*!
  Constructor.
*/
SoX3DNurbsSurfaceInterpolator::SoX3DNurbsSurfaceInterpolator(void)
{
  PRIVATE(this) = NULL;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNurbsSurfaceInterpolator);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_NurbsSurfaceInterpolator();
  PRIVATE(this) = new SoX3DNurbsSurfaceInterpolatorP(&this->set_fraction, [](void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    static_cast<SoX3DNurbsSurfaceInterpolator *>(closure)->interpolate();
  }, this);
}

/*!
  Destructor.
*/
SoX3DNurbsSurfaceInterpolator::~SoX3DNurbsSurfaceInterpolator()
{
  delete PRIVATE(this);
}

// Sends the events for set_fraction.
void
SoX3DNurbsSurfaceInterpolator::interpolate(void)
{
  if (!PRIVATE(this)->valid) {
    PRIVATE(this)->valid = TRUE;
    SoX3DNurbsNet::Values values;
    SoX3DNurbsNet::getPoints(this->controlPoint.getValue(), values, PRIVATE(this)->offset);
    const std::vector<double> weights(this->weight.getValues(0), this->weight.getValues(0) + this->weight.getNum());
    PRIVATE(this)->usable = PRIVATE(this)->net.setSurface("SoX3DNurbsSurfaceInterpolator", values, weights, this->uDimension.getValue(), this->vDimension.getValue(),
                                                         this->uOrder.getValue(), this->vOrder.getValue(), this->uKnot, this->vKnot, FALSE, FALSE);
  }
  if (!PRIVATE(this)->usable) return;
  double parameters[2];
  int spans[2];
  for (int i = 0; i < 2; i++) {
    const SoX3DNurbsBasis & basis = PRIVATE(this)->net.getBasis(i);
    const float fraction = this->set_fraction.getValue()[i];
    parameters[i] = fraction >= basis.getFirst() ? SbMin(double(fraction), basis.getLast()) : basis.getFirst();
    spans[i] = basis.findSpan(parameters[i]);
  }
  SoX3DNurbsNet::Value value, du, dv;
  PRIVATE(this)->net.get(spans[0], parameters[0], spans[1], parameters[1], value, du, dv);
  const SbVec3d normal = PRIVATE(this)->net.getNormal(spans[0], parameters[0], spans[1], parameters[1], du.get(), dv.get());
  if (SoX3DEvents::canSend(&this->position_changed)) this->position_changed = SbVec3f(value.get() + PRIVATE(this)->offset);
  if (SoX3DEvents::canSend(&this->normal_changed)) this->normal_changed = SbVec3f(normal);
}

// Doc in parent
void
SoX3DNurbsSurfaceInterpolator::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

// Doc in parent
void
SoX3DNurbsSurfaceInterpolator::notify(SoNotList * list)
{
  const SoField * field = list->getLastField();
  if (PRIVATE(this) && field != &this->set_fraction && field != &this->position_changed && field != &this->normal_changed) PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
