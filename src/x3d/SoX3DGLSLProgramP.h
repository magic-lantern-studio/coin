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
