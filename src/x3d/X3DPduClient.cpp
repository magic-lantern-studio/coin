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

#include "x3d/SoX3DPduClientP.h"

#include <cmath>

#include <Inventor/SoDB.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/nodes/SoNode.h>

#include "coindefs.h"

void
SoX3DPduClient::init(const SoField * reading, const SoField * writing, IntervalFunc * function)
{
  this->readinterval = reading;
  this->writeinterval = writing;
  this->getInterval = function;
  this->mode = NOTHING;
  this->tried = FALSE;
  this->lastread = this->lastwrite = this->lastheard = -HUGE_VAL;
  this->rtpheard = FALSE;
  this->ticksensor.setPriority(0); // events are processed immediately
  this->ticksensor.attach(SoDB::getGlobalField("realTime"));
}

SoX3DPduClient::~SoX3DPduClient()
{
  // Subclasses call close(), as it uses their functions.
  SoX3DEvents::removeObject(this);
}

double
SoX3DPduClient::getNow(void)
{
  return static_cast<SoSFTime *>(SoDB::getGlobalField("realTime"))->getValue().getValue();
}

void
SoX3DPduClient::receive(const SoX3DPdu & pdu, const SbBool rtp)
{
  if (!this->accepts(pdu)) return;
  if (pdu.type == SoX3DPdu::REMOVE_ENTITY) this->messages.erase(SoX3DPdu::ENTITY_STATE);
  if (pdu.type == SoX3DPdu::ENTITY_STATE) this->messages.erase(SoX3DPdu::REMOVE_ENTITY);
  Message & message = this->messages[pdu.type];
  message.pdu = pdu;
  message.time = SoX3DPduClient::getNow();
  this->rtpheard = rtp;
}

void
SoX3DPduClient::close(void)
{
  if (this->connection) {
    if (this->mode == WRITER) this->stop();
    this->connection->remove(this, this->openedid);
    this->connection.reset();
  }
  this->tried = FALSE;
  this->messages.clear();
}

void
SoX3DPduClient::write(SoX3DPdu & pdu)
{
  if (!this->connection || this->mode != WRITER) return;
  pdu.id = this->openedid;
  this->connection->write(pdu, this->rtpexpected.getValue());
}

void
SoX3DPduClient::updateMode(void)
{
  const SbString name = this->networkmode.getValue();
  if (this->mode != NOTHING && name == this->modename) return;
  this->close();
  this->modename = name;
  this->mode = STAND_ALONE;
  if (name == "networkReader") this->mode = READER;
  else if (name == "networkWriter") this->mode = WRITER;
  else if (name != "standAlone") {
    SoDebugError::postWarning("SoX3DPduClient", "networkMode \"%s\" is not \"standAlone\", \"networkReader\" or \"networkWriter\".",
                              name.getString());
  }
  set(this->isstandalone, this->mode == STAND_ALONE, TRUE);
  set(this->isreader, this->mode == READER, TRUE);
  set(this->iswriter, this->mode == WRITER, TRUE);
}

void
SoX3DPduClient::open(void)
{
  SoX3DConnection::Address wanted;
  wanted.host = this->address.getValue().getString();
  wanted.port = this->port.getValue();
  wanted.relayhost = this->relayhost.getValue().getString();
  wanted.relayport = this->relayport.getValue();
  const SoX3DPdu::Id id = this->getId();
  if (this->tried && wanted == this->opened && id.getKey() == this->openedid.getKey()) return;
  this->close();
  this->opened = wanted;
  this->openedid = id;
  this->tried = TRUE;
  this->connection = SoX3DConnection::open(wanted, this->mode == WRITER);
  if (!this->connection) return;
  if (this->mode == READER) this->connection->add(this, id);
  else {
    this->start();
    this->lastwrite = -HUGE_VAL;
  }
}

void
SoX3DPduClient::begin(const SoX3DPdu & pdu, const SbBool rtp)
{
  this->updateMode();
  this->open();
  this->receive(pdu, rtp);
  this->update(SoX3DPduClient::getNow());
}

void
SoX3DPduClient::update(const double now)
{
  this->updateMode();
  this->running = TRUE;
  if (!this->enabled.getValue()) {
    this->close();
    set(this->isactive, FALSE);
    return;
  }
  if (this->mode != STAND_ALONE) this->open();
  // The clock can be set back.
  if (this->lastread > now) this->lastread = now;
  if (this->lastwrite > now) this->lastwrite = now;
  if (this->lastheard > now) this->lastheard = now;

  if (this->mode == READER && this->connection) {
    this->connection->read(now);
    const double interval = this->getInterval(this->readinterval);
    if (interval > 0.0 && now - this->lastread >= interval - 1e-6 && !this->messages.empty()) {
      this->lastread = now;
      std::map<int, Message> received;
      received.swap(this->messages);
      SbBool gone = FALSE;
      double time = this->lastheard;
      SbBool event = FALSE;
      for (const auto & message : received) {
        // Messages about events set the same fields, which can only change once at a time.
        if (isEvent(message.first)) {
          if (event) {
            this->messages.insert(message);
            continue;
          }
          event = TRUE;
        }
        time = SbMax(time, message.second.time);
        if (message.second.pdu.type == SoX3DPdu::REMOVE_ENTITY || message.second.pdu.deactivated) gone = TRUE;
        this->apply(message.second.pdu, message.second.time);
      }
      this->lastheard = gone ? -HUGE_VAL : time;
      set(this->isrtpheard, this->rtpheard);
      set(this->timestamp, SbTime(time), TRUE);
      set(this->isactive, !gone);
    }
  }
  this->advance(now);
  if (this->isactive.getValue() && (this->mode != READER || now - this->lastheard > SoX3DPduClient::getTimeout())) {
    set(this->isactive, FALSE);
  }
  if (this->mode == WRITER && this->connection) {
    const double interval = this->getInterval(this->writeinterval);
    if (interval > 0.0 && now - this->lastwrite >= interval - 1e-6) {
      this->lastwrite = now;
      this->send();
    }
  }
}

void
SoX3DPduClient::tickCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  // Other changes at this time are done first, so that they are sent.
  SoX3DEvents::start(SbTime(SoX3DPduClient::getNow()));
  SoX3DEvents::callAtEnd(endCB, closure);
}

void
SoX3DPduClient::endCB(void * closure)
{
  SoX3DPduClient * thisp = static_cast<SoX3DPduClient *>(closure);
  // A script can remove the last reference.
  SoX3DEvents::keep(thisp->node);
  const double now = SoX3DPduClient::getNow();
  const SoX3DEvents::Scope scope((SbTime(now)));
  thisp->update(now);
}

#endif // HAVE_X3D
