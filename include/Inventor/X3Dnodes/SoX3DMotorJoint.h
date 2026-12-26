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
