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

#ifndef COIN_SOX3DTEXT_H
#define COIN_SOX3DTEXT_H

#include <Inventor/X3Dnodes/SoX3DMeshGeometryNode.h>
#include <Inventor/fields/SoMFFloat.h>
#include <Inventor/fields/SoMFString.h>
#include <Inventor/fields/SoMFVec2f.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFVec2f.h>
#include <Inventor/fields/SoSFVec3f.h>

class SoX3DTextP;

class COIN_DLL_API SoX3DText : public SoX3DMeshGeometryNode {
  typedef SoX3DMeshGeometryNode inherited;
  SO_NODE_HEADER(SoX3DText);

public:
  static void initClass(void);
  SoX3DText(void);

  SoSFNode fontStyle;
  SoMFFloat length;
  SoMFVec2f lineBounds;
  SoSFFloat maxExtent;
  SoSFVec3f origin;
  SoSFBool solid;
  SoMFString string;
  SoSFVec2f textBounds;

  void GLRender(SoGLRenderAction * action) override;
  void callback(SoCallbackAction * action) override;
  void rayPick(SoRayPickAction * action) override;
  void getPrimitiveCount(SoGetPrimitiveCountAction * action) override;
  void notify(SoNotList * list) override;

protected:
  virtual ~SoX3DText();

  void getProperties(Properties & properties) override;
  void createFaces(SoX3DMesh & mesh) override;
  void computeBBox(SoAction * action, SbBox3f & box, SbVec3f & center) override;
  SoDetail * createTriangleDetail(SoRayPickAction * action, const SoPrimitiveVertex * v1, const SoPrimitiveVertex * v2,
                                  const SoPrimitiveVertex * v3, SoPickedPoint * pp) override;

private:
  friend class SoX3DTextP;
  SoX3DTextP * pimpl;
};

#endif // !COIN_SOX3DTEXT_H
