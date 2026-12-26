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

#ifndef COIN_SOX3DMOTORJOINT_H
#define COIN_SOX3DMOTORJOINT_H

#include <Inventor/X3Dnodes/SoX3DRigidJointNode.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFInt32.h>
#include <Inventor/fields/SoSFVec3f.h>

class COIN_DLL_API SoX3DMotorJoint : public SoX3DRigidJointNode {
  typedef SoX3DRigidJointNode inherited;
  SO_NODE_HEADER(SoX3DMotorJoint);

public:
  static void initClass(void);
  SoX3DMotorJoint(void);

  SoSFBool autoCalc;
  SoSFFloat axis1Angle;
  SoSFFloat axis1Torque;
  SoSFFloat axis2Angle;
  SoSFFloat axis2Torque;
  SoSFFloat axis3Angle;
  SoSFFloat axis3Torque;
  SoSFInt32 enabledAxes;
  SoSFFloat motor1Angle;
  SoSFFloat motor1AngleRate;
  SoSFVec3f motor1Axis;
  SoSFFloat motor2Angle;
  SoSFFloat motor2AngleRate;
  SoSFVec3f motor2Axis;
  SoSFFloat motor3Angle;
  SoSFFloat motor3AngleRate;
  SoSFVec3f motor3Axis;
  SoSFFloat stop1Bounce;
  SoSFFloat stop1ErrorCorrection;
  SoSFFloat stop2Bounce;
  SoSFFloat stop2ErrorCorrection;
  SoSFFloat stop3Bounce;
  SoSFFloat stop3ErrorCorrection;

protected:
  virtual ~SoX3DMotorJoint();
};

#endif // !COIN_SOX3DMOTORJOINT_H
