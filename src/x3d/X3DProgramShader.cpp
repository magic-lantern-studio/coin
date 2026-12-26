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
