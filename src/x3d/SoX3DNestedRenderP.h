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

#ifndef COIN_SOX3DNESTEDRENDERP_H
#define COIN_SOX3DNESTEDRENDERP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <Inventor/C/glue/gl.h>
#include <Inventor/SbBasic.h>
#include <Inventor/system/gl.h>

#include "glue/glp.h"

// Everything in OpenGL which another action changes. This restores it.
class SoX3DNestedRender {
public:
  SoX3DNestedRender(const cc_glglue * glueptr) : glue(glueptr), framebuffer(0) {
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glPushClientAttrib(GL_CLIENT_ALL_ATTRIB_BITS);
    if (this->glue->has_fbo) glGetIntegerv(GL_FRAMEBUFFER_BINDING_EXT, &this->framebuffer);
    glGetFloatv(GL_PROJECTION_MATRIX, this->projection);
    glGetFloatv(GL_MODELVIEW_MATRIX, this->modelview);
  }
  ~SoX3DNestedRender() {
    if (this->glue->has_fbo) cc_glglue_glBindFramebuffer(this->glue, GL_FRAMEBUFFER_EXT, GLuint(this->framebuffer));
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(this->projection);
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(this->modelview);
    glPopClientAttrib();
    glPopAttrib(); // this also restores the matrix mode
  }
  // What an action expects at the start.
  static void reset(const cc_glglue * glue) {
    GLint numlights = 0, numplanes = 0;
    glGetIntegerv(GL_MAX_LIGHTS, &numlights);
    glGetIntegerv(GL_MAX_CLIP_PLANES, &numplanes);
    for (GLint i = 0; i < numlights; i++) glDisable(GLenum(GL_LIGHT0 + i));
    for (GLint i = 0; i < numplanes; i++) glDisable(GLenum(GL_CLIP_PLANE0 + i));
    static const GLenum others[] = { GL_FOG, GL_BLEND, GL_ALPHA_TEST, GL_SCISSOR_TEST, GL_STENCIL_TEST, GL_POLYGON_STIPPLE, GL_CULL_FACE };
    for (size_t i = 0; i < sizeof(others) / sizeof(others[0]); i++) glDisable(others[i]);
    static const GLenum targets[] = { GL_TEXTURE_2D, GL_TEXTURE_3D, GL_TEXTURE_CUBE_MAP, GL_TEXTURE_GEN_S, GL_TEXTURE_GEN_T, GL_TEXTURE_GEN_R, GL_TEXTURE_GEN_Q };
    const int numunits = cc_glglue_max_texture_units(glue);
    for (int unit = numunits - 1; unit >= 0; unit--) {
      // OpenGL 1.1, as on Windows without a driver, does not have this function.
      if (numunits > 1) cc_glglue_glActiveTexture(glue, GLenum(GL_TEXTURE0 + unit));
      for (size_t i = 0; i < sizeof(targets) / sizeof(targets[0]); i++) glDisable(targets[i]);
    }
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glDepthRange(0.0, 1.0);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
  }

private:
  SoX3DNestedRender(const SoX3DNestedRender &); // not implemented
  SoX3DNestedRender & operator=(const SoX3DNestedRender &);
  const cc_glglue * glue;
  GLint framebuffer;
  GLfloat projection[16], modelview[16];
};

#endif // !COIN_SOX3DNESTEDRENDERP_H
