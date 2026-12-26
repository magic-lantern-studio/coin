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

#ifndef COIN_SOX3DPDUP_H
#define COIN_SOX3DPDUP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include <Inventor/SbBasic.h>

// A message (protocol data unit) of IEEE 1278.1, in its own coordinates. Which members are used depends on the type.
class SoX3DPdu {
public:
  enum Type {
    OTHER = 0, ENTITY_STATE = 1, FIRE = 2, DETONATION = 3, COLLISION = 4, CREATE_ENTITY = 11, REMOVE_ENTITY = 12,
    TRANSMITTER = 25, SIGNAL = 26, RECEIVER = 27
  };
  enum { MAXPARAMETERS = 78, MAXSIZE = 8192 };

  struct Id {
    Id(void) : site(0), application(0), entity(0) { }
    Id(const int s, const int a, const int e) : site(s), application(a), entity(e) { }
    uint64_t getKey(void) const {
      return uint64_t(this->site & 0xffff) << 32 | uint64_t(this->application & 0xffff) << 16 | uint64_t(this->entity & 0xffff);
    }
    int site, application, entity;
  };
  struct EntityType {
    EntityType(void) : kind(0), domain(0), country(0), category(0), subcategory(0), specific(0), extra(0) { }
    int kind, domain, country, category, subcategory, specific, extra;
  };
  struct Parameter {
    Parameter(void) : designator(0), change(0), attached(0), type(0), value(0.0f) { }
    int designator, change, attached;
    int32_t type;
    float value;
  };

  SoX3DPdu(const Type pdutype = OTHER);

  // The bytes of the message. The time is in seconds.
  std::vector<unsigned char> write(const double time) const;

  // Reads the first message. Returns how long it is, or 0 if it is not correct. Others than those above have the type OTHER.
  size_t read(const unsigned char * bytes, const size_t size);

  Type type;
  Id id;        // the entity which this is about
  Id other;     // the target, the one which was hit, or the transmitter
  Id munition;

  // Entity state.
  int force;
  EntityType entitytype;
  double location[3];     // also for fire and detonation, and that of an antenna
  double orientation[3];  // psi, theta and phi
  double velocity[3];
  int algorithm;
  double acceleration[3];
  double angularvelocity[3];
  SbBool deactivated;
  std::string marking;
  std::vector<Parameter> parameters;

  // Events.
  int eventnumber;
  int mission;
  int warhead, fuse, quantity, rate;
  float range;
  double relativelocation[3]; // also that of an antenna
  int result;
  int collisiontype;

  // Radios. The type of a transmitter is in entitytype, with the version as subcategory and the nomenclature as specific.
  int radio;
  int state;
  int input;
  int patterntype, patternlength;
  int frequency;
  float bandwidth, power; // also the received one
  int spread, major, detail, system;
  int cryptosystem, cryptokey;
  int modulationlength;
  int encoding, tdl, samplerate, datalength, samples;
  std::vector<unsigned char> data;
  int otherradio;
};

#endif // !COIN_SOX3DPDUP_H
