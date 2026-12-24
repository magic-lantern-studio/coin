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
  \class SoX3DCylinderSensor SoX3DCylinderSensor.h Inventor/X3Dnodes/SoX3DCylinderSensor.h
  \brief The SoX3DCylinderSensor class is the X3D CylinderSensor node.

  \ingroup coin_X3Dnodes

  Rotates something around an axis, as if the pointer moves on a cylinder or a disk
  through the point where the drag starts. See ISO/IEC 19775-1, 20.4.1, and
  SoX3DPointingDeviceSensorNode for which geometry it is for.

  If the pointer is outside of the cylinder, the nearest point of it is used. The
  angle can become more than a full turn.
*/

/*!
  \var SoSFRotation SoX3DCylinderSensor::axisRotation
  The rotation from the Y axis to the one which is used.
*/

/*!
  \var SoSFFloat SoX3DCylinderSensor::diskAngle
  If the angle between the axis and the direction to the viewer is less than
  this when the drag starts, the pointer moves on a disk instead of a cylinder.
*/

/*!
  \var SoSFFloat SoX3DCylinderSensor::maxAngle
  The largest angle. Not used if it is less than \a minAngle.
*/

/*!
  \var SoSFFloat SoX3DCylinderSensor::minAngle
  The smallest angle.
*/

/*!
  \var SoSFFloat SoX3DCylinderSensor::offset
  The angle when the drag starts.
*/

/*!
  \var SoSFRotation SoX3DCylinderSensor::rotation_changed
  Event with the rotation.
*/

#include <Inventor/X3Dnodes/SoX3DCylinderSensor.h>

#include <cmath>

#include <Inventor/SbLine.h>

#include "coindefs.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DCylinderSensorP {
public:
  // The point on the cylinder or disk, before the axis is rotated.
  SbBool getPoint(const SbLine & ray, SbVec3f & point) const;

  SbRotation axis;
  SbVec3f start;
  SbBool disk;
  SbBool inside; // the far side of the cylinder is used
  float last;    // direction of the last point
  float angle;   // total since the start
  float value;   // the last angle which was sent
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DCylinderSensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DCylinderSensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DCylinderSensor);
}

/*!
  Constructor.
*/
SoX3DCylinderSensor::SoX3DCylinderSensor(void)
{
  PRIVATE(this) = new SoX3DCylinderSensorP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DCylinderSensor);
  SO_X3D_ADD_FIELDS_CylinderSensor();
}

/*!
  Destructor.
*/
SoX3DCylinderSensor::~SoX3DCylinderSensor()
{
  delete PRIVATE(this);
}

SbBool
SoX3DCylinderSensorP::getPoint(const SbLine & ray, SbVec3f & point) const
{
  SbVec3f origin, direction;
  const SbRotation inverse = this->axis.inverse();
  inverse.multVec(ray.getPosition(), origin);
  inverse.multVec(ray.getDirection(), direction);
  if (this->disk) {
    if (std::fabs(direction[1]) < 1e-5f) return FALSE;
    const float distance = (this->start[1] - origin[1]) / direction[1];
    point = origin + distance * direction;
    return distance >= 0.0f;
  }
  // The same as for a circle, seen along the axis.
  const float length = direction[0] * direction[0] + direction[2] * direction[2];
  if (length < 1e-10f) return FALSE;
  const float middle = -(origin[0] * direction[0] + origin[2] * direction[2]) / length;
  point = origin + middle * direction; // nearest to the axis
  const float radius = std::hypot(this->start[0], this->start[2]);
  const float square = radius * radius - point[0] * point[0] - point[2] * point[2];
  if (square >= 0.0f) point += (this->inside ? 1.0f : -1.0f) * std::sqrt(square / length) * direction;
  const float current = std::hypot(point[0], point[2]);
  if (!(current > 0.0f)) return FALSE;
  point[0] *= radius / current;
  point[2] *= radius / current;
  return TRUE;
}

// Doc in parent
void
SoX3DCylinderSensor::startDrag(const SbVec3f & point, const SbLine & ray)
{
  PRIVATE(this)->axis = this->axisRotation.getValue();
  const SbRotation inverse = PRIVATE(this)->axis.inverse();
  SbVec3f direction;
  inverse.multVec(point, PRIVATE(this)->start);
  inverse.multVec(ray.getDirection(), direction);
  const SbVec3f & start = PRIVATE(this)->start;
  PRIVATE(this)->disk = std::acos(SbMin(std::fabs(direction[1]), 1.0f)) < this->diskAngle.getValue();
  PRIVATE(this)->inside = direction[0] * start[0] + direction[2] * start[2] > 0.0f;
  PRIVATE(this)->last = std::atan2(start[0], start[2]);
  PRIVATE(this)->angle = 0.0f;
  PRIVATE(this)->value = this->offset.getValue();
}

// Doc in parent
SbBool
SoX3DCylinderSensor::moveDrag(const SbLine & ray)
{
  SbVec3f point;
  if (!PRIVATE(this)->getPoint(ray, point)) return FALSE;
  if (point[0] != 0.0f || point[2] != 0.0f) {
    // The shortest way from the last point, so that several turns are possible.
    const float current = std::atan2(point[0], point[2]);
    const float full = 2.0f * float(M_PI);
    PRIVATE(this)->angle += std::remainder(current - PRIVATE(this)->last, full);
    PRIVATE(this)->last = current;
  }
  float angle = this->offset.getValue() + PRIVATE(this)->angle;
  const float low = this->minAngle.getValue(), high = this->maxAngle.getValue();
  if (low <= high) angle = SbClamp(angle, low, high);
  PRIVATE(this)->value = angle;

  SbVec3f axis;
  PRIVATE(this)->axis.multVec(SbVec3f(0.0f, 1.0f, 0.0f), axis);
  PRIVATE(this)->axis.multVec(point, point);
  this->trackPoint_changed = point;
  this->rotation_changed.setValue(axis, angle);
  return TRUE;
}

// Doc in parent
void
SoX3DCylinderSensor::setOffset()
{
  this->offset = PRIVATE(this)->value;
}

#undef PRIVATE

#endif // HAVE_X3D
