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

#ifndef COIN_SOX3DTRANSFORMSENSOR_H
#define COIN_SOX3DTRANSFORMSENSOR_H

#include <Inventor/X3Dnodes/SoX3DEnvironmentalSensorNode.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFRotation.h>
#include <Inventor/fields/SoSFVec3f.h>

class SbXfBox3f;
class SoX3DTransformSensorP;

class COIN_DLL_API SoX3DTransformSensor : public SoX3DEnvironmentalSensorNode {
  typedef SoX3DEnvironmentalSensorNode inherited;
  SO_NODE_HEADER(SoX3DTransformSensor);

public:
  static void initClass(void);
  SoX3DTransformSensor(void);

  SoSFVec3f center;
  SoSFRotation orientation_changed;
  SoSFVec3f position_changed;
  SoSFNode targetObject;

protected:
  virtual ~SoX3DTransformSensor();

  void update(const SoX3DView & view, const SbMatrix * instances, const int numinstances) override;

private:
  friend class SoX3DSceneP;
  void setTarget(const SbXfBox3f * box, const SbMatrix & matrix);

  SoX3DTransformSensorP * pimpl;
};

#endif // !COIN_SOX3DTRANSFORMSENSOR_H
