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

#ifndef COIN_SOX3DGLSLPROGRAMP_H
#define COIN_SOX3DGLSLPROGRAMP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <map>
#include <string>
#include <vector>

#include <Inventor/SbBasic.h>

#include "x3d/SoX3DShaderSourceP.h"

class SoField;
class SoGLRenderAction;
class SoNode;
class SoShaderProgram;
class SoState;
struct cc_glglue;

// A shader in the language of OpenGL. It is compiled and linked by an SoShaderProgram.
// This finds out whether that worked, and sets the uniform variables.
class SoX3DGLSLProgram {
public:
  SoX3DGLSLProgram(void) : node(NULL), numparts(0), vertex(FALSE), fragment(FALSE) { }
  ~SoX3DGLSLProgram();

  void setSources(const SoX3DShaderSources & sources);
  // Uses the program from here on. Returns FALSE if it has errors, or is not supported
  // by OpenGL. Then the state is not changed.
  SbBool enable(SoGLRenderAction * action, SoNode * user);
  // Sets the variables with the same names as the fields. This must follow enable().
  void setUniforms(SoGLRenderAction * action, SoNode * user, const SoX3DShaderFields & fields);

  SbBool hasVertexPart(void) const { return this->vertex; }
  SbBool hasFragmentPart(void) const { return this->fragment; }

private:
  SoX3DGLSLProgram(const SoX3DGLSLProgram &); // not implemented
  SoX3DGLSLProgram & operator=(const SoX3DGLSLProgram &);

  struct Uniform {
    std::string name;
    int location;
    int size;
    unsigned int type;
    SbBool warned;
  };
  // What is different for each OpenGL context.
  struct Context {
    Context(void) : handle(0), ok(FALSE) { }
    unsigned int handle;
    SbBool ok;
    std::vector<Uniform> uniforms;
  };
  void inspect(const cc_glglue * glue, Context & context);
  SbBool setValue(const cc_glglue * glue, const Uniform & uniform, const SoField & value, const char * type);

  SoShaderProgram * node;
  int numparts;
  SbBool vertex, fragment;
  std::map<unsigned int, Context> contexts;
};

#endif // !COIN_SOX3DGLSLPROGRAMP_H
