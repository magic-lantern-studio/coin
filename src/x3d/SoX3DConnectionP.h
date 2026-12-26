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
