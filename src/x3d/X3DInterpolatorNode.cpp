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
  \class SoX3DInterpolatorNode SoX3DInterpolatorNode.h Inventor/X3Dnodes/SoX3DInterpolatorNode.h
  \brief The SoX3DInterpolatorNode class is the base class for X3D interpolators.

  \ingroup coin_X3Dnodes

  Each time \a set_fraction receives an event, the interpolator sends its
  \a value_changed event. As in X3D, changing \a key or \a keyValue has no
  effect until the next \a set_fraction event.
*/

/*!
  \var SoSFNode SoX3DInterpolatorNode::metadata
  Information about the node.
*/

/*!
  \var SoSFFloat SoX3DInterpolatorNode::set_fraction
  Event which computes and sends a new value.
*/

/*!
  \var SoMFFloat SoX3DInterpolatorNode::key
  The fractions the key values belong to, in non-decreasing order.
*/

/*!
  \fn void SoX3DInterpolatorNode::interpolate(const float fraction)
  Implemented in subclasses to compute the value for \a fraction, and set
  \a value_changed to it.
*/

#include <Inventor/X3Dnodes/SoX3DInterpolatorNode.h>

#include <algorithm>

#include <Inventor/sensors/SoFieldSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DInterpolatorNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DInterpolatorNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DInterpolatorNode);
}

/*!
  Constructor.
*/
SoX3DInterpolatorNode::SoX3DInterpolatorNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DInterpolatorNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DInterpolatorNode();

  this->fractionsensor = new SoFieldSensor(SoX3DInterpolatorNode::setFractionCB, this);
  this->fractionsensor->setPriority(0); // process events immediately
  this->fractionsensor->attach(&this->set_fraction);
}

/*!
  Destructor.
*/
SoX3DInterpolatorNode::~SoX3DInterpolatorNode()
{
  delete this->fractionsensor;
}

/*!
  Finds the key values to interpolate between when there are \a numvalues of
  them. If the returned index is \e i, the result is value \e i when
  \a weight is 0, and otherwise that fraction of the way from value \e i to
  value \e i + 1. Returns -1 if there are no keys or no values.
*/
int
SoX3DInterpolatorNode::findInterval(const float fraction, const int numvalues, float & weight) const
{
  weight = 0.0f;
  const int num = SbMin(this->key.getNum(), numvalues);
  if (num == 0) return -1;

  const float * keys = this->key.getValues(0);
  const int next = int(std::upper_bound(keys, keys + num, fraction) - keys);
  if (next == 0) return 0;
  if (next < num) weight = (fraction - keys[next - 1]) / (keys[next] - keys[next - 1]);
  return next - 1;
}

// Doc in parent
void
SoX3DInterpolatorNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  // Copying set_fraction should not send an event.
  this->fractionsensor->detach();
  inherited::copyContents(from, copyconnections);
  this->fractionsensor->attach(&this->set_fraction);
}

void
SoX3DInterpolatorNode::setFractionCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DInterpolatorNode * thisp = static_cast<SoX3DInterpolatorNode *>(closure);
  // There is only one output, value_changed.
  if (SoX3DEvents::canSend(thisp)) thisp->interpolate(thisp->set_fraction.getValue());
}

#endif // HAVE_X3D
