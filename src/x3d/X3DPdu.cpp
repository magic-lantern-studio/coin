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

#include "x3d/SoX3DPduP.h"

#include <cmath>
#include <cstring>
#include <limits>

namespace {

// Everything is big-endian.
class Writer {
public:
  void u8(const int value) { this->bytes.push_back(static_cast<unsigned char>(value & 0xff)); }
  void u16(const int value) {
    this->u8(value >> 8);
    this->u8(value);
  }
  void u32(const uint32_t value) {
    this->u16(int(value >> 16));
    this->u16(int(value & 0xffff));
  }
  void u64(const uint64_t value) {
    this->u32(uint32_t(value >> 32));
    this->u32(uint32_t(value & 0xffffffffu));
  }
  void f32(const float value) {
    uint32_t bits;
    memcpy(&bits, &value, sizeof(bits));
    this->u32(bits);
  }
  void f64(const double value) {
    uint64_t bits;
    memcpy(&bits, &value, sizeof(bits));
    this->u64(bits);
  }
  void zeros(const size_t num) { this->bytes.insert(this->bytes.end(), num, 0); }
  void vec32(const double (& v)[3]) { for (const double x : v) this->f32(float(x)); }
  void vec64(const double (& v)[3]) { for (const double x : v) this->f64(x); }
  void id(const SoX3DPdu::Id & value) {
    this->u16(value.site);
    this->u16(value.application);
    this->u16(value.entity);
  }
  void type(const SoX3DPdu::EntityType & value) {
    this->u8(value.kind);
    this->u8(value.domain);
    this->u16(value.country);
    this->u8(value.category);
    this->u8(value.subcategory);
    this->u8(value.specific);
    this->u8(value.extra);
  }

  std::vector<unsigned char> bytes;
};

// After the end, the values are 0 and ok is FALSE. Numbers which are not finite are also not ok.
class Reader {
public:
  Reader(const unsigned char * start, const size_t length) : ok(TRUE), bytes(start), left(length) { }
  int u8(void) {
    if (this->left < 1) {
      this->ok = FALSE;
      return 0;
    }
    this->left--;
    return *this->bytes++;
  }
  int u16(void) {
    const int high = this->u8();
    return high << 8 | this->u8();
  }
  uint32_t u32(void) {
    const uint32_t high = uint32_t(this->u16());
    return high << 16 | uint32_t(this->u16());
  }
  uint64_t u64(void) {
    const uint64_t high = this->u32();
    return high << 32 | this->u32();
  }
  // For fields with signed numbers.
  int limited(const uint64_t value) const {
    const uint64_t most = uint64_t(std::numeric_limits<int32_t>::max());
    return int(value < most ? value : most);
  }
  float f32(void) {
    const uint32_t bits = this->u32();
    float value;
    memcpy(&value, &bits, sizeof(value));
    return float(this->finite(value));
  }
  double f64(void) {
    const uint64_t bits = this->u64();
    double value;
    memcpy(&value, &bits, sizeof(value));
    return this->finite(value);
  }
  void vec32(double (& v)[3]) { for (double & x : v) x = this->f32(); }
  void vec64(double (& v)[3]) { for (double & x : v) x = this->f64(); }
  SoX3DPdu::Id id(void) {
    SoX3DPdu::Id value;
    value.site = this->u16();
    value.application = this->u16();
    value.entity = this->u16();
    return value;
  }
  SoX3DPdu::EntityType type(void) {
    SoX3DPdu::EntityType value;
    value.kind = this->u8();
    value.domain = this->u8();
    value.country = this->u16();
    value.category = this->u8();
    value.subcategory = this->u8();
    value.specific = this->u8();
    value.extra = this->u8();
    return value;
  }
  void skip(const size_t num) {
    if (num > this->left) this->ok = FALSE;
    const size_t skipped = num < this->left ? num : this->left;
    this->bytes += skipped;
    this->left -= skipped;
  }
  const unsigned char * getBytes(void) const { return this->bytes; }
  size_t getLeft(void) const { return this->left; }

  SbBool ok;

private:
  double finite(const double value) {
    if (std::isfinite(value)) return value;
    this->ok = FALSE;
    return 0.0;
  }

