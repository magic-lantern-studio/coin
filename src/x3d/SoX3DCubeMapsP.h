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
