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

#ifndef COIN_SOX3DRIGIDBODY_H
#define COIN_SOX3DRIGIDBODY_H

#include <Inventor/nodes/SoNode.h>
#include <Inventor/nodes/SoSubNode.h>
#include <Inventor/fields/SoMFNode.h>
#include <Inventor/fields/SoMFVec3f.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/X3Dfields/SoSFMatrix3f.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFRotation.h>
#include <Inventor/fields/SoSFVec3f.h>

class COIN_DLL_API SoX3DRigidBody : public SoNode {
  typedef SoNode inherited;
  SO_NODE_HEADER(SoX3DRigidBody);

public:
  static void initClass(void);
  SoX3DRigidBody(void);

  SoSFNode metadata;
  SoSFFloat angularDampingFactor;
  SoSFVec3f angularVelocity;
  SoSFBool autoDamp;
  SoSFBool autoDisable;
  SoSFVec3f centerOfMass;
  SoSFFloat disableAngularSpeed;
  SoSFFloat disableLinearSpeed;
  SoSFFloat disableTime;
  SoSFBool enabled;
  SoSFVec3f finiteRotationAxis;
  SoSFBool fixed;
  SoMFVec3f forces;
  SoMFNode geometry;
  SoSFMatrix3f inertia;
  SoSFFloat linearDampingFactor;
  SoSFVec3f linearVelocity;
  SoSFFloat mass;
  SoSFNode massDensityModel;
  SoSFRotation orientation;
  SoSFVec3f position;
  SoMFVec3f torques;
  SoSFBool useFiniteRotation;
  SoSFBool useGlobalGravity;

protected:
  virtual ~SoX3DRigidBody();
};

#endif // !COIN_SOX3DRIGIDBODY_H
