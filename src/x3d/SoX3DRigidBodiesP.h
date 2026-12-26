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

#ifndef COIN_SOX3DRIGIDBODIESP_H
#define COIN_SOX3DRIGIDBODIESP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <vector>

#include "x3d/SoX3DCollisionDetectorP.h"

class SoX3DContact;
class SoX3DRigidBody;
class SoX3DRigidBodyCollection;

// The simulation of a RigidBodyCollection. The library is only used here and in SoX3DCollisionDetector.
class SoX3DRigidBodies {
public:
  SoX3DRigidBodies(SoX3DRigidBodyCollection * collection);
  ~SoX3DRigidBodies();

  // Whether Coin has been compiled with the library. Otherwise there is one warning.
  static SbBool isAvailable(const char * where);

  // Moves the bodies, and sends the results. Returns whether the Contact nodes have been used. They are not if
  // the time is too short for a step.
  SbBool advance(const double time, const std::vector<SoNode *> & contacts);

  // Sets the bodies of the items, with the numbers in the list. Also returns those which are connected.
  static void findOwners(std::vector<SoX3DCollisionDetector::Item> & items, std::vector<SoX3DRigidBody *> & bodies,
                         SoX3DCollisionDetector::Pairs & connected);

private:
  SoX3DRigidBodies(const SoX3DRigidBodies &); // not implemented
  SoX3DRigidBodies & operator=(const SoX3DRigidBodies &);

  class World;
  World * world;
  SoX3DRigidBodyCollection * collection;
  SbBool failed;
};

namespace SoX3DContactValues {
  // Describes the contact with the node.
  void set(SoX3DContact * contact, const SoX3DCollisionCollection * collection, const SoX3DTouch & touch, SoX3DRigidBody * body1,
           SoX3DRigidBody * body2);
}

#endif // !COIN_SOX3DRIGIDBODIESP_H
