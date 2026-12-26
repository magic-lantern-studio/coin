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

#ifndef COIN_SOX3DBACKGROUNDNODE_H
#define COIN_SOX3DBACKGROUNDNODE_H

#include <Inventor/X3Dnodes/SoX3DBindableNode.h>
#include <Inventor/fields/SoMFColor.h>
#include <Inventor/fields/SoMFFloat.h>
#include <Inventor/fields/SoSFFloat.h>

class COIN_DLL_API SoX3DBackgroundNode : public SoX3DBindableNode {
  typedef SoX3DBindableNode inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DBackgroundNode);

public:
  static void initClass(void);

  SoMFFloat groundAngle;
  SoMFColor groundColor;
  SoMFFloat skyAngle;
  SoMFColor skyColor;
  SoSFFloat transparency;

  void GLRender(SoGLRenderAction * action) override;
  void render(SoGLRenderAction * action);

protected:
  SoX3DBackgroundNode(void);
  virtual ~SoX3DBackgroundNode();

  enum Side { FRONT, BACK, LEFT, RIGHT, TOP, BOTTOM };

  virtual void renderImages(SoGLRenderAction * action);
  void renderSide(SoGLRenderAction * action, const Side side, SoNode * texture);
};

#endif // !COIN_SOX3DBACKGROUNDNODE_H
