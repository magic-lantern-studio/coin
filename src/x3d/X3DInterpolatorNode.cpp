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
