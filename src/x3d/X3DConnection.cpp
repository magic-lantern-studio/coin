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

#include "x3d/SoX3DConnectionP.h"

#include <Inventor/errors/SoDebugError.h>

#include "coindefs.h"

#ifdef HAVE_X3D_DIS

#include <cerrno>
#include <cstring>
#include <random>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else // !_WIN32
#include <arpa/inet.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#endif // !_WIN32

#include <Inventor/SbTime.h>
#include <Inventor/X3Dnodes/SoX3DDB.h>

#endif // HAVE_X3D_DIS

bool
SoX3DConnection::Address::operator<(const Address & a) const
{
  if (this->port != a.port) return this->port < a.port;
  if (this->host != a.host) return this->host < a.host;
  if (this->relayport != a.relayport) return this->relayport < a.relayport;
  return this->relayhost < a.relayhost;
}

void
SoX3DConnection::add(Listener * listener, const SoX3DPdu::Id & id)
{
  this->listeners.insert(std::make_pair(id.getKey(), listener));
}

void
SoX3DConnection::add(Listener * listener)
{
  this->all.insert(listener);
}

void
SoX3DConnection::remove(Listener * listener, const SoX3DPdu::Id & id)
{
  const auto range = this->listeners.equal_range(id.getKey());
  for (auto it = range.first; it != range.second;) {
    if (it->second == listener) it = this->listeners.erase(it);
    else ++it;
  }
}

void
SoX3DConnection::remove(Listener * listener)
{
  this->all.erase(listener);
}

#ifdef HAVE_X3D_DIS

namespace {

#ifdef _WIN32
typedef SOCKET Handle;
const Handle NONE = INVALID_SOCKET;
void close_socket(const Handle handle) { closesocket(handle); }
SbBool set_nonblocking(const Handle handle)
{
  u_long on = 1;
  return ioctlsocket(handle, FIONBIO, &on) == 0;
}
SbBool start_sockets(void)
{
  static const SbBool started = []() {
    WSADATA data;
    return WSAStartup(MAKEWORD(2, 2), &data) == 0 ? TRUE : FALSE;
  }();
  return started;
}
SbBool is_unreachable(void)
{
  const int error = WSAGetLastError();
  return error == WSAENETUNREACH || error == WSAEHOSTUNREACH || error == WSAEADDRNOTAVAIL;
}
// Windows tells that an earlier message was not received by anyone, or is too long.
SbBool can_continue(void)
{
  const int error = WSAGetLastError();
  return error == WSAECONNRESET || error == WSAEMSGSIZE;
}
#else // !_WIN32
typedef int Handle;
const Handle NONE = -1;
void close_socket(const Handle handle) { close(handle); }
SbBool set_nonblocking(const Handle handle)
{
  (void) fcntl(handle, F_SETFD, FD_CLOEXEC);
  const int flags = fcntl(handle, F_GETFL, 0);
  return flags != -1 && fcntl(handle, F_SETFL, flags | O_NONBLOCK) != -1;
}
SbBool start_sockets(void) { return TRUE; }
SbBool is_unreachable(void) { return errno == ENETUNREACH || errno == EHOSTUNREACH || errno == ENETDOWN; }
SbBool can_continue(void) { return errno == EINTR || errno == ECONNREFUSED; }
#endif // !_WIN32

const int RTP_HEADER = 12;
const int RTP_TYPE = 111; // from the range for types which are not registered

template <class Type> void
set_option(const Handle handle, const int level, const int name, const Type & value)
{
  (void) setsockopt(handle, level, name, reinterpret_cast<const char *>(&value), sizeof(value));
}

// Each message is only shown once, as many nodes can have the same address.
void
warn(const std::string & message)
{
  static std::set<std::string> * shown = NULL; // never deleted
  if (!shown) shown = new std::set<std::string>;
  if (shown->size() < 1000 && shown->insert(message).second) SoDebugError::postWarning("SoX3DConnection", "%s", message.c_str());
}

SbBool
find_host(const std::string & host, in_addr & address)
{
  if (host == "localhost") {
    address.s_addr = htonl(INADDR_LOOPBACK);
    return TRUE;
  }
  if (host.empty()) return FALSE;
  addrinfo hints;
  memset(&hints, 0, sizeof(hints));
  hints.ai_family = AF_INET;
  hints.ai_socktype = SOCK_DGRAM;
  addrinfo * found = NULL;
  if (getaddrinfo(host.c_str(), NULL, &hints, &found) != 0 || !found) return FALSE;
  sockaddr_in result;
  memcpy(&result, found->ai_addr, sizeof(result));
  address = result.sin_addr;
  freeaddrinfo(found);
  return TRUE;
}

sockaddr_in
make_address(const in_addr & host, const int port)
{
  sockaddr_in address;
  memset(&address, 0, sizeof(address));
  address.sin_family = AF_INET;
  address.sin_addr = host;
  address.sin_port = htons(static_cast<unsigned short>(port));
  return address;
}

SbBool
bind_to(const Handle handle, const in_addr & host, const int port)
{
  const sockaddr_in address = make_address(host, port);
  return bind(handle, reinterpret_cast<const sockaddr *>(&address), sizeof(address)) == 0;
}

SbBool
is_multicast(const in_addr & address)
{
  return (ntohl(address.s_addr) & 0xf0000000u) == 0xe0000000u;
}

} // namespace

