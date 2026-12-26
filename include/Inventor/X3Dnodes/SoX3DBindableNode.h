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

#ifndef COIN_SOX3DBINDABLENODE_H
#define COIN_SOX3DBINDABLENODE_H

#include <Inventor/nodes/SoNode.h>
#include <Inventor/nodes/SoSubNode.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFTime.h>

class SbTime;
class SoFieldSensor;
class SoSensor;
class SoX3DBindingStack;

class COIN_DLL_API SoX3DBindableNode : public SoNode {
  typedef SoNode inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DBindableNode);

public:
  static void initClass(void);

  SoSFNode metadata;
  SoSFTime bindTime;
  SoSFBool isBound;
  SoSFBool set_bind;

  SbBool isInScene(void) const;

protected:
  SoX3DBindableNode(void);
  virtual ~SoX3DBindableNode();

  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  static void setBindCB(void * closure, SoSensor * sensor);
  void setBound(const SbBool on, const SbTime & now);

  SoFieldSensor * bindsensor;
  SoX3DBindingStack * stack;
  SbBool created; // with a service of the browser
  friend class SoX3DBindingStack;
  friend class SoX3DSceneP;
};

#endif // !COIN_SOX3DBINDABLENODE_H
