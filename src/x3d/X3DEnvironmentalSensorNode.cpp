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
  \class SoX3DEnvironmentalSensorNode SoX3DEnvironmentalSensorNode.h Inventor/X3Dnodes/SoX3DEnvironmentalSensorNode.h
  \brief The SoX3DEnvironmentalSensorNode class is the base class for X3D sensors for where the viewer is.

  \ingroup coin_X3Dnodes

  These are for a box in the scene, and are updated by the SoX3DScene they are in
  after it has been rendered. See ISO/IEC 19775-1, 22.3.1.
*/

/*!
  \var SoSFNode SoX3DEnvironmentalSensorNode::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DEnvironmentalSensorNode::enabled
  Whether the sensor sends events. Default value is \c TRUE.
*/

/*!
  \var SoSFTime SoX3DEnvironmentalSensorNode::enterTime
  Event with the time when \a isActive became \c TRUE.
*/

/*!
  \var SoSFTime SoX3DEnvironmentalSensorNode::exitTime
  Event with the time when \a isActive became \c FALSE.
*/

/*!
  \var SoSFBool SoX3DEnvironmentalSensorNode::isActive
  Event for when the sensor is activated and deactivated.
*/

/*!
  \var SoSFVec3f SoX3DEnvironmentalSensorNode::size
  The size of the box.
*/

#include <Inventor/X3Dnodes/SoX3DEnvironmentalSensorNode.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DEnvironmentalSensorNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DEnvironmentalSensorNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DEnvironmentalSensorNode);
}

/*!
  Constructor.
*/
SoX3DEnvironmentalSensorNode::SoX3DEnvironmentalSensorNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DEnvironmentalSensorNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DSensorNode();
  SO_X3D_ADD_FIELDS_X3DEnvironmentalSensorNode();
}

/*!
  Destructor.
*/
SoX3DEnvironmentalSensorNode::~SoX3DEnvironmentalSensorNode()
{
}

/*!
  \fn void SoX3DEnvironmentalSensorNode::update(const SoX3DView & view, const SbMatrix * instances, const int numinstances)
  Implemented in subclasses to send the events when something may have changed.
  The \a instances are the matrices to the scene for all places where the sensor is.
*/

/*!
  Sets \a isActive, and sends the time, if it has another value.
*/
void
SoX3DEnvironmentalSensorNode::setActive(const SbBool active, const SbTime & time)
{
  if (active == this->isActive.getValue()) return;
  this->isActive = active;
  (active ? this->enterTime : this->exitTime) = time;
}

// Doc in parent
void
SoX3DEnvironmentalSensorNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  this->isActive = FALSE;
}

#endif // HAVE_X3D
