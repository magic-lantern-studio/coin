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