struct SoX3DConnection::Socket {
  Socket(void) : handle(NONE), filtered(FALSE), hasrelay(FALSE), sequence(0), source(0) {
    this->from.s_addr = 0;
    memset(&this->destination, 0, sizeof(this->destination));
    memset(&this->relay, 0, sizeof(this->relay));
  }
  ~Socket() { if (this->handle != NONE) close_socket(this->handle); }

  SbBool create(void) {
    if (this->handle != NONE) close_socket(this->handle);
    this->handle = ::socket(AF_INET, SOCK_DGRAM, 0);
    return this->handle != NONE && set_nonblocking(this->handle);
  }
  SbBool openReader(const in_addr & host, const int port);
  // For messages which one computer sends to this one.
  SbBool openFrom(const in_addr & host, const int port) {
    in_addr any;
    any.s_addr = htonl(INADDR_ANY);
    this->from = host;
    this->filtered = TRUE;
    return this->create() && bind_to(this->handle, any, port);
  }

  Handle handle;
  SbBool filtered;
  in_addr from;
  sockaddr_in destination;
  SbBool hasrelay;
  sockaddr_in relay;
  unsigned int sequence;
  unsigned int source;
};

SbBool
SoX3DConnection::Socket::openReader(const in_addr & host, const int port)
{
  if (!this->create()) return FALSE;
  if (is_multicast(host)) {
    // Others on this computer can be in the same group.
    const int on = 1;
    set_option(this->handle, SOL_SOCKET, SO_REUSEADDR, on);
#if defined(SO_REUSEPORT) && defined(__APPLE__)
    set_option(this->handle, SOL_SOCKET, SO_REUSEPORT, on);
#endif // SO_REUSEPORT && __APPLE__
    in_addr any;
    any.s_addr = htonl(INADDR_ANY);
#ifdef _WIN32
    if (!bind_to(this->handle, any, port)) return FALSE;
#else // !_WIN32
    // Otherwise, messages for other groups with this port would also be received.
    if (!bind_to(this->handle, host, port)) return FALSE;
#endif // !_WIN32
    ip_mreq group;
    group.imr_multiaddr = host;
    group.imr_interface = any;
    return setsockopt(this->handle, IPPROTO_IP, IP_ADD_MEMBERSHIP, reinterpret_cast<const char *>(&group), sizeof(group)) == 0;
  }
  // An address of this computer. For localhost, others can not send anything.
  if (bind_to(this->handle, host, port)) return TRUE;
  in_addr probe = host;
  Socket other;
  if (!other.create() || bind_to(other.handle, probe, 0)) return FALSE; // the port is used
  return this->openFrom(host, port);
}

