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
  \class SoX3DRigidBodyCollection SoX3DRigidBodyCollection.h Inventor/X3Dnodes/SoX3DRigidBodyCollection.h
  \brief The SoX3DRigidBodyCollection class is the X3D RigidBodyCollection node.

  \ingroup coin_X3Dnodes

  Moves bodies according to the laws of physics. See ISO/IEC 19775-1, 37.4.11.

  The simulation uses the Open Dynamics Engine, and steps of 1/120 second. If there is more than a quarter of a second between two
  frames, the rest of the time is left out. The bodies are not drawn. To see them, put their SoX3DNBodyCollidableNode nodes in the
  scene, or connect the fields of the bodies to other nodes.

  Coin must be compiled with \c HAVE_X3D_PHYSICS. Otherwise, the bodies do not move.
*/

/*!
  \var SoSFNode SoX3DRigidBodyCollection::metadata
  Information about the node.
*/

/*!
  \var SoMFNode SoX3DRigidBodyCollection::set_contacts
  SoX3DContact nodes which are used in the next frame. If \a collider is set, contacts are found automatically, and this is not
  needed.
*/

/*!
  \var SoSFBool SoX3DRigidBodyCollection::autoDisable
  Whether the bodies rest when they are slower than the limits. A body whose own SoX3DRigidBody::autoDisable is set uses its own limits.
*/

/*!
  \var SoMFNode SoX3DRigidBodyCollection::bodies
  The SoX3DRigidBody nodes.
*/

/*!
  \var SoSFNode SoX3DRigidBodyCollection::collider
  The SoX3DCollisionCollection node with the objects which collide.
*/

/*!
  \var SoSFFloat SoX3DRigidBodyCollection::constantForceMix
  How soft joints and contacts are.
*/

/*!
  \var SoSFFloat SoX3DRigidBodyCollection::contactSurfaceThickness
  How far bodies can be inside of each other after a collision. A small value makes them rest more steadily.
*/

/*!
  \var SoSFFloat SoX3DRigidBodyCollection::disableAngularSpeed
  The limit for the angular speed, or 0 if there is none.
*/

/*!
  \var SoSFFloat SoX3DRigidBodyCollection::disableLinearSpeed
  The limit for the speed, or 0 if there is none.
*/

/*!
  \var SoSFFloat SoX3DRigidBodyCollection::disableTime
  How long a body must be slower than the limits.
*/

/*!
  \var SoSFBool SoX3DRigidBodyCollection::enabled
  Whether the bodies are moved.
*/

/*!
  \var SoSFFloat SoX3DRigidBodyCollection::errorCorrection
  How much of the errors of joints and contacts is corrected in one step, from 0 to 1.
*/

/*!
  \var SoSFVec3f SoX3DRigidBodyCollection::gravity
  The acceleration of all bodies.
*/

/*!
  \var SoSFInt32 SoX3DRigidBodyCollection::iterations
  The number of iterations for each step. More are slower and more exact. If there are only a few contacts and joints, or \a preferAccuracy
  is \c TRUE, the calculation is exact, and does not need any.
*/

/*!
  \var SoMFNode SoX3DRigidBodyCollection::joints
  The SoX3DRigidJointNode nodes which connect the bodies.
*/

/*!
  \var SoSFFloat SoX3DRigidBodyCollection::maxCorrectionSpeed
  The largest speed at which bodies which are inside of each other are moved apart, or -1. In this case, Coin uses a limit which
  prevents that they jump.
*/

/*!
  \var SoSFBool SoX3DRigidBodyCollection::preferAccuracy
  Whether a slower but more exact calculation is used. This is not done if there are very many contacts and joints.
*/

#include <Inventor/X3Dnodes/SoX3DRigidBodyCollection.h>

#include <vector>

#include <Inventor/SoDB.h>
#include <Inventor/fields/SoSFTime.h>
#include <Inventor/sensors/SoFieldSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DRigidBodiesP.h"

