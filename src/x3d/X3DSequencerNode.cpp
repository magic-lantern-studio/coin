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
  \class SoX3DSequencerNode SoX3DSequencerNode.h Inventor/X3Dnodes/SoX3DSequencerNode.h
  \brief The SoX3DSequencerNode class is the base class for X3D sequencers.

  \ingroup coin_X3Dnodes

  Sends one of its key values at a time, without values between them. See ISO/IEC
  19775-1, 30.2.4 and 30.3.1.
*/

/*!
  \var SoSFNode SoX3DSequencerNode::metadata
  Information about the node.
*/

/*!
  \var SoMFFloat SoX3DSequencerNode::key
  The fractions where the key values start, in non-decreasing order.
*/

/*!
  \var SoSFBool SoX3DSequencerNode::next
  Event which sends the next key value if it is \c TRUE. The first one is after
  the last.
*/

/*!
  \var SoSFBool SoX3DSequencerNode::previous
  Event which sends the previous key value if it is \c TRUE. The last one is
  before the first.
*/

/*!
  \var SoSFFloat SoX3DSequencerNode::set_fraction
  Event which sends the key value for a fraction, unless that was the last one
  to be sent.
*/

#include <Inventor/X3Dnodes/SoX3DSequencerNode.h>

#include <algorithm>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DSequencerNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSequencerNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DSequencerNode);
}

/*!
  Constructor.
*/
SoX3DSequencerNode::SoX3DSequencerNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSequencerNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DSequencerNode();

  this->current = -1;
  this->inputs[0] = new SoX3DEventInput(&this->set_fraction, SoX3DSequencerNode::fractionCB, this);
  this->inputs[1] = new SoX3DEventInput(&this->next, SoX3DSequencerNode::nextCB, this);
  this->inputs[2] = new SoX3DEventInput(&this->previous, SoX3DSequencerNode::previousCB, this);
}

/*!
  Destructor.
*/
SoX3DSequencerNode::~SoX3DSequencerNode()
{
  for (int i = 0; i < 3; i++) delete this->inputs[i];
}

/*!
  \fn int SoX3DSequencerNode::getNumValues(void) const
  Implemented in subclasses to return the number of key values.
*/

/*!
  \fn void SoX3DSequencerNode::sendValue(const int index)
  Implemented in subclasses to set \a value_changed to a key value.
*/

// Doc in parent
void
SoX3DSequencerNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  for (int i = 0; i < 3; i++) this->inputs[i]->detach();
  inherited::copyContents(from, copyconnections);
  for (int i = 0; i < 3; i++) this->inputs[i]->attach();
}

void
SoX3DSequencerNode::send(const int index)
{
  // There is only one output, value_changed.
  if (!SoX3DEvents::canSend(this)) return;
  this->current = index;
  this->sendValue(index);
}

void
SoX3DSequencerNode::fractionCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DSequencerNode * thisp = static_cast<SoX3DSequencerNode *>(closure);
  const int num = SbMin(thisp->key.getNum(), thisp->getNumValues());
  if (num == 0) return;
  const float * keys = thisp->key.getValues(0);
  const int next = int(std::upper_bound(keys, keys + num, thisp->set_fraction.getValue()) - keys);
  const int index = SbMax(next - 1, 0);
  if (index != thisp->current) thisp->send(index);
}

void
SoX3DSequencerNode::nextCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DSequencerNode * thisp = static_cast<SoX3DSequencerNode *>(closure);
  const int num = thisp->getNumValues();
  if (thisp->next.getValue() && num > 0) thisp->send(thisp->current + 1 < num ? thisp->current + 1 : 0);
}

void
SoX3DSequencerNode::previousCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DSequencerNode * thisp = static_cast<SoX3DSequencerNode *>(closure);
  const int num = thisp->getNumValues();
  if (thisp->previous.getValue() && num > 0) {
    thisp->send(thisp->current > 0 ? SbMin(thisp->current, num) - 1 : num - 1);
  }
}

#endif // HAVE_X3D
