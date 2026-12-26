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

#ifndef COIN_SOX3DVOLUMEDATANODE_H
#define COIN_SOX3DVOLUMEDATANODE_H

#include <Inventor/nodes/SoShape.h>
#include <Inventor/nodes/SoSubNode.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFVec3f.h>

class SoX3DVolumeDataNodeP;
class SoX3DVolumeShader;

class COIN_DLL_API SoX3DVolumeDataNode : public SoShape {
  typedef SoShape inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DVolumeDataNode);

public:
  static void initClass(void);

  SoSFNode metadata;
  SoSFVec3f bboxCenter;
  SoSFVec3f bboxSize;
  SoSFVec3f dimensions;

  void GLRender(SoGLRenderAction * action) override;

protected:
  SoX3DVolumeDataNode(void);
  virtual ~SoX3DVolumeDataNode();

  virtual void setupShader(SoX3DVolumeShader & shader) const = 0;

  void generatePrimitives(SoAction * action) override;
  void computeBBox(SoAction * action, SbBox3f & box, SbVec3f & center) override;

private:
  SoX3DVolumeDataNodeP * pimpl;
};

#endif // !COIN_SOX3DVOLUMEDATANODE_H
