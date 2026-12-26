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

#ifndef COIN_SOX3DCHILDRENNODE_H
#define COIN_SOX3DCHILDRENNODE_H

#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/fields/SoMFNode.h>
#include <Inventor/fields/SoSFNode.h>

class SoX3DChildrenNodeP;

class COIN_DLL_API SoX3DChildrenNode : public SoSeparator {
  typedef SoSeparator inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DChildrenNode);

public:
  static void initClass(void);

  SoSFNode metadata;
  SoMFNode children;

  void addChild(SoNode * child) override;
  void insertChild(SoNode * child, int newchildindex) override;
  SoNode * getChild(int index) const override;
  int findChild(const SoNode * child) const override;
  int getNumChildren(void) const override;
  void removeChild(int childindex) override;
  void removeChild(SoNode * child) override;
  void removeAllChildren(void) override;
  void replaceChild(int index, SoNode * newchild) override;
  void replaceChild(SoNode * oldchild, SoNode * newchild) override;
  SoChildList * getChildren(void) const override;

  void callback(SoCallbackAction * action) override;
  void GLRenderBelowPath(SoGLRenderAction * action) override;
  void GLRenderInPath(SoGLRenderAction * action) override;
  void getMatrix(SoGetMatrixAction * action) override;
  void rayPick(SoRayPickAction * action) override;
  void write(SoWriteAction * action) override;
  void addWriteReference(SoOutput * out, SbBool isfromfield = FALSE) override;
  void notify(SoNotList * list) override;

protected:
  SoX3DChildrenNode(void);
  virtual ~SoX3DChildrenNode();

  SbBool readInstance(SoInput * in, unsigned short flags) override;
  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  template <class Action> void addScoped(Action * action, void (SoNode::*method)(Action *));

  SoX3DChildrenNodeP * pimpl;
};

#endif // !COIN_SOX3DCHILDRENNODE_H