class SoX3DRigidBodyCollectionP {
public:
  SoX3DRigidBodyCollectionP(SoX3DRigidBodyCollection * node)
    : master(node), simulation(node), running(FALSE), last(0.0), ticksensor(tickCB, this), contactinput(&node->set_contacts,
                                                            contactsCB, this) {
    this->ticksensor.setPriority(0); // events are processed immediately
  }
  ~SoX3DRigidBodyCollectionP() {
    SoX3DEvents::removeObject(this);
    this->contactinput.detach();
    this->clearContacts();
  }

  void advance(void);
  void clearContacts(void) {
    for (SoNode * node : this->contacts) node->unref();
    this->contacts.clear();
  }

  static double getTime(void) { return static_cast<SoSFTime *>(SoDB::getGlobalField("realTime"))->getValue().getValue(); }
  static void tickCB(void * closure, SoSensor * sensor);
  static void endCB(void * closure);
  static void contactsCB(void * closure, SoSensor * sensor);

  SoX3DRigidBodyCollection * master;
  SoX3DRigidBodies simulation;
  SbBool running;
  double last;
  std::vector<SoNode *> contacts; // these have a reference
  SoFieldSensor ticksensor;
  SoX3DEventInput contactinput;
};

#define PRIVATE(obj) ((obj)->pimpl)
#define PUBLIC(obj) ((obj)->master)

void
SoX3DRigidBodyCollectionP::advance(void)
{
  if (!PUBLIC(this)->enabled.getValue()) {
    this->running = FALSE;
    this->clearContacts();
    return;
  }
  if (PUBLIC(this)->bodies.getNum() == 0 || !SoX3DRigidBodies::isAvailable("SoX3DRigidBodyCollection")) return;
  const double now = SoX3DRigidBodyCollectionP::getTime();
  const double time = this->running ? SbMax(now - this->last, 0.0) : 0.0;
  this->running = TRUE;
  this->last = now;
  if (this->simulation.advance(time, this->contacts)) this->clearContacts();
}

void
SoX3DRigidBodyCollectionP::tickCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  // Other changes at this time are done first, see ISO/IEC 19775-1, 37.2.2.1.
  SoX3DEvents::start(SbTime(getTime()));
  SoX3DEvents::callAtEnd(endCB, closure);
}

void
SoX3DRigidBodyCollectionP::endCB(void * closure)
{
  SoX3DRigidBodyCollectionP * thisp = static_cast<SoX3DRigidBodyCollectionP *>(closure);
  // A script can remove the last reference.
  SoX3DEvents::keep(PUBLIC(thisp));
  thisp->advance();
}

void
SoX3DRigidBodyCollectionP::contactsCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DRigidBodyCollectionP * thisp = static_cast<SoX3DRigidBodyCollectionP *>(closure);
  std::vector<SoNode *> previous;
  previous.swap(thisp->contacts);
  const SoMFNode & input = PUBLIC(thisp)->set_contacts;
  for (int i = 0; i < input.getNum(); i++) {
    if (!input[i]) continue;
    input[i]->ref();
    thisp->contacts.push_back(input[i]);
  }
  for (SoNode * node : previous) node->unref();
}

SO_NODE_SOURCE(SoX3DRigidBodyCollection);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DRigidBodyCollection::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DRigidBodyCollection);
}

/*!
  Constructor.
*/
SoX3DRigidBodyCollection::SoX3DRigidBodyCollection(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DRigidBodyCollection);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_RigidBodyCollection();
  PRIVATE(this) = new SoX3DRigidBodyCollectionP(this);
  PRIVATE(this)->ticksensor.attach(SoDB::getGlobalField("realTime"));
}

/*!
  Destructor.
*/
SoX3DRigidBodyCollection::~SoX3DRigidBodyCollection()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DRigidBodyCollection::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  // Copying the contacts is not an event.
  PRIVATE(this)->contactinput.detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->contactinput.attach();
}

#undef PRIVATE
#undef PUBLIC

#endif // HAVE_X3D
