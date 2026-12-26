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

#ifndef COIN_SOX3DTIMEDEPENDENTNODE_H
#define COIN_SOX3DTIMEDEPENDENTNODE_H

#include <Inventor/nodes/SoNode.h>
#include <Inventor/nodes/SoSubNode.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFTime.h>

class SoX3DTimeDependentNodeP;

class COIN_DLL_API SoX3DTimeDependentNode : public SoNode {
  typedef SoNode inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DTimeDependentNode);

public:
  static void initClass(void);

  SoSFNode metadata;
  SoSFTime elapsedTime;
  SoSFBool isActive;
  SoSFBool isPaused;
  SoSFBool loop;
  SoSFTime pauseTime;
  SoSFTime resumeTime;
  SoSFTime startTime;
  SoSFTime stopTime;

protected:
  SoX3DTimeDependentNode(void);
  virtual ~SoX3DTimeDependentNode();

  virtual double getCycleLength(void) const = 0;
  double getActiveCycleLength(void) const;
  virtual SbBool isEnabled(void) const;
  virtual void timeChanged(const double now, const double cyclestart, const float fraction,
                           const SbBool newcycle) = 0;
  void enabledChanged(void);

  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  SoX3DTimeDependentNodeP * pimpl;
  friend class SoX3DTimeDependentNodeP;
};

#endif // !COIN_SOX3DTIMEDEPENDENTNODE_H
