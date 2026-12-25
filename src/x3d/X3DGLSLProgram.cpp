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

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif // HAVE_CONFIG_H

#ifdef HAVE_X3D

#include "x3d/SoX3DGLSLProgramP.h"

#include <algorithm>
#include <cstring>

#include <Inventor/X3Dnodes/SoX3DEnvironmentTextureNode.h>
#include <Inventor/X3Dnodes/SoX3DTexture2DNode.h>
#include <Inventor/X3Dnodes/SoX3DTexture3DNode.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoGLCacheContextElement.h>
#include <Inventor/elements/SoGLShaderProgramElement.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/fields/SoMFNode.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/misc/SoGLDriverDatabase.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/nodes/SoFragmentShader.h>
#include <Inventor/nodes/SoShaderProgram.h>
#include <Inventor/nodes/SoVertexShader.h>

#include "glue/glp.h"
#include "shaders/SoGLShaderProgram.h"
#include "x3d/SoX3DFieldValueP.h"
#include "x3d/SoX3DTextureUnitsP.h"
#include "x3d/SoX3DUserFieldsP.h"

static SbBool
is_sampler(const GLenum type)
{
  return type == GL_SAMPLER_2D_ARB || type == GL_SAMPLER_3D_ARB || type == GL_SAMPLER_CUBE_ARB;
}

SoX3DGLSLProgram::~SoX3DGLSLProgram()
{
  if (this->node) this->node->unref();
}

void
SoX3DGLSLProgram::setSources(const SoX3DShaderSources & sources)
{
  // The nodes keep the compiled shaders, so others are used for other code.
  if (this->node) this->node->unref();
  this->node = new SoShaderProgram;
  this->node->ref();
  this->contexts.clear();
  this->vertex = this->fragment = FALSE;
  this->numparts = int(sources.parts.size());
  for (int i = 0; i < this->numparts; i++) {
    const SoX3DShaderSources::Part & part = sources.parts[i];
    SoShaderObject * shader = part.fragment ? static_cast<SoShaderObject *>(new SoFragmentShader) : new SoVertexShader;
    shader->sourceType = SoShaderObject::GLSL_PROGRAM;
    shader->sourceProgram = part.code;
    this->node->shaderObject.set1Value(i, shader);
    (part.fragment ? this->fragment : this->vertex) = TRUE;
  }
}

SbBool
SoX3DGLSLProgram::enable(SoGLRenderAction * action, SoNode * user)
{
  SoState * state = action->getState();
  const cc_glglue * glue = cc_glglue_instance(SoGLCacheContextElement::get(state));
  if (!SoGLDriverDatabase::isSupported(glue, SO_GL_ARB_SHADER_OBJECT)) {
    SoDebugError::postWarning("SoX3DGLSLProgram", "OpenGL does not support shaders here.");
    return FALSE;
  }
  // The application can use a program for everything.
  SoGLShaderProgram * previous = SoGLShaderProgramElement::get(state);
  const SbBool enabled = previous && previous->isEnabled();

  this->node->GLRender(action);
  SoGLShaderProgram * program = SoGLShaderProgramElement::get(state);
  Context & context = this->contexts[glue->contextid];
  const unsigned int handle = program ? program->getGLSLShaderProgramHandle(state) : 0;
  if (handle != context.handle) {
    context = Context();
    context.handle = handle;
    this->inspect(glue, context);
  }
  if (!context.ok) {
    SoGLShaderProgramElement::set(state, user, previous);
    if (enabled) SoGLShaderProgramElement::enable(state, TRUE);
  }
  return context.ok;
}

