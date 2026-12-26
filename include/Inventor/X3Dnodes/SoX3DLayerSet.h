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

#ifndef COIN_SOX3DLAYERSET_H
#define COIN_SOX3DLAYERSET_H

#include <Inventor/fields/SoMFInt32.h>
#include <Inventor/fields/SoMFNode.h>
#include <Inventor/fields/SoSFInt32.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoSubNode.h>

class SoX3DLayerSetP;

class COIN_DLL_API SoX3DLayerSet : public SoSeparator {
  typedef SoSeparator inherited;
  SO_NODE_HEADER(SoX3DLayerSet);

public:
  static void initClass(void);
  SoX3DLayerSet(void);

  SoSFNode metadata;
  SoSFInt32 activeLayer;
  SoMFNode layers;
  SoMFInt32 order;

  SoChildList * getChildren(void) const override;

  void doAction(SoAction * action) override;
  void audioRender(SoAudioRenderAction * action) override;
  void callback(SoCallbackAction * action) override;
  void getBoundingBox(SoGetBoundingBoxAction * action) override;
  void getMatrix(SoGetMatrixAction * action) override;
  void getPrimitiveCount(SoGetPrimitiveCountAction * action) override;
  void GLRenderBelowPath(SoGLRenderAction * action) override;
  void GLRenderInPath(SoGLRenderAction * action) override;
  void handleEvent(SoHandleEventAction * action) override;
  void rayPick(SoRayPickAction * action) override;
  void write(SoWriteAction * action) override;
  void addWriteReference(SoOutput * out, SbBool isfromfield = FALSE) override;
  void notify(SoNotList * list) override;

protected:
  virtual ~SoX3DLayerSet();

  SbBool readInstance(SoInput * in, unsigned short flags) override;
  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  SbBool traverseCurrent(SoAction * action);

  SoX3DLayerSetP * pimpl;
};

#endif // !COIN_SOX3DLAYERSET_H
