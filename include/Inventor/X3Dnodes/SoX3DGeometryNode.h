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

#ifndef COIN_SOX3DGEOMETRYNODE_H
#define COIN_SOX3DGEOMETRYNODE_H

#include <Inventor/nodes/SoShape.h>
#include <Inventor/fields/SoSFNode.h>

class SoX3DGeometryNodeP;

class COIN_DLL_API SoX3DGeometryNode : public SoShape {
  typedef SoShape inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DGeometryNode);

public:
  static void initClass(void);

  SoSFNode metadata;

protected:
  SoX3DGeometryNode(void);
  virtual ~SoX3DGeometryNode();

  void setupShapeHints(SoState * state, const SbBool ccw, const SbBool solid);
  SbBool shouldGLRender(SoGLRenderAction * action) override;
  void setupTextures3(SoGLRenderAction * action);
  void setupTexture3(SoAction * action, const int unit, const SbBool useopengl);

private:
  SoX3DGeometryNodeP * pimpl;
};

#endif // !COIN_SOX3DGEOMETRYNODE_H