  const unsigned char * bytes;
  size_t left;
};

const int HEADER = 12;
const int PDU_VERSION = 6; // IEEE 1278.1A-1998

int
get_family(const SoX3DPdu::Type type)
{
  switch (type) {
  case SoX3DPdu::ENTITY_STATE:
  case SoX3DPdu::COLLISION:
    return 1;
  case SoX3DPdu::FIRE:
  case SoX3DPdu::DETONATION:
    return 2;
  case SoX3DPdu::CREATE_ENTITY:
  case SoX3DPdu::REMOVE_ENTITY:
    return 5;
  default:
    return 4;
  }
}

void
write_parameters(Writer & out, const std::vector<SoX3DPdu::Parameter> & parameters)
{
  for (const SoX3DPdu::Parameter & parameter : parameters) {
    out.u8(parameter.designator);
    out.u8(parameter.change);
    out.u16(parameter.attached);
    out.u32(uint32_t(parameter.type));
    out.f32(parameter.value);
    out.u32(0);
  }
}

void
read_parameters(Reader & in, std::vector<SoX3DPdu::Parameter> & parameters, const int num)
{
  parameters.clear();
  for (int i = 0; i < num && in.ok; i++) {
    SoX3DPdu::Parameter parameter;
    parameter.designator = in.u8();
    parameter.change = in.u8();
    parameter.attached = in.u16();
    parameter.type = int32_t(in.u32());
    // Only articulated parts have a number. For others, it could look like one which is not finite.
    const uint32_t bits = in.u32();
    in.u32();
    if (parameter.designator == 0) {
      memcpy(&parameter.value, &bits, sizeof(bits));
      if (!std::isfinite(parameter.value)) parameter.value = 0.0f;
    }
    if (parameters.size() < size_t(SoX3DPdu::MAXPARAMETERS)) parameters.push_back(parameter);
  }
}

} // namespace

SoX3DPdu::SoX3DPdu(const Type pdutype)
  : type(pdutype), force(0), algorithm(0), deactivated(FALSE), eventnumber(0), mission(0), warhead(0), fuse(0), quantity(0), rate(0),
    range(0.0f), result(0), collisiontype(0), radio(0), state(0), input(0), patterntype(0), patternlength(0), frequency(0),
    bandwidth(0.0f), power(0.0f), spread(0), major(0), detail(0), system(0), cryptosystem(0), cryptokey(0), modulationlength(0),
    encoding(0), tdl(0), samplerate(0), datalength(0), samples(0), otherradio(0)
{
  for (int i = 0; i < 3; i++) {
    this->location[i] = this->orientation[i] = this->velocity[i] = this->acceleration[i] = this->angularvelocity[i] = 0.0;
    this->relativelocation[i] = 0.0;
  }
}

