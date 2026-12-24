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

#ifndef COIN_SOX3DUNLITGEOMETRYNODE_H
#define COIN_SOX3DUNLITGEOMETRYNODE_H

#include <Inventor/X3Dnodes/SoX3DGeometryNode.h>
#include <Inventor/fields/SoMFNode.h>
#include <Inventor/fields/SoSFNode.h>

class SoX3DUnlitGeometryNodeP;
class SoX3DPolylines;

class COIN_DLL_API SoX3DUnlitGeometryNode : public SoX3DGeometryNode {
  typedef SoX3DGeometryNode inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DUnlitGeometryNode);

public:
  static void initClass(void);

  SoMFNode attrib;
  SoSFNode color;
  SoSFNode coord;
  SoSFNode fogCoord;

  void GLRender(SoGLRenderAction * action) override;
  void getPrimitiveCount(SoGetPrimitiveCountAction * action) override;
  void callback(SoCallbackAction * action) override;
  void getBoundingBox(SoGetBoundingBoxAction * action) override;
  void notify(SoNotList * list) override;

protected:
  SoX3DUnlitGeometryNode(void);
  virtual ~SoX3DUnlitGeometryNode();

  virtual void createLines(SoX3DPolylines & lines) = 0;
  virtual SbBool isPoints(void) const;

  void generatePrimitives(SoAction * action) override;
  void computeBBox(SoAction * action, SbBox3f & box, SbVec3f & center) override;

private:
  const SoX3DPolylines & getLines(void);
  void setupState(SoAction * action);

  SoX3DUnlitGeometryNodeP * pimpl;
};

#endif // !COIN_SOX3DUNLITGEOMETRYNODE_H
