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

#ifndef COIN_SOX3DHANIMHUMANOID_H
#define COIN_SOX3DHANIMHUMANOID_H

#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoSubNode.h>
#include <Inventor/fields/SoMFNode.h>
#include <Inventor/fields/SoMFString.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFRotation.h>
#include <Inventor/fields/SoSFString.h>
#include <Inventor/fields/SoSFVec3f.h>

class SbMatrix;
class SoX3DHAnimHumanoidP;

class COIN_DLL_API SoX3DHAnimHumanoid : public SoSeparator {
  typedef SoSeparator inherited;
  SO_NODE_HEADER(SoX3DHAnimHumanoid);

public:
  static void initClass(void);
  SoX3DHAnimHumanoid(void);

  SoSFNode metadata;
  SoSFVec3f bboxCenter;
  SoSFVec3f bboxSize;
  SoSFVec3f center;
  SoMFString info;
  SoMFNode joints;
  SoSFString name;
  SoSFRotation rotation;
  SoSFVec3f scale;
  SoSFRotation scaleOrientation;
  SoMFNode segments;
  SoMFNode sites;
  SoMFNode skeleton;
  SoMFNode skin;
  SoSFNode skinCoord;
  SoSFNode skinNormal;
  SoSFVec3f translation;
  SoSFString version;
  SoMFNode viewpoints;

  SoChildList * getChildren(void) const override;

  void doAction(SoAction * action) override;
  void callback(SoCallbackAction * action) override;
  void getBoundingBox(SoGetBoundingBoxAction * action) override;
  void rayPick(SoRayPickAction * action) override;
  void getPrimitiveCount(SoGetPrimitiveCountAction * action) override;
  void audioRender(SoAudioRenderAction * action) override;
  void GLRenderBelowPath(SoGLRenderAction * action) override;
  void GLRenderInPath(SoGLRenderAction * action) override;
  void getMatrix(SoGetMatrixAction * action) override;
  void write(SoWriteAction * action) override;
  void addWriteReference(SoOutput * out, SbBool isfromfield = FALSE) override;
  void notify(SoNotList * list) override;

protected:
  virtual ~SoX3DHAnimHumanoid();

  SbBool readInstance(SoInput * in, unsigned short flags) override;
  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  SbMatrix makeMatrix(void) const;
  void applyMatrix(SoState * state);

  SoX3DHAnimHumanoidP * pimpl;
};

#endif // !COIN_SOX3DHANIMHUMANOID_H
