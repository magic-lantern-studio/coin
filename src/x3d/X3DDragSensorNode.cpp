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
  \class SoX3DDragSensorNode SoX3DDragSensorNode.h Inventor/X3Dnodes/SoX3DDragSensorNode.h
  \brief The SoX3DDragSensorNode class is the base class for X3D sensors for dragging.

  \ingroup coin_X3Dnodes

  See ISO/IEC 19775-1, 20.2.2 and 20.3.1.

  All events are in the coordinate system the sensor has when the button is
  pressed, without the \a axisRotation some of them have. Geometry which is moved
  by them then follows the pointer.
*/

/*!
  \var SoSFBool SoX3DDragSensorNode::autoOffset
  Whether \a offset is set when a drag ends, so that the next one continues from
  there. Default value is \c TRUE.
*/

/*!
  \var SoSFVec3f SoX3DDragSensorNode::trackPoint_changed
  Event with the point on the shape the pointer is moved on. It is not limited
  by other fields.
*/

#include <Inventor/X3Dnodes/SoX3DDragSensorNode.h>

#include <Inventor/SbLine.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DDragSensorNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DDragSensorNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DDragSensorNode);
}

/*!
  Constructor.
*/
SoX3DDragSensorNode::SoX3DDragSensorNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DDragSensorNode);
  SO_X3D_ADD_FIELDS_X3DDragSensorNode();
  this->moved = FALSE;
}

/*!
  Destructor.
*/
SoX3DDragSensorNode::~SoX3DDragSensorNode()
{
}

/*!
  \fn void SoX3DDragSensorNode::startDrag(const SbVec3f & point, const SbLine & ray)
  Implemented in subclasses to store what is needed for the drag.
*/

/*!
  \fn SbBool SoX3DDragSensorNode::moveDrag(const SbLine & ray)
  Implemented in subclasses to send the events for a movement. Returns \c FALSE if
  the pointer is where there is no value.
*/

/*!
  \fn void SoX3DDragSensorNode::setOffset(void)
  Implemented in subclasses to set \a offset to the last value which was sent.
*/

// Doc in parent
void
SoX3DDragSensorNode::activate(const SbVec3f & point, const SbLine & ray)
{
  inherited::activate(point, ray);
  this->moved = FALSE;
  this->startDrag(point, ray);
}

// Doc in parent
void
SoX3DDragSensorNode::drag(const SbLine & ray)
{
  if (this->moveDrag(ray)) this->moved = TRUE;
}

// Doc in parent
void
SoX3DDragSensorNode::deactivate()
{
  inherited::deactivate();
  if (this->autoOffset.getValue() && this->moved) this->setOffset();
  this->moved = FALSE;
}

#endif // HAVE_X3D
