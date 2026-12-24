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
  \class SoX3DProximitySensor SoX3DProximitySensor.h Inventor/X3Dnodes/SoX3DProximitySensor.h
  \brief The SoX3DProximitySensor class is the X3D ProximitySensor node.

  \ingroup coin_X3Dnodes

  Sends events when the viewer enters, moves in and leaves a box. See ISO/IEC
  19775-1, 22.4.1, and SoX3DEnvironmentalSensorNode for when that is.
*/

/*!
  \var SoSFVec3f SoX3DProximitySensor::center
  The center of the box.
*/

/*!
  \var SoSFVec3f SoX3DProximitySensor::centerOfRotation_changed
  Event with the point the viewer is turned around. It is only sent if the bound
  SoX3DNavigationInfo has the type "LOOKAT".
*/

/*!
  \var SoSFRotation SoX3DProximitySensor::orientation_changed
  Event with the orientation of the viewer.
*/

/*!
  \var SoSFVec3f SoX3DProximitySensor::position_changed
  Event with the position of the viewer.
*/

#include <Inventor/X3Dnodes/SoX3DProximitySensor.h>

#include <cmath>

#include <Inventor/SbMatrix.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DViewP.h"

// Turning the viewer changes the position a bit, because of rounding.
static SbBool
is_moved(const SbVec3f & from, const SbVec3f & to)
{
  return (to - from).length() > 1e-5f * (1.0f + to.length());
}

SO_NODE_SOURCE(SoX3DProximitySensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DProximitySensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DProximitySensor);
}

/*!
  Constructor.
*/
SoX3DProximitySensor::SoX3DProximitySensor(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DProximitySensor);
  SO_X3D_ADD_FIELDS_ProximitySensor();
  this->current = 0;
}

/*!
  Destructor.
*/
SoX3DProximitySensor::~SoX3DProximitySensor()
{
}

SbBool
SoX3DProximitySensor::contains(const SbVec3f & point) const
{
  const SbVec3f & box = this->size.getValue();
  const SbVec3f offset = point - this->center.getValue();
  for (int i = 0; i < 3; i++) {
    if (!(box[i] > 0.0f) || !(std::fabs(offset[i]) <= box[i] / 2)) return FALSE;
  }
  return TRUE;
}

// The time when the viewer passed the side of the box, if it moved in a straight
// line since the last time.
SbTime
SoX3DProximitySensor::getTime(const SoX3DView & view, const SbMatrix & instance, const SbBool entering) const
{
  if (!view.hasprevious) return view.time;
  const SbMatrix inverse = instance.inverse();
  SbVec3f from, to;
  inverse.multVecMatrix(view.previousposition, from);
  view.cameratoscene.multVecMatrix(SbVec3f(0.0f, 0.0f, 0.0f), to);
  inverse.multVecMatrix(to, to);
  if (this->contains(from) == entering) return view.time; // the box has moved
  // The part of the way which is in the box.
  float first = 0.0f, last = 1.0f;
  for (int i = 0; i < 3; i++) {
    const float middle = this->center.getValue()[i], half = this->size.getValue()[i] / 2;
    const float move = to[i] - from[i];
    if (move == 0.0f) continue;
    const float a = (middle - half - from[i]) / move, b = (middle + half - from[i]) / move;
    first = SbMax(first, SbMin(a, b));
    last = SbMin(last, SbMax(a, b));
  }
  const double part = SbClamp(entering ? first : last, 0.0f, 1.0f);
  return view.previoustime + (view.time - view.previoustime) * part;
}

// Doc in parent
void
SoX3DProximitySensor::update(const SoX3DView & view, const SbMatrix * instances, const int numinstances)
{
  int found = -1;
  SbVec3f position;
  for (int i = 0; i < numinstances && found < 0 && this->enabled.getValue(); i++) {
    view.cameratoscene.multVecMatrix(SbVec3f(0.0f, 0.0f, 0.0f), position);
    instances[i].inverse().multVecMatrix(position, position);
    if (this->contains(position)) found = i;
  }
  const SbBool wasactive = this->isActive.getValue();
  const SbBool active = found >= 0;
  if (!active && !wasactive) return;
  if (active) this->current = found;
  const SbBool exists = this->current < numinstances;
  if (active != wasactive) {
    this->setActive(active, exists && this->enabled.getValue() ? this->getTime(view, instances[this->current], active) : view.time);
  }
  if (!exists || !this->enabled.getValue()) return;

  // Also sent when the viewer has left the box.
  const SbMatrix scenetolocal = instances[this->current].inverse();
  SbVec3f translation, scale;
  SbRotation rotation, scaleorientation;
  (view.cameratoscene * scenetolocal).getTransform(translation, rotation, scale, scaleorientation);
  const SbBool isnew = active && !wasactive;
  if (isnew || is_moved(this->position_changed.getValue(), translation)) this->position_changed = translation;
  if (isnew || !rotation.equals(this->orientation_changed.getValue(), 1e-6f)) this->orientation_changed = rotation;
  if (view.hascenter) {
    SbVec3f point;
    scenetolocal.multVecMatrix(view.center, point);
    if (isnew || is_moved(this->centerOfRotation_changed.getValue(), point)) this->centerOfRotation_changed = point;
  }
}

#endif // HAVE_X3D
