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

#ifndef COIN_SOX3DDOUBLEAXISHINGEJOINT_H
#define COIN_SOX3DDOUBLEAXISHINGEJOINT_H

#include <Inventor/X3Dnodes/SoX3DRigidJointNode.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFVec3f.h>

class COIN_DLL_API SoX3DDoubleAxisHingeJoint : public SoX3DRigidJointNode {
  typedef SoX3DRigidJointNode inherited;
  SO_NODE_HEADER(SoX3DDoubleAxisHingeJoint);

public:
  static void initClass(void);
  SoX3DDoubleAxisHingeJoint(void);

  SoSFVec3f anchorPoint;
  SoSFVec3f axis1;
  SoSFVec3f axis2;
  SoSFVec3f body1AnchorPoint;
  SoSFVec3f body1Axis;
  SoSFVec3f body2AnchorPoint;
  SoSFVec3f body2Axis;
  SoSFFloat desiredAngularVelocity1;
  SoSFFloat desiredAngularVelocity2;
  SoSFFloat hinge1Angle;
  SoSFFloat hinge1AngleRate;
  SoSFFloat hinge2Angle;
  SoSFFloat hinge2AngleRate;
  SoSFFloat maxAngle1;
  SoSFFloat maxTorque1;
  SoSFFloat maxTorque2;
  SoSFFloat minAngle1;
  SoSFFloat stopBounce1;
  SoSFFloat stopConstantForceMix1;
  SoSFFloat stopErrorCorrection1;
  SoSFFloat suspensionErrorCorrection;
  SoSFFloat suspensionForce;

protected:
  virtual ~SoX3DDoubleAxisHingeJoint();
};

#endif // !COIN_SOX3DDOUBLEAXISHINGEJOINT_H