std::vector<unsigned char>
SoX3DPdu::write(const double time) const
{
  Writer out;
  out.u8(PDU_VERSION);
  out.u8(1); // the exercise, for which there is no field
  out.u8(this->type);
  out.u8(get_family(this->type));
  // The part of the hour, with 31 bits. The last bit is 0, as clocks are not synchronized.
  const double part = time - std::floor(time / 3600.0) * 3600.0;
  out.u32(uint32_t(part / 3600.0 * 2147483647.0) << 1);
  out.u16(0); // the length, see below
  out.u16(0);
  out.id(this->id);
  switch (this->type) {
  case ENTITY_STATE:
    out.u8(this->force);
    out.u8(int(this->parameters.size()));
    out.type(this->entitytype);
    out.type(this->entitytype); // the alternative one
    out.vec32(this->velocity);
    out.vec64(this->location);
    out.vec32(this->orientation);
    out.u32(this->deactivated ? 1u << 23 : 0);
    out.u8(this->algorithm);
    out.zeros(15);
    out.vec32(this->acceleration);
    out.vec32(this->angularvelocity);
    out.u8(1); // ASCII
    for (size_t i = 0; i < 11; i++) out.u8(i < this->marking.size() ? this->marking[i] : 0);
    out.u32(0);
    write_parameters(out, this->parameters);
    break;
  case FIRE:
    out.id(this->other);
    out.id(this->munition);
    out.u16(this->id.site);
    out.u16(this->id.application);
    out.u16(this->eventnumber);
    out.u32(uint32_t(this->mission));
    out.vec64(this->location);
    out.zeros(8);
    out.u16(this->warhead);
    out.u16(this->fuse);
    out.u16(this->quantity);
    out.u16(this->rate);
    out.vec32(this->velocity);
    out.f32(this->range);
    break;
  case DETONATION:
    out.id(this->other);
    out.id(this->munition);
    out.u16(this->id.site);
    out.u16(this->id.application);
    out.u16(this->eventnumber);
    out.vec32(this->velocity);
    out.vec64(this->location);
    out.zeros(8);
    out.u16(this->warhead);
    out.u16(this->fuse);
    out.u16(this->quantity);
    out.u16(this->rate);
    out.vec32(this->relativelocation);
    out.u8(this->result);
    out.zeros(3);
    break;
  case COLLISION:
    out.id(this->other);
    out.u16(this->id.site);
    out.u16(this->id.application);
    out.u16(this->eventnumber);
    out.u8(this->collisiontype);
    out.u8(0);
    out.vec32(this->velocity);
    out.f32(0.0f);
    out.vec32(this->relativelocation);
    break;
  case CREATE_ENTITY:
  case REMOVE_ENTITY:
    out.id(Id(0xffff, 0xffff, 0xffff)); // for all
    out.u32(0);
    break;
  case TRANSMITTER: {
    const int modulation = this->modulationlength & 0xff;
    // The contents of these are not known, and they must fit.
    const int pattern = SbClamp(this->patternlength, 0, MAXSIZE - 512) / 8 * 8;
    out.u16(this->radio);
    out.u8(this->entitytype.kind);
    out.u8(this->entitytype.domain);
    out.u16(this->entitytype.country);
    out.u8(this->entitytype.category);
    out.u8(this->entitytype.subcategory);
    out.u16(this->entitytype.specific);
    out.u8(this->state);
    out.u8(this->input);
    out.u16(0);
    out.vec64(this->location);
    out.vec32(this->relativelocation);
    out.u16(this->patterntype);
    out.u16(pattern);
    out.u64(uint64_t(SbMax(this->frequency, 0)));
    out.f32(this->bandwidth);
    out.f32(this->power);
    out.u16(this->spread);
    out.u16(this->major);
    out.u16(this->detail);
    out.u16(this->system);
    out.u16(this->cryptosystem);
    out.u16(this->cryptokey);
    out.u8(modulation);
    out.zeros(3);
    out.zeros(size_t(modulation + pattern));
    break;
  }
  case SIGNAL: {
    const size_t num = SbMin(this->data.size(), size_t(MAXSIZE - 64));
    out.u16(this->radio);
    out.u16(this->encoding);
    out.u16(this->tdl);
    out.u32(uint32_t(SbMax(this->samplerate, 0)));
    // The number of bits must be that of the bytes, except in the last one.
    out.u16(this->datalength > int(num) * 8 - 8 && this->datalength <= int(num) * 8 ? this->datalength : int(num) * 8);
    out.u16(this->samples);
    out.bytes.insert(out.bytes.end(), this->data.begin(), this->data.begin() + num);
    out.zeros((4 - num % 4) % 4);
    break;
  }
  case RECEIVER:
    out.u16(this->radio);
    out.u16(this->state);
    out.u16(0);
    out.f32(this->power);
    out.id(this->other);
    out.u16(this->otherradio);
    break;
  case OTHER:
    break;
  }
  out.bytes[8] = static_cast<unsigned char>(out.bytes.size() >> 8 & 0xff);
  out.bytes[9] = static_cast<unsigned char>(out.bytes.size() & 0xff);
  return out.bytes;
}

