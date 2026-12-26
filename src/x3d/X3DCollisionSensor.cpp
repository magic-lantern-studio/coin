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
  \class SoX3DCollisionSensor SoX3DCollisionSensor.h Inventor/X3Dnodes/SoX3DCollisionSensor.h
  \brief The SoX3DCollisionSensor class is the X3D CollisionSensor node.

  \ingroup coin_X3Dnodes

  Reports which objects of an SoX3DCollisionCollection touch each other. See ISO/IEC 19775-1, 37.4.5.

  This is done at the start of each frame, for the places of the objects after the previous one. The objects do not have to belong
  to an SoX3DRigidBody. Those which belong to the same body, or to bodies which are connected by a joint, are not reported.

  The nodes in \a contacts can be changed by a script, and sent to SoX3DRigidBodyCollection::set_contacts. In this case, the
  SoX3DCollisionCollection must not be in SoX3DRigidBodyCollection::collider too.

  Coin must be compiled with \c HAVE_X3D_PHYSICS. Otherwise, nothing is reported.
*/

/*!
  \var SoSFNode SoX3DCollisionSensor::metadata
  Information about the node.
*/

/*!
  \var SoSFNode SoX3DCollisionSensor::collider
  The SoX3DCollisionCollection node with the objects.
*/

/*!
  \var SoMFNode SoX3DCollisionSensor::contacts
  An SoX3DContact node for each place where two objects touch. It is sent in each frame in which there are any.
*/

/*!
  \var SoSFBool SoX3DCollisionSensor::enabled
  Whether the sensor is used.
*/

/*!
  \var SoMFNode SoX3DCollisionSensor::intersections
  The objects which touch others.
*/

/*!
  \var SoSFBool SoX3DCollisionSensor::isActive
  Whether there are contacts.
*/

#include <Inventor/X3Dnodes/SoX3DCollisionSensor.h>

#include <algorithm>
#include <vector>

#include <Inventor/SoDB.h>
#include <Inventor/X3Dnodes/SoX3DCollisionCollection.h>
#include <Inventor/X3Dnodes/SoX3DContact.h>
#include <Inventor/X3Dnodes/SoX3DNBodyCollidableNode.h>
#include <Inventor/X3Dnodes/SoX3DRigidBody.h>
#include <Inventor/fields/SoSFTime.h>
#include <Inventor/sensors/SoFieldSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DCollisionDetectorP.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DRigidBodiesP.h"

class SoX3DCollisionSensorP {
public:
  SoX3DCollisionSensorP(SoX3DCollisionSensor * node) : master(node), ticksensor(tickCB, this) {
    this->ticksensor.setPriority(0); // events are processed immediately
  }
  ~SoX3DCollisionSensorP() { this->clear(); }

  void update(void);
  void clear(void) {
    for (SoX3DContact * contact : this->unused) contact->unref();
    this->unused.clear();
  }

  static void tickCB(void * closure, SoSensor * sensor);

  SoX3DCollisionSensor * master;
  SoX3DCollisionDetector detector;
  std::vector<SoX3DContact *> unused; // those which were sent, with a reference
  SoFieldSensor ticksensor;
};

#define PRIVATE(obj) ((obj)->pimpl)
#define PUBLIC(obj) ((obj)->master)

