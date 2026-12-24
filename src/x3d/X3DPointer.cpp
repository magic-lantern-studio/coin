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

#include "x3d/SoX3DPointerP.h"

#include <Inventor/SbLine.h>
#include <Inventor/SbName.h>
#include <Inventor/SbViewVolume.h>
#include <Inventor/SoFullPath.h>
#include <Inventor/SoPickedPoint.h>
#include <Inventor/X3Dnodes/SoX3DAnchor.h>
#include <Inventor/X3Dnodes/SoX3DInline.h>
#include <Inventor/X3Dnodes/SoX3DPointingDeviceSensorNode.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/X3Dnodes/SoX3DViewpointNode.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoHandleEventAction.h>
#include <Inventor/elements/SoViewVolumeElement.h>
#include <Inventor/events/SoLocation2Event.h>
#include <Inventor/events/SoMouseButtonEvent.h>
#include <Inventor/misc/SoChildList.h>

#include "x3d/SoX3DEventsP.h"

typedef SoX3DPointingDeviceSensorNode Sensor;

static Sensor *
get_sensor(SoNode * node)
{
  return node->isOfType(Sensor::getClassTypeId()) ? static_cast<Sensor *>(node) : NULL;
}

static SbLine
to_local(const SbLine & ray, const SbMatrix & matrix)
{
  const SbMatrix inverse = matrix.inverse();
  SbVec3f a, b;
  inverse.multVecMatrix(ray.getPosition(), a);
  inverse.multVecMatrix(ray.getPosition() + ray.getDirection(), b);
  return SbLine(a, b);
}

SoX3DPointer::~SoX3DPointer()
{
  assign(this->over, Targets());
  assign(this->active, Targets());
}

void
SoX3DPointer::assign(Targets & targets, const Targets & source)
{
  const Targets old = targets;
  targets = source;
  for (size_t i = 0; i < targets.size(); i++) targets[i].node->ref();
  for (size_t i = 0; i < old.size(); i++) old[i].node->unref();
}

const SoX3DPointer::Target *
SoX3DPointer::find(const Targets & targets, const SoNode * node)
{
  for (size_t i = 0; i < targets.size(); i++) {
    if (targets[i].node == node) return &targets[i];
  }
  return NULL;
}

// Finds the innermost group with sensors around what is picked.
void
SoX3DPointer::find(SoHandleEventAction * action, SoX3DScene * scene, Targets & targets)
{
  const SoPickedPoint * picked = action->getPickedPoint();
  if (!picked) return;
  const SoFullPath * path = static_cast<const SoFullPath *>(picked->getPath());
  int first = 0;
  while (first < path->getLength() && path->getNode(first) != scene) first++;
  for (int i = first + 1; i < path->getLength(); i++) {
    if (path->getNode(i)->isOfType(SoX3DScene::getClassTypeId())) return; // that one has its own
  }

  for (int i = path->getLength() - 1; i >= first && targets.empty(); i--) {
    SoNode * node = path->getNode(i);
    // The names for an anchor are those of the file it is in.
    SoX3DScene * names = scene;
    for (int j = first; j < i; j++) {
      if (!path->getNode(j)->isOfType(SoX3DInline::getClassTypeId())) continue;
      if (SoX3DScene * inner = static_cast<SoX3DInline *>(path->getNode(j))->getScene()) names = inner;
    }
    if (!node->isOfType(SoGroup::getClassTypeId())) continue;
    const SoChildList * children = node->getChildren();
    for (int j = 0; children && j < children->getLength(); j++) {
      Sensor * sensor = get_sensor((*children)[j]);
      if (!sensor || !sensor->enabled.getValue() || find(targets, sensor)) continue;
      // The matrix for the sensor includes what a transform node does.
      SoPath * sensorpath = path->copy(0, i + 1);
      sensorpath->ref();
      sensorpath->append(j);
      SoGetMatrixAction matrix(action->getViewportRegion());
      matrix.apply(sensorpath);
      sensorpath->unref();
      const Target target = { sensor, matrix.getMatrix(), NULL };
      targets.push_back(target);
    }
    if (node->isOfType(SoX3DAnchor::getClassTypeId()) &&
        static_cast<SoX3DAnchor *>(node)->getFirstURL().getLength() > 0) {
      const Target target = { node, SbMatrix::identity(), names };
      targets.push_back(target);
    }
  }
}

