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

#ifndef COIN_SOX3DDRAGSENSORNODE_H
#define COIN_SOX3DDRAGSENSORNODE_H

#include <Inventor/X3Dnodes/SoX3DPointingDeviceSensorNode.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFVec3f.h>

class COIN_DLL_API SoX3DDragSensorNode : public SoX3DPointingDeviceSensorNode {
  typedef SoX3DPointingDeviceSensorNode inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DDragSensorNode);

public:
  static void initClass(void);

  SoSFBool autoOffset;
  SoSFVec3f trackPoint_changed;

protected:
  SoX3DDragSensorNode(void);
  virtual ~SoX3DDragSensorNode();

  void activate(const SbVec3f & point, const SbLine & ray) override;
  void drag(const SbLine & ray) override;
  void deactivate(void) override;

  virtual void startDrag(const SbVec3f & point, const SbLine & ray) = 0;
  virtual SbBool moveDrag(const SbLine & ray) = 0;
  virtual void setOffset(void) = 0;

private:
  SbBool moved;
};

#endif // !COIN_SOX3DDRAGSENSORNODE_H
