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
  \class SoX3DEaseInEaseOut SoX3DEaseInEaseOut.h Inventor/X3Dnodes/SoX3DEaseInEaseOut.h
  \brief The SoX3DEaseInEaseOut class is the X3D EaseInEaseOut node.

  \ingroup coin_X3Dnodes

  It changes the fractions of a TimeSensor, so that interpolators start slowly after a
  key and stop slowly before the next one. See ISO/IEC 19775-1, 19.4.4.

  The standard has a formula for the part of the way from one key to the next. The event
  has the fraction which belongs to it, from the first key to the last, so that it can be
  used for interpolators with the same keys.
*/

/*!
  \var SoSFNode SoX3DEaseInEaseOut::metadata
  Information about the node.
*/

/*!
  \var SoMFVec2f SoX3DEaseInEaseOut::easeInEaseOut
  For each key, how much of the way before it is used to become slower, and how much of the
  way after it to become faster.
*/

/*!
  \var SoMFFloat SoX3DEaseInEaseOut::key
  The keys, in non-decreasing order.
*/

/*!
  \var SoSFFloat SoX3DEaseInEaseOut::modifiedFraction_changed
  Event sent with the changed fraction.
*/

/*!
  \var SoSFFloat SoX3DEaseInEaseOut::set_fraction
  Event with the fraction to change.
*/

#include <Inventor/X3Dnodes/SoX3DEaseInEaseOut.h>

#include <algorithm>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DEaseInEaseOut);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DEaseInEaseOut::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DEaseInEaseOut);
}

/*!
  Constructor.
*/
SoX3DEaseInEaseOut::SoX3DEaseInEaseOut(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DEaseInEaseOut);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_EaseInEaseOut();
  this->input = new SoX3DEventInput(&this->set_fraction, SoX3DEaseInEaseOut::fractionCB, this);
}

/*!
  Destructor.
*/
SoX3DEaseInEaseOut::~SoX3DEaseInEaseOut()
{
  delete this->input;
}

float
SoX3DEaseInEaseOut::modify(const float fraction) const
{
  const int num = SbMin(this->key.getNum(), this->easeInEaseOut.getNum());
  if (num < 2) return fraction;
  const float * keys = this->key.getValues(0);
  const int next = int(std::upper_bound(keys, keys + num, fraction) - keys);
  if (next == 0 || next == num) return fraction;

  const float start = keys[next - 1], length = keys[next] - start;
  const float u = (fraction - start) / length;
  float out = SbMax(this->easeInEaseOut[next - 1][1], 0.0f), in = SbMax(this->easeInEaseOut[next][0], 0.0f);
  const float sum = out + in;
  if (!(sum > 0.0f)) return fraction;
  if (sum > 1.0f) {
    out /= sum;
    in /= sum;
  }
  const float t = 1.0f / (2.0f - out - in);
  float result;
  if (u < out) result = t / out * u * u;
  else if (u < 1.0f - in || in == 0.0f) result = t * (2.0f * u - out);
  else result = 1.0f - t * (1.0f - u) * (1.0f - u) / in;
  return start + result * length;
}

void
SoX3DEaseInEaseOut::fractionCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DEaseInEaseOut * thisp = static_cast<SoX3DEaseInEaseOut *>(closure);
  // There is only one output, modifiedFraction_changed.
  if (SoX3DEvents::canSend(thisp)) thisp->modifiedFraction_changed = thisp->modify(thisp->set_fraction.getValue());
}

// Doc in parent
void
SoX3DEaseInEaseOut::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  this->input->detach();
  inherited::copyContents(from, copyconnections);
  this->input->attach();
}

#endif // HAVE_X3D