void
SoX3DPointer::move(const Targets & targets, const SoPickedPoint * picked)
{
  const Targets old = this->over;
  for (size_t i = 0; i < old.size(); i++) old[i].node->ref();
  assign(this->over, targets);
  for (size_t i = 0; i < old.size(); i++) {
    Sensor * sensor = get_sensor(old[i].node);
    if (sensor && sensor->isOver.getValue() && !find(targets, sensor)) sensor->setOver(FALSE);
    old[i].node->unref();
  }
  for (size_t i = 0; i < targets.size(); i++) {
    Sensor * sensor = get_sensor(targets[i].node);
    if (!sensor || !sensor->enabled.getValue()) continue;
    if (!sensor->isOver.getValue()) sensor->setOver(TRUE);
    sensor->point(picked, targets[i].matrix);
  }
}

void
SoX3DPointer::press(SoHandleEventAction * action, const SbLine & ray)
{
  const SoPickedPoint * picked = action->getPickedPoint();
  assign(this->active, this->over);
  this->pressed = !this->active.empty();
  for (size_t i = 0; i < this->active.size(); i++) {
    Sensor * sensor = get_sensor(this->active[i].node);
    if (!sensor) continue;
    SbVec3f point;
    this->active[i].matrix.inverse().multVecMatrix(picked->getPoint(), point);
    sensor->activate(point, to_local(ray, this->active[i].matrix));
  }
}

void
SoX3DPointer::release(void)
{
  this->pressed = FALSE;
  for (size_t i = 0; i < this->active.size(); i++) {
    // It is not active any more if it has been disabled.
    Sensor * sensor = get_sensor(this->active[i].node);
    if (sensor && sensor->isActive.getValue()) sensor->deactivate();
  }
}

SbBool
SoX3DPointer::handleEvent(SoHandleEventAction * action, SoX3DScene * scene)
{
  const SoEvent * event = action->getEvent();
  const SbBool press = SoMouseButtonEvent::isButtonPressEvent(event, SoMouseButtonEvent::BUTTON1);
  const SbBool release = SoMouseButtonEvent::isButtonReleaseEvent(event, SoMouseButtonEvent::BUTTON1);
  const SbBool motion = event->isOfType(SoLocation2Event::getClassTypeId());
  if (!press && !release && !motion) return FALSE;

  Targets targets;
  find(action, scene, targets);
  SbLine ray;
  SoViewVolumeElement::get(action->getState()).projectPointToLine(
    event->getNormalizedPosition(action->getViewportRegion()), ray);

  SoX3DAnchor * anchor = NULL;
  SoX3DScene * names = NULL;
  const SbBool wasactive = this->pressed;
  {
    const SoX3DEvents::Scope scope(event->getTime() == SbTime::zero() ? SbTime::getTimeOfDay() : event->getTime());
    if (this->pressed) {
      // Only those which are active can get events.
      Targets both;
      for (size_t i = 0; i < targets.size(); i++) {
        // One which has been disabled is not, also if it has been enabled again.
        const Sensor * sensor = get_sensor(targets[i].node);
        if (sensor && !sensor->isActive.getValue()) continue;
        if (find(this->active, targets[i].node)) both.push_back(targets[i]);
      }
      targets.swap(both);
    }
    if (motion || press) this->move(targets, action->getPickedPoint());
    if (motion && this->pressed) {
      for (size_t i = 0; i < this->active.size(); i++) {
        Sensor * sensor = get_sensor(this->active[i].node);
        if (sensor && sensor->isActive.getValue()) sensor->drag(to_local(ray, this->active[i].matrix));
      }
    }
    if (press && !this->pressed) this->press(action, ray);
    else if (release && this->pressed) {
      this->release();
      for (size_t i = 0; i < targets.size(); i++) {
        if (targets[i].node->isOfType(SoX3DAnchor::getClassTypeId())) {
          anchor = static_cast<SoX3DAnchor *>(targets[i].node);
          anchor->ref();
          names = targets[i].scope;
          names->ref();
        }
      }
    }
  }
  if (!this->pressed && wasactive) assign(this->active, Targets());

  if (anchor) {
    const SbString location = anchor->getFirstURL();
    SoNode * viewpoint = NULL;
    if (location[0] == '#') {
      viewpoint = names->getNamedNode(location.getSubString(1));
      if (viewpoint && !viewpoint->isOfType(SoX3DViewpointNode::getClassTypeId())) viewpoint = NULL;
    }
    if (viewpoint) static_cast<SoX3DViewpointNode *>(viewpoint)->set_bind = TRUE;
    else if (location.getLength() > 0) anchor->fetchURL(location);
    anchor->unref();
    names->unref();
  }
  return wasactive || this->pressed;
}

#endif // HAVE_X3D
