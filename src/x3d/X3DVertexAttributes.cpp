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

#include "x3d/SoX3DVertexAttributesP.h"

#include <Inventor/X3Dnodes/SoX3DFloatVertexAttribute.h>
#include <Inventor/X3Dnodes/SoX3DFogCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DMatrix3VertexAttribute.h>
#include <Inventor/X3Dnodes/SoX3DMatrix4VertexAttribute.h>
#include <Inventor/C/glue/gl.h>
#include <Inventor/elements/SoEnvironmentElement.h>
#include <Inventor/elements/SoGLCacheContextElement.h>
#include <Inventor/elements/SoGLShaderProgramElement.h>
#include <Inventor/fields/SoMFNode.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/nodes/SoNode.h>

#include "glue/glp.h"
#include "shaders/SoGLShaderProgram.h"

// These are part of OpenGL 1.4.
#ifndef GL_FOG_COORDINATE_SOURCE
#define GL_FOG_COORDINATE_SOURCE 0x8450
#endif // !GL_FOG_COORDINATE_SOURCE
#ifndef GL_FOG_COORDINATE
#define GL_FOG_COORDINATE 0x8451
#endif // !GL_FOG_COORDINATE
#ifndef GL_FRAGMENT_DEPTH
#define GL_FRAGMENT_DEPTH 0x8452
#endif // !GL_FRAGMENT_DEPTH

typedef void (APIENTRY FogCoordFunc)(GLfloat);

SoX3DVertexAttributes::SoX3DVertexAttributes(SoState * state, const SoNode * geometry)
  : glue(NULL), replaced(FALSE), depths(NULL), numdepths(0), visibility(0.0f), sendfog(NULL)
{
  this->setupAttributes(state, geometry);
  this->setupFog(state, geometry);
}

SoX3DVertexAttributes::~SoX3DVertexAttributes()
{
  if (this->depths) glFogi(GL_FOG_COORDINATE_SOURCE, GL_FRAGMENT_DEPTH);
}

void
SoX3DVertexAttributes::setupFog(SoState * state, const SoNode * geometry)
{
  const SoField * field = geometry->getField("fogCoord");
  const SoNode * node = field && field->isOfType(SoSFNode::getClassTypeId()) ? static_cast<const SoSFNode *>(field)->getValue() : NULL;
  if (!node || !node->isOfType(SoX3DFogCoordinate::getClassTypeId())) return;
  const SoMFFloat & depth = static_cast<const SoX3DFogCoordinate *>(node)->depth;
  // The fog is that of SoX3DFog and SoX3DLocalFog, which always have a visibility.
  if (depth.getNum() == 0 || SoEnvironmentElement::getFogType(state) == SoEnvironmentElement::NONE) return;
  this->visibility = SoEnvironmentElement::getFogVisibility(state);
  if (!(this->visibility > 0.0f)) return;
  const cc_glglue * gl = cc_glglue_instance(SoGLCacheContextElement::get(state));
  this->sendfog = cc_glglue_glversion_matches_at_least(gl, 1, 4, 0) ? cc_glglue_getprocaddress(gl, "glFogCoordf") : NULL;
  if (!this->sendfog) return;
  this->depths = depth.getValues(0);
  this->numdepths = depth.getNum();
  glFogi(GL_FOG_COORDINATE_SOURCE, GL_FOG_COORDINATE);
}

void
SoX3DVertexAttributes::setupAttributes(SoState * state, const SoNode * geometry)
{
  const SoField * field = geometry->getField("attrib");
  const SoMFNode * nodes = field && field->isOfType(SoMFNode::getClassTypeId()) ? static_cast<const SoMFNode *>(field) : NULL;
  if (!nodes || nodes->getNum() == 0) return;
  SoGLShaderProgram * program = SoGLShaderProgramElement::get(state);
  if (!program || !program->isEnabled()) return;
  const COIN_GLhandle handle = COIN_GLhandle(program->getGLSLShaderProgramHandle(state));
  if (!handle) return;
  this->glue = cc_glglue_instance(SoGLCacheContextElement::get(state));
  if (!this->glue->glGetAttribLocationARB || !this->glue->glVertexAttrib4fvARB) return;

  for (int i = 0; i < nodes->getNum(); i++) {
    const SoNode * node = (*nodes)[i];
    if (!node || !node->isOfType(SoX3DVertexAttributeNode::getClassTypeId())) continue;
    const SbString & name = static_cast<const SoX3DVertexAttributeNode *>(node)->name.getValue();
    const int location = name.getLength() > 0 ? this->glue->glGetAttribLocationARB(handle, name.getString()) : -1;
    if (location < 0) continue; // the shader does not use it

    Attribute attribute = { location, NULL, 0, 0, 0 };
    int rows = 1;
    if (node->isOfType(SoX3DFloatVertexAttribute::getClassTypeId())) {
      const SoX3DFloatVertexAttribute * floats = static_cast<const SoX3DFloatVertexAttribute *>(node);
      const int width = floats->numComponents.getValue();
      if (width < 1 || width > 4) continue;
      attribute.width = attribute.stride = width;
      attribute.num = floats->value.getNum() / width;
      if (attribute.num > 0) attribute.values = floats->value.getValues(0);
    }
    else if (node->isOfType(SoX3DMatrix3VertexAttribute::getClassTypeId())) {
      const SoMFMatrix3f & value = static_cast<const SoX3DMatrix3VertexAttribute *>(node)->value;
      attribute.width = rows = 3;
      attribute.stride = 9;
      attribute.num = value.getNum();
      if (attribute.num > 0) attribute.values = reinterpret_cast<const float *>(value.getValues(0));
    }
    else if (node->isOfType(SoX3DMatrix4VertexAttribute::getClassTypeId())) {
      const SoMFMatrix & value = static_cast<const SoX3DMatrix4VertexAttribute *>(node)->value;
      attribute.width = rows = 4;
      attribute.stride = 16;
      attribute.num = value.getNum();
      if (attribute.num > 0) attribute.values = reinterpret_cast<const float *>(value.getValues(0));
    }
    if (!attribute.values) continue;
    for (int j = 0; j < rows; j++) {
      this->attributes.push_back(attribute);
      // Setting the attribute 0 is the same as setting the vertex, so it must be last.
      if (attribute.location == 0) {
        this->replaced = TRUE;
        std::swap(this->attributes.front(), this->attributes.back());
      }
      attribute.location++;
      attribute.values += attribute.width;
    }
  }
}

void
SoX3DVertexAttributes::sendValue(const Attribute & attribute, const int index) const
{
  float value[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
  if (index >= 0 && index < attribute.num) {
    const float * values = attribute.values + size_t(index) * attribute.stride;
    for (int i = 0; i < attribute.width; i++) value[i] = values[i];
  }
  this->glue->glVertexAttrib4fvARB(attribute.location, value);
}

void
SoX3DVertexAttributes::send(const int index, const SbVec3f & point) const
{
  if (this->depths) {
    const float depth = this->depths[SbClamp(index, 0, this->numdepths - 1)];
    reinterpret_cast<FogCoordFunc *>(this->sendfog)(SbClamp(depth, 0.0f, 1.0f) * this->visibility);
  }
  for (size_t i = this->attributes.size(); i > (this->replaced ? 1 : 0); i--) this->sendValue(this->attributes[i - 1], index);
  if (this->replaced) this->sendValue(this->attributes[0], index);
  else glVertex3fv(point.getValue());
}

#endif // HAVE_X3D
