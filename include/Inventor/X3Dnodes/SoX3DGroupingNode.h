/**************************************************************************\
 * Copyright (c) Kongsberg Oil & Gas Technologies AS
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *
 * Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the following disclaimer.
 *
 * Redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the distribution.
 *
 * Neither the name of the copyright holder nor the names of its
 * contributors may be used to endorse or promote products derived from
 * this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
\**************************************************************************/

#ifndef COIN_SOX3DGROUPINGNODE_H
#define COIN_SOX3DGROUPINGNODE_H

#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/fields/SoMFNode.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFVec3f.h>

class SoSensor;
class SoX3DGroupingNodeP;

class COIN_DLL_API SoX3DGroupingNode : public SoSeparator {
  typedef SoSeparator inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DGroupingNode);

public:
  static void initClass(void);

  SoSFNode metadata;
  SoMFNode addChildren;
  SoMFNode removeChildren;
  SoMFNode children;
  SoSFVec3f bboxCenter;
  SoSFVec3f bboxSize;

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
  void write(SoWriteAction * action) override;
  void addWriteReference(SoOutput * out, SbBool isfromfield = FALSE) override;
  void notify(SoNotList * list) override;

protected:
  SoX3DGroupingNode(void);
  virtual ~SoX3DGroupingNode();

  SbBool readInstance(SoInput * in, unsigned short flags) override;
  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  static void addChildrenCB(void * closure, SoSensor * sensor);
  static void removeChildrenCB(void * closure, SoSensor * sensor);

  SoX3DGroupingNodeP * pimpl;
};

#endif // !COIN_SOX3DGROUPINGNODE_H
