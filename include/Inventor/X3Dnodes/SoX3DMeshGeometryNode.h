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

#ifndef COIN_SOX3DMESHGEOMETRYNODE_H
#define COIN_SOX3DMESHGEOMETRYNODE_H

#include <Inventor/X3Dnodes/SoX3DGeometryNode.h>

class SoX3DMeshGeometryNodeP;
class SoX3DMesh;

class COIN_DLL_API SoX3DMeshGeometryNode : public SoX3DGeometryNode {
  typedef SoX3DGeometryNode inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DMeshGeometryNode);

public:
  static void initClass(void);

  void GLRender(SoGLRenderAction * action) override;
  void getPrimitiveCount(SoGetPrimitiveCountAction * action) override;
  void callback(SoCallbackAction * action) override;
  void rayPick(SoRayPickAction * action) override;
  void notify(SoNotList * list) override;

protected:
  struct Properties {
    SoNode * coord;
    SoNode * color;
    SoNode * normal;
    SoNode * texcoord;
    SbBool ccw;
    SbBool solid;
  };

  SoX3DMeshGeometryNode(void);
  virtual ~SoX3DMeshGeometryNode();

  virtual void getProperties(Properties & properties) = 0;
  virtual void createFaces(SoX3DMesh & mesh) = 0;
  void invalidateMesh(void);

  void generatePrimitives(SoAction * action) override;
  void computeBBox(SoAction * action, SbBox3f & box, SbVec3f & center) override;

private:
  friend class SoX3DMeshGeometryNodeP;
  const SoX3DMesh & getMesh(void);
  SbBool traverseProperties(SoAction * action);
  void setupTextureCoordinates(SoAction * action, const SoX3DMesh & mesh);

  SoX3DMeshGeometryNodeP * pimpl;
};

#endif // !COIN_SOX3DMESHGEOMETRYNODE_H
