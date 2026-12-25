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
  \class SoX3DPackagedShader SoX3DPackagedShader.h Inventor/X3Dnodes/SoX3DPackagedShader.h
  \brief The SoX3DPackagedShader class is the X3D PackagedShader node.

  \ingroup coin_X3Dnodes

  A shader in a single file, which contains all of its parts. There is no such format for
  OpenGL, so these shaders are never used. The node only exists so that files with it can
  be read and written. See ISO/IEC 19775-1, 31.4.5.
*/

/*!
  \var SoMFString SoX3DPackagedShader::url
  The file.
*/

#include <Inventor/X3Dnodes/SoX3DPackagedShader.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DUserFieldsP.h"

SO_X3D_USER_FIELDS_NODE_SOURCE(SoX3DPackagedShader)

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DPackagedShader::initClass(void)
{
  SO_X3D_USER_FIELDS_NODE_INIT_CLASS(SoX3DPackagedShader, "X3DPackagedShader");
}

/*!
  \fn SoType SoX3DPackagedShader::getClassTypeId(void)
  Returns the type of this class.
*/

/*!
  Constructor.
*/
SoX3DPackagedShader::SoX3DPackagedShader(void)
{
  this->isBuiltIn = TRUE;
  this->userfields = new SoX3DUserFields(this, inherited::getFieldData());
  this->userfields->addStandard(this->url, "url", SoX3DTypeInfo::INPUT_OUTPUT);
}

/*!
  Destructor.
*/
SoX3DPackagedShader::~SoX3DPackagedShader()
{
  SoX3DUserFields * fields = this->userfields;
  this->userfields = NULL;
  delete fields;
}

/*!
  Adds a field with a \a type such as "SFVec3f". Returns \c NULL if there is no such
  type, or there is already a field with the \a name.

  As the shader is not used, neither is the value.
*/
SoField *
SoX3DPackagedShader::addField(const SoX3DTypeInfo::AccessType access, const char * type, const char * name)
{
  return this->userfields->add(access, type, name);
}

/*!
  \fn int SoX3DPackagedShader::getNumUserFields(void) const
  Returns how many fields have been added to this node.
*/

/*!
  \fn const SoX3DTypeInfo::FieldInfo * SoX3DPackagedShader::getUserField(const int index) const
  Returns one of the fields which have been added.
*/

/*!
  \fn const SoX3DTypeInfo::FieldInfo * SoX3DPackagedShader::findUserField(const char * name) const
  Returns the field with the \a name, or \c NULL if none has been added.
*/

// Doc in parent
void
SoX3DPackagedShader::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  this->userfields->add(*static_cast<const SoX3DPackagedShader *>(from)->userfields);
  inherited::copyContents(from, copyconnections);
}

#endif // HAVE_X3D