// Coin has reported the errors from compiling, but not those from linking.
void
SoX3DGLSLProgram::inspect(const cc_glglue * glue, Context & context)
{
  const COIN_GLhandle handle = COIN_GLhandle(context.handle);
  GLint linked = 0, attached = 0, length = 0, num = 0;
  glue->glGetObjectParameterivARB(handle, GL_OBJECT_ATTACHED_OBJECTS_ARB, &attached);
  if (attached != this->numparts) return;
  glue->glGetObjectParameterivARB(handle, GL_OBJECT_LINK_STATUS_ARB, &linked);
  if (!linked) {
    glue->glGetObjectParameterivARB(handle, GL_OBJECT_INFO_LOG_LENGTH_ARB, &length);
    std::vector<COIN_GLchar> log(length + 1, '\0');
    if (length > 0) glue->glGetInfoLogARB(handle, length, NULL, &log[0]);
    SoDebugError::postWarning("SoX3DGLSLProgram", "The parts of the shader can not be linked: %s", &log[0]);
    return;
  }
  context.ok = TRUE;

  glue->glGetObjectParameterivARB(handle, GL_OBJECT_ACTIVE_UNIFORMS_ARB, &num);
  glue->glGetObjectParameterivARB(handle, GL_OBJECT_ACTIVE_UNIFORM_MAX_LENGTH_ARB, &length);
  std::vector<COIN_GLchar> name(length + 1, '\0');
  for (int i = 0; i < num; i++) {
    GLint size = 0;
    GLenum type = 0;
    glue->glGetActiveUniformARB(handle, i, length, NULL, &size, &type, &name[0]);
    Uniform uniform;
    uniform.name = &name[0];
    uniform.location = glue->glGetUniformLocationARB(handle, &name[0]);
    if (uniform.location < 0) continue; // one of those which OpenGL sets
    const size_t bracket = uniform.name.find('[');
    if (bracket != std::string::npos && uniform.name.substr(bracket) == "[0]") uniform.name.erase(bracket);
    uniform.size = size;
    uniform.type = type;
    uniform.warned = FALSE;
    context.uniforms.push_back(uniform);
  }
}

void
SoX3DGLSLProgram::setUniforms(SoGLRenderAction * action, SoNode * user, const SoX3DShaderFields & fields)
{
  SoState * state = action->getState();
  const cc_glglue * glue = cc_glglue_instance(SoGLCacheContextElement::get(state));
  const int unit = SoX3DTextureUnits::get(state);
  // The first one is only for the texture of the appearance.
  int next = std::max(SoX3DTextureUnits::getLast(state) + 1, 1);

  std::vector<Uniform> & uniforms = this->contexts[glue->contextid].uniforms;
  for (size_t i = 0; i < uniforms.size(); i++) {
    Uniform & uniform = uniforms[i];
    for (size_t j = 0; j < fields.size(); j++) {
      const int index = fields[j]->find(uniform.name.c_str());
      if (index < 0) continue;
      const SoField * field = fields[j]->getField(index);
      const SoX3DTypeInfo::FieldInfo * info = fields[j]->getInfo(index);
      // Before the first event, the value is the one in the shader.
      if (info->access == SoX3DTypeInfo::OUTPUT_ONLY || field->isDefault()) continue;

      SbBool ok = FALSE;
      if (field->isOfType(SoSFNode::getClassTypeId()) || field->isOfType(SoMFNode::getClassTypeId())) {
        std::vector<SoNode *> nodes;
        if (field->isOfType(SoSFNode::getClassTypeId())) nodes.push_back(static_cast<const SoSFNode *>(field)->getValue());
        else {
          const SoMFNode * values = static_cast<const SoMFNode *>(field);
          for (int k = 0; k < values->getNum(); k++) nodes.push_back((*values)[k]);
        }
        std::vector<GLint> units;
        ok = is_sampler(uniform.type);
        const SoType wanted = uniform.type == GL_SAMPLER_3D_ARB ? SoX3DTexture3DNode::getClassTypeId() :
          uniform.type == GL_SAMPLER_CUBE_ARB ? SoX3DEnvironmentTextureNode::getClassTypeId() : SoX3DTexture2DNode::getClassTypeId();
        for (size_t k = 0; ok && k < nodes.size() && int(k) < uniform.size; k++) {
          units.push_back(next);
          if (!nodes[k] || !nodes[k]->isOfType(wanted)) continue;
          SoX3DTextureUnits::set(state, user, next);
          nodes[k]->GLRender(action);
          next++;
        }
        if (!units.empty()) glue->glUniform1ivARB(uniform.location, GLsizei(units.size()), &units[0]);
      }
      else ok = this->setValue(glue, uniform, *field, info->type);
      if (!ok && !uniform.warned) {
        uniform.warned = TRUE;
        SoDebugError::postWarning("SoX3DGLSLProgram", "The variable %s of the shader has another type than the field, which is %s.",
                                  uniform.name.c_str(), info->type);
      }
    }
  }
  SoX3DTextureUnits::set(state, user, unit);
}

