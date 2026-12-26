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
#include "x3d/SoX3DProximityP.h"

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

// Doc in parent
void
SoX3DProximitySensor::update(const SoX3DView & view, const SbMatrix * instances, const int numinstances)
{
  const SoX3DProximity box(this->center.getValue(), this->size.getValue());
  int found = -1;
  SbVec3f position;
  for (int i = 0; i < numinstances && found < 0 && this->enabled.getValue(); i++) {
    view.cameratoscene.multVecMatrix(SbVec3f(0.0f, 0.0f, 0.0f), position);
    instances[i].inverse().multVecMatrix(position, position);
    if (box.contains(position)) found = i;
  }
  const SbBool wasactive = this->isActive.getValue();
  const SbBool active = found >= 0;
  if (!active && !wasactive) return;
  if (active) this->current = found;
  const SbBool exists = this->current < numinstances;
  if (active != wasactive) {
    this->setActive(active, exists && this->enabled.getValue() ? box.getTime(view, instances[this->current], active) : view.time);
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
