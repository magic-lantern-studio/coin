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

#ifndef COIN_SOX3DPICKSENSORNODE_H
#define COIN_SOX3DPICKSENSORNODE_H

#include <Inventor/nodes/SoSubNode.h>
#include <Inventor/fields/SoMFNode.h>
#include <Inventor/fields/SoMFString.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFString.h>

class SbMatrix;
class SoX3DPickQuery;
class SoX3DPickSensorNodeP;
class SoX3DPickableGroup;

class COIN_DLL_API SoX3DPickSensorNode : public SoNode {
  typedef SoNode inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DPickSensorNode);

public:
  static void initClass(void);

  using SoNode::pick; // otherwise, the function below hides it

  SoSFNode metadata;
  SoSFBool enabled;
  SoSFString intersectionType;
  SoSFBool isActive;
  SoSFString matchCriterion;
  SoMFString objectType;
  SoMFNode pickTarget;
  SoMFNode pickedGeometry;
  SoSFNode pickingGeometry;
  SoSFString sortOrder;

protected:
  SoX3DPickSensorNode(void);
  virtual ~SoX3DPickSensorNode();

  virtual SbBool pick(SoX3DPickQuery & query) const = 0;
  virtual void sendPicked(const SoX3DPickQuery & query);

  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  friend class SoX3DSceneP;
  void compute(SoX3DPickQuery & query, const SbMatrix * instances, const int numinstances);
  void update(const SoX3DPickQuery & query);
  SbBool canPick(const SoX3DPickableGroup * group) const;

  SoX3DPickSensorNodeP * pimpl;
};

#endif // !COIN_SOX3DPICKSENSORNODE_H
