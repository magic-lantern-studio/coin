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
  \class SoX3DTransformSensor SoX3DTransformSensor.h Inventor/X3Dnodes/SoX3DTransformSensor.h
  \brief The SoX3DTransformSensor class is the X3D TransformSensor node.

  \ingroup coin_X3Dnodes

  It sends events when an object enters or leaves a box, or moves in it. This is when its
  bounding box touches the box of the sensor. The events have the position and orientation
  of the coordinate system of the object, with its own transformation if it is a
  Transform node. See ISO/IEC 19775-1, 22.4.2.

  The object has to be in the same SoX3DScene. If it is there several times, the first place
  is used.
*/

/*!
  \var SoSFVec3f SoX3DTransformSensor::center
  The center of the box.
*/

/*!
  \var SoSFRotation SoX3DTransformSensor::orientation_changed
  Event sent with the orientation of the object, in the coordinate system of the sensor.
*/

/*!
  \var SoSFVec3f SoX3DTransformSensor::position_changed
  Event sent with its position.
*/

/*!
  \var SoSFNode SoX3DTransformSensor::targetObject
  The object, which is a grouping node or a shape.
*/

#include <Inventor/X3Dnodes/SoX3DTransformSensor.h>

#include <cmath>
#include <vector>

#include <Inventor/SbBox3f.h>
#include <Inventor/SbMatrix.h>
#include <Inventor/SbXfBox3f.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DViewP.h"

class SoX3DTransformSensorP {
public:
  SoX3DTransformSensorP(void) : hastarget(FALSE), current(0) { matrix.makeIdentity(); }
  static SbBool getPart(const SbBox3f & from, const SbBox3f & to, const SbVec3f & center, const SbVec3f & size, float & first, float & last);

  SbBool hastarget;
  SbXfBox3f box;
  SbMatrix matrix;
  std::vector<SbBox3f> boxes; // of the object at the last update, for each instance of the sensor
  int current; // the instance the object is in
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DTransformSensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTransformSensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTransformSensor);
}

/*!
  Constructor.
*/
SoX3DTransformSensor::SoX3DTransformSensor(void)
{
  PRIVATE(this) = new SoX3DTransformSensorP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTransformSensor);
  SO_X3D_ADD_FIELDS_TransformSensor();
}

/*!
  Destructor.
*/
SoX3DTransformSensor::~SoX3DTransformSensor()
{
  delete PRIVATE(this);
}

/*!
  Called by the scene before update(), with the bounding box of the object and the matrix of
  its coordinate system, both in the scene. The box is \c NULL if there is no object.
*/
void
SoX3DTransformSensor::setTarget(const SbXfBox3f * box, const SbMatrix & matrix)
{
  PRIVATE(this)->hastarget = box != NULL;
  if (box) PRIVATE(this)->box = *box;
  PRIVATE(this)->matrix = matrix;
}

// The part of the time since the last update when the boxes touch, if the object has moved
// in a straight line. Returns FALSE if they do not.
SbBool
SoX3DTransformSensorP::getPart(const SbBox3f & from, const SbBox3f & to, const SbVec3f & center, const SbVec3f & size, float & first, float & last)
{
  first = 0.0f;
  last = 1.0f;
  for (int i = 0; i < 3; i++) {
    // Both of these must be positive.
    const float a[] = { center[i] + size[i] / 2 - from.getMin()[i], from.getMax()[i] - center[i] + size[i] / 2 };
    const float b[] = { center[i] + size[i] / 2 - to.getMin()[i], to.getMax()[i] - center[i] + size[i] / 2 };
    for (int j = 0; j < 2; j++) {
      if (a[j] < 0.0f && b[j] < 0.0f) return FALSE;
      if (a[j] < 0.0f) first = SbMax(first, a[j] / (a[j] - b[j]));
      if (b[j] < 0.0f) last = SbMin(last, a[j] / (a[j] - b[j]));
    }
  }
  return first <= last;
}

// Doc in parent
void
SoX3DTransformSensor::update(const SoX3DView & view, const SbMatrix * instances, const int numinstances)
{
  const SbVec3f & middle = this->center.getValue(), & extent = this->size.getValue();
  const SbBool possible = PRIVATE(this)->hastarget && this->enabled.getValue() && extent[0] > 0.0f && extent[1] > 0.0f && extent[2] > 0.0f;
  std::vector<SbBox3f> boxes;
  int found = -1;
  float first, last;
  for (int i = 0; i < numinstances && PRIVATE(this)->hastarget; i++) {
    SbXfBox3f local = PRIVATE(this)->box;
    local.transform(instances[i].inverse());
    boxes.push_back(local.project());
    if (possible && found < 0 && SoX3DTransformSensorP::getPart(boxes[i], boxes[i], middle, extent, first, last)) found = i;
  }
  std::vector<SbBox3f> & previous = PRIVATE(this)->boxes;
  const SbBool wasactive = this->isActive.getValue(), active = found >= 0;
  if (active) PRIVATE(this)->current = found;
  const size_t current = size_t(PRIVATE(this)->current);
  const SbBool exists = current < boxes.size();
  if (active != wasactive) {
    SbTime time = view.time;
    if (possible && exists && view.hasprevious && previous.size() == boxes.size() &&
        SoX3DTransformSensorP::getPart(previous[current], boxes[current], middle, extent, first, last)) {
      time = view.previoustime + (view.time - view.previoustime) * double(active ? first : last);
    }
    this->setActive(active, time);
  }
  // It is sent when the object has left the box also.
  if ((active || wasactive) && possible && exists) {
    SbVec3f translation, scale;
    SbRotation rotation, scaleorientation;
    (PRIVATE(this)->matrix * instances[current].inverse()).getTransform(translation, rotation, scale, scaleorientation);
    const SbBool isnew = active && !wasactive;
    const float distance = (this->position_changed.getValue() - translation).length();
    if (isnew || distance > 1e-6f * (1.0f + translation.length())) this->position_changed = translation;
    if (isnew || !rotation.equals(this->orientation_changed.getValue(), 1e-6f)) this->orientation_changed = rotation;
  }
  previous.swap(boxes);
}

#undef PRIVATE

#endif // HAVE_X3D