size_t
SoX3DPdu::read(const unsigned char * bytes, const size_t size)
{
  *this = SoX3DPdu();
  Reader header(bytes, size);
  const int version = header.u8();
  header.u8();
  const int number = header.u8();
  header.u8();
  header.u32();
  const size_t length = size_t(header.u16());
  header.u16();
  // Older versions have other messages.
  if (!header.ok || version < 4 || version > 7 || length < size_t(HEADER) || length > size) return 0;

  Reader in(bytes + HEADER, length - HEADER);
  switch (number) {
  case ENTITY_STATE: {
    this->id = in.id();
    this->force = in.u8();
    const int num = in.u8();
    this->entitytype = in.type();
    in.skip(8);
    in.vec32(this->velocity);
    in.vec64(this->location);
    in.vec32(this->orientation);
    this->deactivated = (in.u32() >> 23 & 1) != 0;
    this->algorithm = in.u8();
    in.skip(15);
    in.vec32(this->acceleration);
    in.vec32(this->angularvelocity);
    in.u8();
    SbBool end = FALSE;
    for (int i = 0; i < 11; i++) {
      const int c = in.u8();
      if (c == 0) end = TRUE;
      if (!end) this->marking += c >= 32 && c < 127 ? char(c) : '?';
    }
    in.u32();
    read_parameters(in, this->parameters, num);
    break;
  }
  case FIRE:
    this->id = in.id();
    this->other = in.id();
    this->munition = in.id();
    in.skip(4);
    this->eventnumber = in.u16();
    this->mission = in.limited(in.u32());
    in.vec64(this->location);
    in.skip(8);
    this->warhead = in.u16();
    this->fuse = in.u16();
    this->quantity = in.u16();
    this->rate = in.u16();
    in.vec32(this->velocity);
    this->range = in.f32();
    break;
  case DETONATION:
    this->id = in.id();
    this->other = in.id();
    this->munition = in.id();
    in.skip(4);
    this->eventnumber = in.u16();
    in.vec32(this->velocity);
    in.vec64(this->location);
    in.skip(8);
    this->warhead = in.u16();
    this->fuse = in.u16();
    this->quantity = in.u16();
    this->rate = in.u16();
    in.vec32(this->relativelocation);
    this->result = in.u8();
    break;
  case COLLISION:
    this->id = in.id();
    this->other = in.id();
    in.skip(4);
    this->eventnumber = in.u16();
    this->collisiontype = in.u8();
    in.u8();
    in.vec32(this->velocity);
    in.f32();
    in.vec32(this->relativelocation);
    break;
  case CREATE_ENTITY:
  case REMOVE_ENTITY: {
    // The receiver is the entity, but in X3D the sender is, and the message is for all.
    const Id sender = in.id();
    this->id = in.id();
    if (this->id.entity == 0xffff || this->id.entity == 0) this->id = sender;
    in.u32();
    break;
  }
  case TRANSMITTER:
    this->id = in.id();
    this->radio = in.u16();
    this->entitytype.kind = in.u8();
    this->entitytype.domain = in.u8();
    this->entitytype.country = in.u16();
    this->entitytype.category = in.u8();
    this->entitytype.subcategory = in.u8();
    this->entitytype.specific = in.u16();
    this->state = in.u8();
    this->input = in.u8();
    in.u16();
    in.vec64(this->location);
    in.vec32(this->relativelocation);
    this->patterntype = in.u16();
    this->patternlength = in.u16();
    this->frequency = in.limited(in.u64());
    this->bandwidth = in.f32();
    this->power = in.f32();
    this->spread = in.u16();
    this->major = in.u16();
    this->detail = in.u16();
    this->system = in.u16();
    this->cryptosystem = in.u16();
    this->cryptokey = in.u16();
    this->modulationlength = in.u8();
    break;
  case SIGNAL: {
    this->id = in.id();
    this->radio = in.u16();
    this->encoding = in.u16();
    this->tdl = in.u16();
    this->samplerate = in.limited(in.u32());
    this->datalength = in.u16();
    this->samples = in.u16();
    const size_t num = size_t(this->datalength + 7) / 8;
    const unsigned char * start = in.getBytes();
    in.skip(num);
    if (in.ok) this->data.assign(start, start + num);
    break;
  }
  case RECEIVER:
    this->id = in.id();
    this->radio = in.u16();
    this->state = in.u16();
    in.u16();
    this->power = in.f32();
    this->other = in.id();
    this->otherradio = in.u16();
    break;
  default:
    return length;
  }
  if (!in.ok) return 0;
  this->type = Type(number);
  return length;
}

#endif // HAVE_X3D
