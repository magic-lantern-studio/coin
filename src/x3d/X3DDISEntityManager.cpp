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
  \class SoX3DDISEntityManager SoX3DDISEntityManager.h Inventor/X3Dnodes/SoX3DDISEntityManager.h
  \brief The SoX3DDISEntityManager class is the X3D DISEntityManager node.

  \ingroup coin_X3Dnodes

  Makes an SoX3DEspduTransform node for each entity of a distributed simulation. See ISO/IEC 19775-1, 28.3.1.

  This is not done for entities which are already shown or sent by an SoX3DEspduTransform node which has another origin. As this
  finds the own entities, \a siteID and \a applicationID are not needed for it. There can be up to 10000 entities.

  Coin must be compiled with \c HAVE_X3D_DIS. Otherwise, nothing is received.
*/

/*!
  \var SoSFNode SoX3DDISEntityManager::metadata
  Information about the node.
*/

/*!
  \var SoMFNode SoX3DDISEntityManager::addedEntities
  Event with new SoX3DEspduTransform nodes. To show them, connect it to SoX3DGroupingNode::addChildren.
*/

/*!
  \var SoSFString SoX3DDISEntityManager::address
  The host name or IP address: a multicast group, the computer to send to, or "localhost" for programs on this computer. For
  others, the application must allow it, see SoX3DDB::setNetworkCallback().
*/

/*!
  \var SoSFInt32 SoX3DDISEntityManager::applicationID
  The number of this program. It is not used at present, see above.
*/

/*!
  \var SoMFNode SoX3DDISEntityManager::mapping
  SoX3DDISEntityTypeMapping nodes, which tell what is shown for each type of entity.
*/

/*!
  \var SoSFInt32 SoX3DDISEntityManager::port
  The UDP port. With 0, the default, nothing is received.
*/

/*!
  \var SoMFNode SoX3DDISEntityManager::removedEntities
  Event with nodes of entities which were removed, or have not sent anything for 12 seconds. Connect it to SoX3DGroupingNode::removeChildren.
*/

/*!
  \var SoSFInt32 SoX3DDISEntityManager::siteID
  The number of this site. It is not used at present, see above.
*/

#include <Inventor/X3Dnodes/SoX3DDISEntityManager.h>

#include <map>
#include <memory>
#include <vector>

#include <Inventor/SbTime.h>
#include <Inventor/SoDB.h>
#include <Inventor/X3Dnodes/SoX3DDISEntityTypeMapping.h>
#include <Inventor/X3Dnodes/SoX3DEspduTransform.h>
#include <Inventor/sensors/SoFieldSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DConnectionP.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DPduClientP.h"

class SoX3DDISEntityManagerP : public SoX3DConnection::Listener {
public:
  SoX3DDISEntityManagerP(SoX3DDISEntityManager * owner) : master(owner), tried(FALSE), ticksensor(tickCB, this) {
    this->ticksensor.setPriority(0); // events are processed immediately
    this->ticksensor.attach(SoDB::getGlobalField("realTime"));
  }
  ~SoX3DDISEntityManagerP() {
    SoX3DEvents::removeObject(this);
    this->close();
    for (const auto & entity : this->entities) entity.second.node->unref();
  }

  void receive(const SoX3DPdu & pdu, const SbBool rtp) override;
  void update(void);
  void open(std::vector<SoNode *> & removed);
  void close(void) {
    if (this->connection) this->connection->remove(this);
    this->connection.reset();
    this->messages.clear();
  }
  SoX3DEspduTransform * createEntity(const SoX3DPdu & pdu, const SbBool rtp) const;
  static void send(SoMFNode & field, const std::vector<SoNode *> & nodes);
  static void tickCB(void * closure, SoSensor * sensor);
  static void endCB(void * closure);

  enum { MAXENTITIES = 10000 };
  struct Entity {
    SoX3DEspduTransform * node; // with a reference
    double time;
  };
  struct Message {
    SoX3DPdu pdu;
    SbBool rtp;
  };

  SoX3DDISEntityManager * master;
  std::shared_ptr<SoX3DConnection> connection;
  SoX3DConnection::Address opened;
  SbBool tried;
  std::map<uint64_t, Entity> entities;
  std::map<uint64_t, Message> messages; // the last one for each entity
  SoFieldSensor ticksensor;
};

#define PRIVATE(obj) ((obj)->pimpl)
#define PUBLIC(obj) ((obj)->master)

void
SoX3DDISEntityManagerP::receive(const SoX3DPdu & pdu, const SbBool rtp)
{
  if (pdu.type != SoX3DPdu::ENTITY_STATE && pdu.type != SoX3DPdu::REMOVE_ENTITY) return;
  const uint64_t key = pdu.id.getKey();
  if (this->messages.size() >= size_t(MAXENTITIES) && !this->messages.count(key)) return;
  Message & message = this->messages[key];
  message.pdu = pdu;
  message.rtp = rtp;
}

