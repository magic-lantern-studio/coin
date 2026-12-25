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

#ifndef COIN_SOX3DCUBEMAPSP_H
#define COIN_SOX3DCUBEMAPSP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <Inventor/SbMatrix.h>

class SoGLRenderAction;
class SoNode;
class SoX3DGeneratedCubeMapTexture;

// Draws the images of SoX3DGeneratedCubeMapTexture nodes. These ask for it when they are
// used, and it is done at the end of the frame. All of this is for the current thread.
class SoX3DCubeMaps {
public:
  // For the time a scene is rendered. Scenes can be in others. Each layer of one which is drawn on
  // its own counts as an outermost scene.
  class Scope {
  public:
    Scope(SoNode * scene);
    ~Scope();
    // Draws what has been asked for if this is the outermost scene.
    void finish(SoGLRenderAction * action);
  private:
    Scope(const Scope &); // not implemented
    Scope & operator=(const Scope &);
    SoNode * scene;
    SbBool isoutermost;
  };

  // Whether the images are being drawn. This is not what the viewer sees, so there must not
  // be events for sensors.
  static SbBool isRendering(void);
  // Whether it is for this texture, or for one of those of an SoX3DMultiTexture node.
  static SbBool isFor(SoNode * texture);
  // The matrix is that of the shape.
  static void request(SoX3DGeneratedCubeMapTexture * node, const SbMatrix & matrix);
};

#endif // !COIN_SOX3DCUBEMAPSP_H
