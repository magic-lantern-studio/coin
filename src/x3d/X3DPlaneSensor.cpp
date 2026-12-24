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
