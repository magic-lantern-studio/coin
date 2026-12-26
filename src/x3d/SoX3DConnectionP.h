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

#ifndef COIN_SOX3DCONNECTIONP_H
#define COIN_SOX3DCONNECTIONP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include <Inventor/SbBasic.h>

#include "x3d/SoX3DPduP.h"

// A UDP socket for messages of distributed simulations. Nodes with the same address share it.
class SoX3DConnection {
public:
  struct Address {
    Address(void) : port(0), relayport(0) { }
    bool operator<(const Address & a) const;
    bool operator==(const Address & a) const { return !(*this < a) && !(a < *this); }
    std::string host;
    int port;
    std::string relayhost; // used if multicast is not possible
    int relayport;
  };

  class Listener {
  public:
    virtual ~Listener() { }
    // Must not do more than keep the message. There is an RTP header if rtp is TRUE.
    virtual void receive(const SoX3DPdu & pdu, const SbBool rtp) = 0;
  };

  // Returns NULL if it is not possible or not allowed, and posts a warning once.
  static std::shared_ptr<SoX3DConnection> open(const Address & address, const SbBool writing);
  ~SoX3DConnection();

  // Messages about one entity, or all.
  void add(Listener * listener, const SoX3DPdu::Id & id);
  void add(Listener * listener);
  void remove(Listener * listener, const SoX3DPdu::Id & id);
  void remove(Listener * listener);

  // Calls the listeners for all messages which have arrived. For the same time, this is only done once.
  void read(const double time);
  void write(const SoX3DPdu & pdu, const SbBool rtp);

private:
  struct Socket;
  SoX3DConnection(Socket * socket);
  SoX3DConnection(const SoX3DConnection &); // not implemented
  SoX3DConnection & operator=(const SoX3DConnection &);
  void dispatch(const unsigned char * bytes, size_t size);

  Socket * socket;
  double last;
  std::multimap<uint64_t, Listener *> listeners;
  std::set<Listener *> all;
};

#endif // !COIN_SOX3DCONNECTIONP_H