std::shared_ptr<SoX3DConnection>
SoX3DConnection::open(const Address & address, const SbBool writing)
{
  typedef std::map<std::pair<bool, Address>, std::weak_ptr<SoX3DConnection> > Connections;
  static Connections * connections = NULL; // never deleted
  if (!connections) connections = new Connections;
  for (auto it = connections->begin(); it != connections->end();) {
    if (it->second.expired()) it = connections->erase(it);
    else ++it;
  }
  std::weak_ptr<SoX3DConnection> & existing = (*connections)[std::make_pair(writing != 0, address)];
  if (std::shared_ptr<SoX3DConnection> found = existing.lock()) return found;
  const auto fail = [&](const std::string & reason) {
    connections->erase(std::make_pair(writing != 0, address));
    warn("No messages can be " + std::string(writing ? "sent to" : "received from") + " \"" + address.host + "\", port " +
         std::to_string(address.port) + ": " + reason);
    return std::shared_ptr<SoX3DConnection>();
  };
  if (address.port < 1 || address.port > 65535) return fail("The port must be from 1 to 65535.");
  if (!SoX3DDB::isNetworkAllowed(address.host.c_str(), address.port, writing)) {
    return fail("The application does not allow it. See SoX3DDB::setNetworkCallback().");
  }
  in_addr host;
  if (!start_sockets() || !find_host(address.host, host)) return fail("The computer was not found.");

  std::unique_ptr<Socket> socket(new Socket);
  socket->destination = make_address(host, address.port);
  in_addr relay;
  socket->hasrelay = is_multicast(host) && !address.relayhost.empty() && address.relayport > 0 && address.relayport < 65536 &&
    SoX3DDB::isNetworkAllowed(address.relayhost.c_str(), address.relayport, writing) && find_host(address.relayhost, relay);
  if (socket->hasrelay) socket->relay = make_address(relay, address.relayport);

  if (writing) {
    if (!socket->create()) return fail("The socket could not be opened.");
    const int on = 1;
    set_option(socket->handle, SOL_SOCKET, SO_BROADCAST, on);
    std::random_device random;
    socket->source = random();
    socket->sequence = random() & 0xffff;
  }
  else {
    if (!socket->openReader(host, address.port) && !(socket->hasrelay && socket->openFrom(relay, address.relayport))) {
      return fail("The socket could not be opened. Perhaps the port is used already.");
    }
    const int size = 1 << 20;
    set_option(socket->handle, SOL_SOCKET, SO_RCVBUF, size);
  }
  std::shared_ptr<SoX3DConnection> connection(new SoX3DConnection(socket.release()));
  existing = connection;
  return connection;
}

SoX3DConnection::SoX3DConnection(Socket * opened) : socket(opened), last(-1.0)
{
}

SoX3DConnection::~SoX3DConnection()
{
  delete this->socket;
}

void
SoX3DConnection::dispatch(const unsigned char * bytes, size_t size)
{
  // Such a header can not be the start of a message, as that has a small number.
  const SbBool rtp = size > size_t(RTP_HEADER) && bytes[0] >> 6 == 2;
  if (rtp) {
    size_t header = size_t(RTP_HEADER) + size_t(bytes[0] & 15) * 4;
    if (bytes[0] & 16) {
      if (size < header + 4) return;
      header += 4 + (size_t(bytes[header + 2]) << 8 | bytes[header + 3]) * 4;
    }
    if (size <= header) return;
    bytes += header;
    size -= header;
  }
  // There can be more than one message.
  while (size > 0) {
    SoX3DPdu pdu;
    const size_t length = pdu.read(bytes, size);
    if (length == 0) return;
    if (pdu.type != SoX3DPdu::OTHER) {
      for (Listener * listener : this->all) listener->receive(pdu, rtp);
      const auto range = this->listeners.equal_range(pdu.id.getKey());
      for (auto it = range.first; it != range.second; ++it) it->second->receive(pdu, rtp);
    }
    bytes += length;
    size -= length;
  }
}

