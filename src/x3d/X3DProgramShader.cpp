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

/*!
  \class SoX3DProgramShader SoX3DProgramShader.h Inventor/X3Dnodes/SoX3DProgramShader.h
  \brief The SoX3DProgramShader class is the X3D ProgramShader node.

  \ingroup coin_X3Dnodes

  A shader which consists of SoX3DShaderProgram nodes. See ISO/IEC 19775-1, 31.4.6.

  The standard does not say how this works with GLSL. Coin links the programs like the
  parts of an SoX3DComposedShader, and uses the fields of all of them for its uniform
  variables.
*/

/*!
  \var SoMFNode SoX3DProgramShader::programs
  The programs, as SoX3DShaderProgram nodes.
*/

#include <Inventor/X3Dnodes/SoX3DProgramShader.h>

#include <Inventor/X3Dnodes/SoX3DShaderProgram.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DShaderSourceP.h"
#include "x3d/SoX3DUserFieldsP.h"

SO_NODE_SOURCE(SoX3DProgramShader);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DProgramShader::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DProgramShader);
}

/*!
  Constructor.
*/
SoX3DProgramShader::SoX3DProgramShader(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DProgramShader);
  SO_X3D_ADD_FIELDS_ProgramShader();
}

/*!
  Destructor.
*/
SoX3DProgramShader::~SoX3DProgramShader()
{
}

// Doc in parent
SbBool
SoX3DProgramShader::getSources(SoX3DShaderSources & sources)
{
  SbBool complete = TRUE;
  for (int i = 0; i < this->programs.getNum(); i++) {
    SoNode * node = this->programs[i];
    if (!node || !node->isOfType(SoX3DShaderProgram::getClassTypeId())) continue;
    SoX3DShaderProgram * program = static_cast<SoX3DShaderProgram *>(node);
    if (!sources.add(program->type, program->getSource())) complete = FALSE;
  }
  return complete;
}

// Doc in parent
void
SoX3DProgramShader::getUniforms(std::vector<const SoX3DUserFields *> & fields) const
{
  for (int i = 0; i < this->programs.getNum(); i++) {
    const SoNode * node = this->programs[i];
    if (node && node->isOfType(SoX3DShaderProgram::getClassTypeId())) fields.push_back(SoX3DUserFields::get(node));
  }
}

#endif // HAVE_X3D
