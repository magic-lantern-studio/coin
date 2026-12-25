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
  \class SoX3DFollowerNode SoX3DFollowerNode.h Inventor/X3Dnodes/SoX3DFollowerNode.h
  \brief The SoX3DFollowerNode class is the base class for X3D nodes whose value follows another one.

  \ingroup coin_X3Dnodes

  When it gets a new destination, its value moves there smoothly. The time is that of the
  global field "realTime", see SoDB::getGlobalField(). See ISO/IEC 19775-1, 39.3.3.

  Subclasses have the fields \a set_destination, \a set_value, \a value_changed, \a
  initialDestination and \a initialValue. The initial values are used at the first change of
  the time, or the first event if that is before. For fields with several values, the number of
  these should always be the same. If there are more or less than before, the value jumps to the
  new destination.
*/

/*!
  \var SoSFNode SoX3DFollowerNode::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DFollowerNode::isActive
  Whether the value is moving. This is sent when it changes.
*/

#include <Inventor/X3Dnodes/SoX3DFollowerNode.h>

#include <Inventor/SoDB.h>

#include "coindefs.h"
#include "x3d/SoX3DFollowerP.h"
#include "x3d/SoX3DMacrosP.h"

SoX3DFollower::SoX3DFollower(SoX3DFollowerNode * node)
  : master(node), tick(tickCB, this)
{
  this->tick.setPriority(0);
}

// It is always attached, as a sensor can not be detached while the field is notifying it.
void
SoX3DFollower::attach(void)
{
  this->tick.attach(SoDB::getGlobalField("realTime"));
}

double
SoX3DFollower::getTime(void)
{
  const SoField * field = SoDB::getGlobalField("realTime");
  return field ? static_cast<const SoSFTime *>(field)->getValue().getValue() : 0.0;
}

void
SoX3DFollower::tickCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  static_cast<SoX3DFollower *>(closure)->update(getTime());
}

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_ABSTRACT_SOURCE(SoX3DFollowerNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DFollowerNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DFollowerNode);
}

/*!
  Constructor.
*/
SoX3DFollowerNode::SoX3DFollowerNode(void)
{
  PRIVATE(this) = NULL;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DFollowerNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DFollowerNode();
}

/*!
  Destructor.
*/
SoX3DFollowerNode::~SoX3DFollowerNode()
{
  delete PRIVATE(this);
}

/*!
  Subclasses call this in the constructor with what computes the values, and with \c NULL
  in the destructor, as it uses their fields.
*/
void
SoX3DFollowerNode::setFollower(SoX3DFollower * follower)
{
  delete PRIVATE(this);
  PRIVATE(this) = follower;
  if (follower) follower->attach();
}

// Doc in parent
void
SoX3DFollowerNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  // The copy starts with its initial values.
  if (PRIVATE(this)) PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  this->isActive = FALSE;
  if (PRIVATE(this)) PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
