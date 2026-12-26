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

#ifndef COIN_SOX3DCYLINDERSENSOR_H
#define COIN_SOX3DCYLINDERSENSOR_H

#include <Inventor/X3Dnodes/SoX3DDragSensorNode.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFRotation.h>

class SoX3DCylinderSensorP;

class COIN_DLL_API SoX3DCylinderSensor : public SoX3DDragSensorNode {
  typedef SoX3DDragSensorNode inherited;
  SO_NODE_HEADER(SoX3DCylinderSensor);

public:
  static void initClass(void);
  SoX3DCylinderSensor(void);

  SoSFRotation axisRotation;
  SoSFFloat diskAngle;
  SoSFFloat maxAngle;
  SoSFFloat minAngle;
  SoSFFloat offset;
  SoSFRotation rotation_changed;

protected:
  virtual ~SoX3DCylinderSensor();

  void startDrag(const SbVec3f & point, const SbLine & ray) override;
  SbBool moveDrag(const SbLine & ray) override;
  void setOffset(void) override;

private:
  SoX3DCylinderSensorP * pimpl;
};

#endif // !COIN_SOX3DCYLINDERSENSOR_H