void
SoX3DDISEntityManagerP::open(std::vector<SoNode *> & removed)
{
  SoX3DConnection::Address wanted;
  wanted.host = PUBLIC(this)->address.getValue().getString();
  wanted.port = PUBLIC(this)->port.getValue();
  if (this->tried && wanted == this->opened) return;
  this->close();
  this->tried = TRUE;
  this->opened = wanted;
  for (const auto & entity : this->entities) removed.push_back(entity.second.node);
  this->entities.clear();
  if (wanted.port == 0) return;
  this->connection = SoX3DConnection::open(wanted, FALSE);
  if (this->connection) this->connection->add(this);
}

SoX3DEspduTransform *
SoX3DDISEntityManagerP::createEntity(const SoX3DPdu & pdu, const SbBool rtp) const
{
  SoX3DEspduTransform * node = new SoX3DEspduTransform;
  node->ref();
  node->address = PUBLIC(this)->address.getValue();
  node->port = PUBLIC(this)->port.getValue();
  node->siteID = pdu.id.site;
  node->applicationID = pdu.id.application;
  node->entityID = pdu.id.entity;
  node->networkMode = "networkReader";
  node->manage(pdu, rtp);

  const SoX3DPdu::EntityType & t = pdu.entitytype;
  const int type[7] = { t.kind, t.domain, t.country, t.category, t.subcategory, t.specific, t.extra };
  const SoX3DDISEntityTypeMapping * best = NULL;
  int most = -1;
  const SoMFNode & mapping = PUBLIC(this)->mapping;
  for (int i = 0; i < mapping.getNum(); i++) {
    if (!mapping[i] || !mapping[i]->isOfType(SoX3DDISEntityTypeMapping::getClassTypeId())) continue;
    const SoX3DDISEntityTypeMapping * candidate = static_cast<const SoX3DDISEntityTypeMapping *>(mapping[i]);
    const int num = candidate->compare(type);
    if (num > most) {
      most = num;
      best = candidate;
    }
  }
  if (best) node->children = best->createModel();
  return node;
}

void
SoX3DDISEntityManagerP::send(SoMFNode & field, const std::vector<SoNode *> & nodes)
{
  if (nodes.empty() || !SoX3DEvents::canSend(&field)) return;
  const SbBool notifying = field.enableNotify(FALSE);
  field.setNum(0);
  field.enableNotify(notifying);
  field.setValues(0, int(nodes.size()), const_cast<const SoNode **>(nodes.data()));
}

void
SoX3DDISEntityManagerP::update(void)
{
  const double now = SoX3DPduClient::getNow();
  const SoX3DEvents::Scope scope((SbTime(now)));
  std::vector<SoNode *> added, removed; // with references
  this->open(removed);
  if (this->connection) this->connection->read(now);
  std::map<uint64_t, Message> received;
  received.swap(this->messages);
  for (const auto & message : received) {
    const SoX3DPdu & pdu = message.second.pdu;
    const auto it = this->entities.find(message.first);
    const SbBool gone = pdu.type == SoX3DPdu::REMOVE_ENTITY || pdu.deactivated;
    if (it != this->entities.end()) {
      if (!gone) it->second.time = now;
      else {
        removed.push_back(it->second.node);
        this->entities.erase(it);
      }
    }
    else if (!gone && this->entities.size() < size_t(MAXENTITIES) && !SoX3DEspduTransform::isKnown(pdu)) {
      Entity entity;
      entity.node = this->createEntity(pdu, message.second.rtp);
      entity.time = now;
      this->entities[message.first] = entity;
      entity.node->ref();
      added.push_back(entity.node);
    }
  }
  for (auto it = this->entities.begin(); it != this->entities.end();) {
    if (it->second.time > now) it->second.time = now; // the clock can be set back
    if (now - it->second.time <= SoX3DPduClient::getTimeout()) ++it;
    else {
      removed.push_back(it->second.node);
      it = this->entities.erase(it);
    }
  }
  // If the entity comes back, there is a new node for it.
  for (SoNode * node : removed) static_cast<SoX3DEspduTransform *>(node)->enabled = FALSE;
  send(PUBLIC(this)->removedEntities, removed);
  send(PUBLIC(this)->addedEntities, added);
  for (SoNode * node : removed) node->unref();
  for (SoNode * node : added) node->unref();
}

void
SoX3DDISEntityManagerP::tickCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DEvents::start(SbTime(SoX3DPduClient::getNow()));
  SoX3DEvents::callAtEnd(endCB, closure);
}

void
SoX3DDISEntityManagerP::endCB(void * closure)
{
  SoX3DDISEntityManagerP * thisp = static_cast<SoX3DDISEntityManagerP *>(closure);
  // A script can remove the last reference.
  SoX3DEvents::keep(PUBLIC(thisp));
  thisp->update();
}

SO_NODE_SOURCE(SoX3DDISEntityManager);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DDISEntityManager::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DDISEntityManager);
}

/*!
  Constructor.
*/
SoX3DDISEntityManager::SoX3DDISEntityManager(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DDISEntityManager);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_DISEntityManager();
  PRIVATE(this) = new SoX3DDISEntityManagerP(this);
}

/*!
  Destructor.
*/
SoX3DDISEntityManager::~SoX3DDISEntityManager()
{
  delete PRIVATE(this);
}

#undef PRIVATE
#undef PUBLIC

#endif // HAVE_X3D
