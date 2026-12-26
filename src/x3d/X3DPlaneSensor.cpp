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
  \class SoX3DPlaneSensor SoX3DPlaneSensor.h Inventor/X3Dnodes/SoX3DPlaneSensor.h
  \brief The SoX3DPlaneSensor class is the X3D PlaneSensor node.

  \ingroup coin_X3Dnodes

  Moves something in a plane, through the point where the drag starts. See ISO/IEC
  19775-1, 20.4.2, and SoX3DPointingDeviceSensorNode for which geometry it is for.
*/

/*!
  \var SoSFRotation SoX3DPlaneSensor::axisRotation
  The rotation from the plane Z = 0 to the one which is used.
*/

/*!
  \var SoSFVec2f SoX3DPlaneSensor::maxPosition
  The largest X and Y in the rotated plane. Each is not used if it is less than
  the one in \a minPosition.
*/

/*!
  \var SoSFVec2f SoX3DPlaneSensor::minPosition
  The smallest X and Y in the rotated plane.
*/

/*!
  \var SoSFVec3f SoX3DPlaneSensor::offset
  The translation when the drag starts.
*/

/*!
  \var SoSFVec3f SoX3DPlaneSensor::translation_changed
  Event with the translation.
*/

#include <Inventor/X3Dnodes/SoX3DPlaneSensor.h>

#include <cmath>

#include <Inventor/SbLine.h>

#include "coindefs.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DPlaneSensorP {
public:
  SbRotation axis;
  SbVec3f start;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DPlaneSensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DPlaneSensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DPlaneSensor);
}

/*!
  Constructor.
*/
SoX3DPlaneSensor::SoX3DPlaneSensor(void)
{
  PRIVATE(this) = new SoX3DPlaneSensorP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DPlaneSensor);
  SO_X3D_ADD_FIELDS_PlaneSensor();
}

/*!
  Destructor.
*/
SoX3DPlaneSensor::~SoX3DPlaneSensor()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DPlaneSensor::startDrag(const SbVec3f & point, const SbLine & COIN_UNUSED_ARG(ray))
{
  PRIVATE(this)->axis = this->axisRotation.getValue();
  PRIVATE(this)->start = point;
}

// Doc in parent
SbBool
SoX3DPlaneSensor::moveDrag(const SbLine & ray)
{
  const SbRotation & axis = PRIVATE(this)->axis;
  const SbVec3f & start = PRIVATE(this)->start;
  SbVec3f normal;
  axis.multVec(SbVec3f(0.0f, 0.0f, 1.0f), normal);
  const float slope = ray.getDirection().dot(normal);
  if (std::fabs(slope) < 1e-5f) return FALSE; // along the plane
  const float distance = (start - ray.getPosition()).dot(normal) / slope;
  if (distance < 0.0f) return FALSE; // behind the viewer
  const SbVec3f track = ray.getPosition() + distance * ray.getDirection();

  SbVec3f translation;
  axis.inverse().multVec(this->offset.getValue() + (track - start), translation);
  const SbVec2f & low = this->minPosition.getValue();
  const SbVec2f & high = this->maxPosition.getValue();
  for (int i = 0; i < 2; i++) {
    if (low[i] <= high[i]) translation[i] = SbClamp(translation[i], low[i], high[i]);
  }
  axis.multVec(translation, translation);
  this->trackPoint_changed = track;
  this->translation_changed = translation;
  return TRUE;
}

// Doc in parent
void
SoX3DPlaneSensor::setOffset()
{
  this->offset = this->translation_changed.getValue();
}

#undef PRIVATE

#endif // HAVE_X3D