void
SoX3DConnection::read(const double time)
{
  if (time == this->last) return;
  this->last = time;
  static std::vector<unsigned char> * buffer = NULL; // never deleted
  if (!buffer) buffer = new std::vector<unsigned char>(65536);
  // If more is sent than can be used, the rest must wait.
  for (int i = 0; i < 5000; i++) {
    sockaddr_in from;
    memset(&from, 0, sizeof(from));
    socklen_t length = sizeof(from);
    const auto size = recvfrom(this->socket->handle, reinterpret_cast<char *>(buffer->data()), int(buffer->size()), 0,
                               reinterpret_cast<sockaddr *>(&from), &length);
    if (size < 0) {
      if (can_continue()) continue;
      break;
    }
    if (this->socket->filtered && from.sin_addr.s_addr != this->socket->from.s_addr) continue;
    this->dispatch(buffer->data(), size_t(size));
  }
}

void
SoX3DConnection::write(const SoX3DPdu & pdu, const SbBool rtp)
{
  const double time = SbTime::getTimeOfDay().getValue();
  std::vector<unsigned char> bytes = pdu.write(time);
  if (rtp) {
    unsigned char header[RTP_HEADER];
    const uint32_t stamp = uint32_t(uint64_t(time * 90000.0) & 0xffffffffu);
    header[0] = 2 << 6;
    header[1] = RTP_TYPE;
    const uint32_t sequence = this->socket->sequence++;
    header[2] = static_cast<unsigned char>(sequence >> 8 & 0xff);
    header[3] = static_cast<unsigned char>(sequence & 0xff);
    for (int i = 0; i < 4; i++) {
      header[4 + i] = static_cast<unsigned char>(stamp >> (24 - 8 * i) & 0xff);
      header[8 + i] = static_cast<unsigned char>(this->socket->source >> (24 - 8 * i) & 0xff);
    }
    bytes.insert(bytes.begin(), header, header + RTP_HEADER);
  }
  // Nothing is done if a message is lost, as the next one has the same state.
  for (int i = 0; i < 2; i++) {
    const auto sent = sendto(this->socket->handle, reinterpret_cast<const char *>(bytes.data()), int(bytes.size()), 0,
                             reinterpret_cast<const sockaddr *>(&this->socket->destination), sizeof(this->socket->destination));
    if (sent >= 0 || !this->socket->hasrelay || !is_unreachable()) return;
    this->socket->destination = this->socket->relay;
    this->socket->hasrelay = FALSE;
  }
}

#else // !HAVE_X3D_DIS

struct SoX3DConnection::Socket { };

std::shared_ptr<SoX3DConnection>
SoX3DConnection::open(const Address & COIN_UNUSED_ARG(address), const SbBool COIN_UNUSED_ARG(writing))
{
  static SbBool first = TRUE;
  if (first) {
    SoDebugError::postWarning("SoX3DConnection",
                              "Coin was compiled without HAVE_X3D_DIS, so no messages are sent to or received from the network.");
  }
  first = FALSE;
  return std::shared_ptr<SoX3DConnection>();
}

SoX3DConnection::~SoX3DConnection()
{
}

void
SoX3DConnection::read(const double COIN_UNUSED_ARG(time))
{
}

void
SoX3DConnection::write(const SoX3DPdu & COIN_UNUSED_ARG(pdu), const SbBool COIN_UNUSED_ARG(rtp))
{
}

#endif // !HAVE_X3D_DIS

#endif // HAVE_X3D