// Returns FALSE if the variable can not have such a value.
SbBool
SoX3DGLSLProgram::setValue(const cc_glglue * glue, const Uniform & uniform, const SoField & field, const char * type)
{
  enum Kind { NUMBERS, WHOLE, MATRICES };
  static const struct { GLenum type; Kind kind; int width; } types[] = {
    { GL_FLOAT, NUMBERS, 1 }, { GL_FLOAT_VEC2_ARB, NUMBERS, 2 }, { GL_FLOAT_VEC3_ARB, NUMBERS, 3 }, { GL_FLOAT_VEC4_ARB, NUMBERS, 4 },
    { GL_INT, WHOLE, 1 }, { GL_INT_VEC2_ARB, WHOLE, 2 }, { GL_INT_VEC3_ARB, WHOLE, 3 }, { GL_INT_VEC4_ARB, WHOLE, 4 },
    { GL_BOOL_ARB, WHOLE, 1 }, { GL_BOOL_VEC2_ARB, WHOLE, 2 }, { GL_BOOL_VEC3_ARB, WHOLE, 3 }, { GL_BOOL_VEC4_ARB, WHOLE, 4 },
    { GL_FLOAT_MAT3_ARB, MATRICES, 9 }, { GL_FLOAT_MAT4_ARB, MATRICES, 16 },
    // The number of a texture unit, for textures in a MultiTexture node.
    { GL_SAMPLER_2D_ARB, WHOLE, 1 }, { GL_SAMPLER_3D_ARB, WHOLE, 1 }, { GL_SAMPLER_CUBE_ARB, WHOLE, 1 }
  };
  const size_t numtypes = sizeof(types) / sizeof(types[0]);
  size_t found = 0;
  while (found < numtypes && types[found].type != uniform.type) found++;
  if (found == numtypes) return FALSE;
  if (is_sampler(uniform.type) && strcmp(type + 2, "Int32") != 0) return FALSE;

  const SoX3DFieldValue value(field, FALSE, 1.0, [](const std::string &) { });
  if (value.type == SoX3DFieldValue::STRINGS) return FALSE;
  const size_t width = types[found].width;
  const size_t given = value.image ? 1 : value.width;
  // The fourth component is the one for transparency.
  const SbBool iscolor = strcmp(type + 2, "Color") == 0 && width == 4;
  if (given != width && !iscolor) return FALSE;

  const size_t num = std::min(value.numbers.size() / given, size_t(uniform.size));
  if (num == 0) return TRUE;
  std::vector<GLfloat> numbers(num * width, 1.0f);
  std::vector<GLint> whole(types[found].kind == WHOLE ? num * width : 0, 1);
  for (size_t i = 0; i < num; i++) {
    for (size_t j = 0; j < given; j++) {
      const double number = value.numbers[i * given + j];
      if (whole.empty()) numbers[i * width + j] = GLfloat(number);
      else whole[i * width + j] = GLint(number);
    }
  }
  const GLint location = uniform.location;
  const GLsizei count = GLsizei(num);
  if (types[found].kind == MATRICES) {
    // Both have the translation in the last four numbers.
    if (width == 9) glue->glUniformMatrix3fvARB(location, count, GL_FALSE, &numbers[0]);
    else glue->glUniformMatrix4fvARB(location, count, GL_FALSE, &numbers[0]);
  }
  else if (types[found].kind == WHOLE) {
    switch (width) {
    case 1: glue->glUniform1ivARB(location, count, &whole[0]); break;
    case 2: glue->glUniform2ivARB(location, count, &whole[0]); break;
    case 3: glue->glUniform3ivARB(location, count, &whole[0]); break;
    default: glue->glUniform4ivARB(location, count, &whole[0]); break;
    }
  }
  else {
    switch (width) {
    case 1: glue->glUniform1fvARB(location, count, &numbers[0]); break;
    case 2: glue->glUniform2fvARB(location, count, &numbers[0]); break;
    case 3: glue->glUniform3fvARB(location, count, &numbers[0]); break;
    default: glue->glUniform4fvARB(location, count, &numbers[0]); break;
    }
  }
  return TRUE;
}

#endif // HAVE_X3D
