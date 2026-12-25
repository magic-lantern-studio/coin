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
    for (int unit = cc_glglue_max_texture_units(glue) - 1; unit >= 0; unit--) {
      cc_glglue_glActiveTexture(glue, GLenum(GL_TEXTURE0 + unit));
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
