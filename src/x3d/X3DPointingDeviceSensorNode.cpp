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
  \class SoX3DPointingDeviceSensorNode SoX3DPointingDeviceSensorNode.h Inventor/X3Dnodes/SoX3DPointingDeviceSensorNode.h
  \brief The SoX3DPointingDeviceSensorNode class is the base class for X3D sensors for the mouse.

  \ingroup coin_X3Dnodes

  A sensor is for the geometry in the group it is in, also in groups in that. It
  needs an SoX3DScene, which gets the events from an SoHandleEventAction.

  If there are such sensors in several of the groups the geometry is in, only the
  innermost group with an enabled one is used. All of the enabled sensors in that
  group are. See ISO/IEC 19775-1, 20.2 and 20.3.2.
*/

/*!
  \var SoSFNode SoX3DPointingDeviceSensorNode::metadata
  Information about the node.
*/

/*!
  \var SoSFString SoX3DPointingDeviceSensorNode::description
  A text for the user.
*/

/*!
  \var SoSFBool SoX3DPointingDeviceSensorNode::enabled
  Whether the sensor sends events. Default value is \c TRUE.
*/

/*!
  \var SoSFBool SoX3DPointingDeviceSensorNode::isActive
  Event for when the sensor is activated and deactivated.
*/

/*!
  \var SoSFBool SoX3DPointingDeviceSensorNode::isOver
  Event for when the pointer moves on or off the geometry.
*/

#include <Inventor/X3Dnodes/SoX3DPointingDeviceSensorNode.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DPointingDeviceSensorNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DPointingDeviceSensorNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DPointingDeviceSensorNode);
}

/*!
  Constructor.
*/
SoX3DPointingDeviceSensorNode::SoX3DPointingDeviceSensorNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DPointingDeviceSensorNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DSensorNode();
  SO_X3D_ADD_FIELDS_X3DPointingDeviceSensorNode();
  this->enabledinput = new SoX3DEventInput(&this->enabled, SoX3DPointingDeviceSensorNode::enabledCB, this);
}

/*!
  Destructor.
*/
SoX3DPointingDeviceSensorNode::~SoX3DPointingDeviceSensorNode()
{
  delete this->enabledinput;
}

/*!
  Called when the button is pressed over the geometry. The \a point of the
  geometry and the \a ray from the viewer are in the coordinate system of the
  sensor. The default method sets \a isActive.
*/
void
SoX3DPointingDeviceSensorNode::activate(const SbVec3f & COIN_UNUSED_ARG(point), const SbLine & COIN_UNUSED_ARG(ray))
{
  this->isActive = TRUE;
}

/*!
  Called when the pointer moves while the sensor is active. The \a ray is in the
  coordinate system the sensor had when it was activated. The default method does
  nothing.
*/
void
SoX3DPointingDeviceSensorNode::drag(const SbLine & COIN_UNUSED_ARG(ray))
{
}

/*!
  Called when the button is released, or the sensor is disabled, while it is
  active. The default method sets \a isActive.
*/
void
SoX3DPointingDeviceSensorNode::deactivate(void)
{
  this->isActive = FALSE;
}

/*!
  Called when the pointer moves on or off the geometry. While another sensor is
  active, it is not called. The default method sets \a isOver.
*/
void
SoX3DPointingDeviceSensorNode::setOver(const SbBool over)
{
  this->isOver = over;
}

/*!
  Called for each movement of the pointer over the geometry. The default method
  does nothing.
*/
void
SoX3DPointingDeviceSensorNode::point(const SoPickedPoint * COIN_UNUSED_ARG(picked), const SbMatrix & COIN_UNUSED_ARG(localtoworld))
{
}

// Doc in parent
void
SoX3DPointingDeviceSensorNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  this->enabledinput->detach();
  inherited::copyContents(from, copyconnections);
  this->isActive = FALSE;
  this->isOver = FALSE;
  this->enabledinput->attach();
}

void
SoX3DPointingDeviceSensorNode::enabledCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DPointingDeviceSensorNode * thisp = static_cast<SoX3DPointingDeviceSensorNode *>(closure);
  if (thisp->enabled.getValue()) return;
  if (thisp->isActive.getValue()) thisp->deactivate();
  if (thisp->isOver.getValue()) thisp->setOver(FALSE);
}

#endif // HAVE_X3D
