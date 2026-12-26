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
