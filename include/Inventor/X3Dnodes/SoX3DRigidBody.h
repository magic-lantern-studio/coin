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
