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
  \class SoX3DGeoProximitySensor SoX3DGeoProximitySensor.h Inventor/X3Dnodes/SoX3DGeoProximitySensor.h
  \brief The SoX3DGeoProximitySensor class is the X3D GeoProximitySensor node.

  \ingroup coin_X3Dnodes

  Sends events when the viewer enters, moves in and leaves a box on the earth. See ISO/IEC
  19775-1, 25.3.8, and SoX3DEnvironmentalSensorNode for when that is.

  The sides of the box are to the east, up and to the south at its center. See SoX3DGeoCoordinate for the
  coordinates.
*/

/*!
  \var SoSFVec3d SoX3DGeoProximitySensor::center
  The center of the box.
*/

/*!
  \var SoSFVec3f SoX3DGeoProximitySensor::centerOfRotation_changed
  Event with the point the viewer is turned around. It is only sent if the bound
  SoX3DNavigationInfo has the type "LOOKAT".
*/

/*!
  \var SoSFVec3d SoX3DGeoProximitySensor::geoCenter
  The old name of \a center. It is used if that one is 0 0 0.
*/

/*!
  \var SoSFVec3d SoX3DGeoProximitySensor::geoCoord_changed
  Event with the geographic coordinates of the viewer.
*/

/*!
  \var SoSFNode SoX3DGeoProximitySensor::geoOrigin
  An SoX3DGeoOrigin node, or \c NULL. Deprecated, see SoX3DGeoOrigin.
*/

/*!
  \var SoMFString SoX3DGeoProximitySensor::geoSystem
  The spatial reference frame of the geographic coordinates. See SoX3DGeoCoordinate.
*/

/*!
  \var SoSFRotation SoX3DGeoProximitySensor::orientation_changed
  Event with the orientation of the viewer.
*/

/*!
  \var SoSFVec3f SoX3DGeoProximitySensor::position_changed
  Event with the position of the viewer in X3D coordinates. Without \a geoOrigin, those are too large for
  single precision, and the error is up to half a meter.
*/

#include <Inventor/X3Dnodes/SoX3DGeoProximitySensor.h>

#include <cmath>

#include <Inventor/SbMatrix.h>

#include "x3d/SoX3DGeoP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DProximityP.h"

SO_NODE_SOURCE(SoX3DGeoProximitySensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGeoProximitySensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DGeoProximitySensor);
}

/*!
  Constructor.
*/
SoX3DGeoProximitySensor::SoX3DGeoProximitySensor(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGeoProximitySensor);
  SO_X3D_ADD_FIELDS_GeoProximitySensor();
  this->current = 0;
  this->lastposition = this->lastcenter = SbVec3f(0.0f, 0.0f, 0.0f);
}

/*!
  Destructor.
*/
SoX3DGeoProximitySensor::~SoX3DGeoProximitySensor()
{
}

// Doc in parent
void
SoX3DGeoProximitySensor::update(const SoX3DView & view, const SbMatrix * instances, const int numinstances)
{
  const SbVec3f zero(0.0f, 0.0f, 0.0f);
  const SoX3DGeo geo(this->geoSystem, this->geoOrigin);
  const SbVec3d middle = this->center.getValue();
  const SbDPMatrix placement = geo.getPlacement(middle == SbVec3d(0.0, 0.0, 0.0) ? this->geoCenter.getValue() : middle);
  // This one is precise near the box, as the translations cancel each other.
  const auto getbox = [&](const int instance) { return SoX3DGeo::toFloat(placement * SoX3DGeo::toDouble(instances[instance])); };
  const SoX3DProximity box(zero, this->size.getValue());

  int found = -1;
  SbVec3f viewer, position;
  view.cameratoscene.multVecMatrix(zero, viewer);
  for (int i = 0; i < numinstances && found < 0 && this->enabled.getValue(); i++) {
    getbox(i).inverse().multVecMatrix(viewer, position);
    if (box.contains(position)) found = i;
  }
  const SbBool wasactive = this->isActive.getValue();
  const SbBool active = found >= 0;
  if (!active && !wasactive) return;
  if (active) this->current = found;
  const SbBool exists = this->current < numinstances;
  if (active != wasactive) {
    this->setActive(active, exists && this->enabled.getValue() ? box.getTime(view, getbox(this->current), active) : view.time);
  }
  if (!exists || !this->enabled.getValue()) return;

  // Also sent when the viewer has left the box.
  const SbMatrix boxmatrix = getbox(this->current).inverse();
  const SbDPMatrix scenetolocal = SoX3DGeo::toDouble(instances[this->current]).inverse();
  const auto tolocal = [&](const SbVec3f & point) {
    SbVec3d result;
    scenetolocal.multVecMatrix(SbVec3d(point[0], point[1], point[2]), result);
    return result;
  };
  const SbBool isnew = active && !wasactive;
  const auto ismoved = [&](SbVec3f & last, const SbVec3f & point) {
    SbVec3f now;
    boxmatrix.multVecMatrix(point, now);
    // Turning the viewer changes the position a bit, because of rounding.
    if (!isnew && !((now - last).length() > 1e-5f * (1.0f + viewer.length() + now.length()))) return FALSE;
    last = now;
    return TRUE;
  };
  if (ismoved(this->lastposition, viewer)) {
    const SbVec3d local = tolocal(viewer);
    this->position_changed = SbVec3f(local);
    this->geoCoord_changed = geo.fromLocal(local);
  }
  SbVec3f translation, scale;
  SbRotation rotation, scaleorientation;
  SoX3DGeo::toFloat(SoX3DGeo::toDouble(view.cameratoscene) * scenetolocal).getTransform(translation, rotation, scale, scaleorientation);
  if (isnew || !rotation.equals(this->orientation_changed.getValue(), 1e-6f)) this->orientation_changed = rotation;
  if (view.hascenter && ismoved(this->lastcenter, view.center)) this->centerOfRotation_changed = SbVec3f(tolocal(view.center));
}

#endif // HAVE_X3D
