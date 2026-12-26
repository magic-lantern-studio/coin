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

#ifndef COIN_SOX3DSEQUENCERNODE_H
#define COIN_SOX3DSEQUENCERNODE_H

#include <Inventor/nodes/SoNode.h>
#include <Inventor/nodes/SoSubNode.h>
#include <Inventor/fields/SoMFFloat.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFNode.h>

class SoSensor;
class SoX3DEventInput;

class COIN_DLL_API SoX3DSequencerNode : public SoNode {
  typedef SoNode inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DSequencerNode);

public:
  static void initClass(void);

  SoSFNode metadata;
  SoMFFloat key;
  SoSFBool next;
  SoSFBool previous;
  SoSFFloat set_fraction;

protected:
  SoX3DSequencerNode(void);
  virtual ~SoX3DSequencerNode();

  virtual int getNumValues(void) const = 0;
  virtual void sendValue(const int index) = 0;

  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  static void fractionCB(void * closure, SoSensor * sensor);
  static void nextCB(void * closure, SoSensor * sensor);
  static void previousCB(void * closure, SoSensor * sensor);
  void send(const int index);

  int current; // the last value which was sent, or -1
  SoX3DEventInput * inputs[3];
};

#endif // !COIN_SOX3DSEQUENCERNODE_H
