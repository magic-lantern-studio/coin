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
  \class SoX3DSphereSensor SoX3DSphereSensor.h Inventor/X3Dnodes/SoX3DSphereSensor.h
  \brief The SoX3DSphereSensor class is the X3D SphereSensor node.

  \ingroup coin_X3Dnodes

  Rotates something around the origin, as if the pointer moves on a sphere through
  the point where the drag starts. See ISO/IEC 19775-1, 20.4.3, and
  SoX3DPointingDeviceSensorNode for which geometry it is for.

  If the pointer is outside of the sphere, the nearest point of it is used.
*/

/*!
  \var SoSFRotation SoX3DSphereSensor::offset
  The rotation when the drag starts.
*/

/*!
  \var SoSFRotation SoX3DSphereSensor::rotation_changed
  Event with the rotation.
*/

#include <Inventor/X3Dnodes/SoX3DSphereSensor.h>

#include <cmath>

#include <Inventor/SbLine.h>

#include "coindefs.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DSphereSensorP {
public:
  SbVec3f start;
  SbBool inside; // the far side of the sphere is used
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DSphereSensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSphereSensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSphereSensor);
}

/*!
  Constructor.
*/
SoX3DSphereSensor::SoX3DSphereSensor(void)
{
  PRIVATE(this) = new SoX3DSphereSensorP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSphereSensor);
  SO_X3D_ADD_FIELDS_SphereSensor();
}

/*!
  Destructor.
*/
SoX3DSphereSensor::~SoX3DSphereSensor()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DSphereSensor::startDrag(const SbVec3f & point, const SbLine & ray)
{
  PRIVATE(this)->start = point;
  // Whether the ray enters or leaves the sphere at the point.
  PRIVATE(this)->inside = ray.getDirection().dot(point) > 0.0f;
}

// Doc in parent
SbBool
SoX3DSphereSensor::moveDrag(const SbLine & ray)
{
  const float radius = PRIVATE(this)->start.length();
  if (!(radius > 0.0f)) return FALSE;
  const SbVec3f & origin = ray.getPosition();
  const SbVec3f & direction = ray.getDirection();
  const float middle = -origin.dot(direction);
  SbVec3f track = origin + middle * direction; // nearest to the center
  const float square = radius * radius - track.dot(track);
  if (square >= 0.0f) track += (PRIVATE(this)->inside ? 1.0f : -1.0f) * std::sqrt(square) * direction;
  if (!(track.length() > 0.0f)) return FALSE;
  track *= radius / track.length();

  this->trackPoint_changed = track;
  this->rotation_changed = this->offset.getValue() * SbRotation(PRIVATE(this)->start, track);
  return TRUE;
}

// Doc in parent
void
SoX3DSphereSensor::setOffset()
{
  this->offset = this->rotation_changed.getValue();
}

#undef PRIVATE

#endif // HAVE_X3D