void
SoX3DCollisionSensorP::update(void)
{
  SoNode * node = PUBLIC(this)->collider.getValue();
  SoX3DCollisionCollection * collection = NULL;
  if (PUBLIC(this)->enabled.getValue() && node && node->isOfType(SoX3DCollisionCollection::getClassTypeId())) {
    collection = static_cast<SoX3DCollisionCollection *>(node);
  }
  std::vector<SoX3DTouch> touches;
  std::vector<SoX3DRigidBody *> bodies;
  if (collection && collection->enabled.getValue()) {
    if (!SoX3DRigidBodies::isAvailable("SoX3DCollisionSensor")) return;
    this->detector.update(collection);
    SoX3DCollisionDetector::Pairs connected;
    SoX3DRigidBodies::findOwners(this->detector.items, bodies, connected);
    this->detector.find(touches, FALSE, connected);
  }
  if (touches.empty() && !PUBLIC(this)->isActive.getValue() && PUBLIC(this)->contacts.getNum() == 0) return;

  // Nodes which nobody has kept are used again.
  std::vector<SoX3DContact *> previous;
  previous.swap(this->unused);
  if (SoX3DEvents::canSend(&PUBLIC(this)->contacts)) {
    // This is only seen together with the new ones.
    const SbBool notifying = PUBLIC(this)->contacts.enableNotify(FALSE);
    PUBLIC(this)->contacts.setNum(0);
    PUBLIC(this)->contacts.enableNotify(notifying);

    std::vector<SoNode *> nodes, found;
    for (const SoX3DTouch & touch : touches) {
      SoX3DContact * contact = NULL;
      while (!contact && !previous.empty()) {
        contact = previous.back();
        previous.pop_back();
        if (contact->getRefCount() > 1) {
          contact->unref();
          contact = NULL;
        }
      }
      if (!contact) {
        contact = new SoX3DContact;
        contact->ref();
      }
      this->unused.push_back(contact);
      nodes.push_back(contact);
      SoX3DContactValues::set(contact, collection, touch, touch.bodies[0] < 0 ? NULL : bodies[touch.bodies[0]],
                              touch.bodies[1] < 0 ? NULL : bodies[touch.bodies[1]]);
      for (int i = 0; i < 2; i++) {
        if (std::find(found.begin(), found.end(), touch.nodes[i]) == found.end()) found.push_back(touch.nodes[i]);
      }
    }
    SoDB::startNotify();
    if (nodes.empty()) PUBLIC(this)->contacts.touch();
    else PUBLIC(this)->contacts.setValues(0, int(nodes.size()), const_cast<const SoNode **>(nodes.data()));
    const SoMFNode & sent = PUBLIC(this)->intersections;
    if ((sent.getNum() != int(found.size()) || !std::equal(found.begin(), found.end(), sent.getValues(0))) &&
        SoX3DEvents::canSend(&PUBLIC(this)->intersections)) {
      if (found.size() < size_t(sent.getNum())) PUBLIC(this)->intersections.setNum(int(found.size()));
      if (!found.empty()) PUBLIC(this)->intersections.setValues(0, int(found.size()), const_cast<const SoNode **>(found.data()));
    }
    SoDB::endNotify();
  }
  for (SoX3DContact * contact : previous) contact->unref();
  const SbBool active = !touches.empty();
  if (PUBLIC(this)->isActive.getValue() != active && SoX3DEvents::canSend(&PUBLIC(this)->isActive)) PUBLIC(this)->isActive = active;
}

void
SoX3DCollisionSensorP::tickCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DCollisionSensorP * thisp = static_cast<SoX3DCollisionSensorP *>(closure);
  SoX3DEvents::start(static_cast<SoSFTime *>(SoDB::getGlobalField("realTime"))->getValue());
  // A script can remove the last reference.
  SoX3DEvents::keep(PUBLIC(thisp));
  thisp->update();
}

SO_NODE_SOURCE(SoX3DCollisionSensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DCollisionSensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DCollisionSensor);
}

/*!
  Constructor.
*/
SoX3DCollisionSensor::SoX3DCollisionSensor(void)
{
  PRIVATE(this) = new SoX3DCollisionSensorP(this);
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DCollisionSensor);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DSensorNode();
  SO_X3D_ADD_FIELDS_CollisionSensor();
  PRIVATE(this)->ticksensor.attach(SoDB::getGlobalField("realTime"));
}

/*!
  Destructor.
*/
SoX3DCollisionSensor::~SoX3DCollisionSensor()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DCollisionSensor::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  // The copy has not reported anything yet.
  const SbBool notifying = this->enableNotify(FALSE);
  this->isActive = FALSE;
  this->contacts.setNum(0);
  this->intersections.setNum(0);
  this->enableNotify(notifying);
}

#undef PRIVATE
#undef PUBLIC

#endif // HAVE_X3D
