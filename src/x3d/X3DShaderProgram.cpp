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
  \class SoX3DShaderProgram SoX3DShaderProgram.h Inventor/X3Dnodes/SoX3DShaderProgram.h
  \brief The SoX3DShaderProgram class is the X3D ShaderProgram node.

  \ingroup coin_X3Dnodes

  The source code of one part of an SoX3DProgramShader. Each node can have fields for the
  uniform variables of the shader, see addField(). See ISO/IEC 19775-1, 31.4.8.
*/

/*!
  \var SoSFNode SoX3DShaderProgram::metadata
  Information about the node.
*/

/*!
  \var SoSFString SoX3DShaderProgram::type
  "VERTEX" or "FRAGMENT".
*/

/*!
  \var SoMFString SoX3DShaderProgram::url
  The source code, or the name of a file with it. If there are several, the first one
  which can be read is used.
*/

#include <Inventor/X3Dnodes/SoX3DShaderProgram.h>

#include <Inventor/misc/SoNotification.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DShaderSourceP.h"
#include "x3d/SoX3DUserFieldsP.h"

#define PRIVATE(obj) ((obj)->pimpl)

SO_X3D_USER_FIELDS_NODE_SOURCE(SoX3DShaderProgram)

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DShaderProgram::initClass(void)
{
  SO_X3D_USER_FIELDS_NODE_INIT_CLASS(SoX3DShaderProgram, "X3DShaderProgram");
}

/*!
  \fn SoType SoX3DShaderProgram::getClassTypeId(void)
  Returns the type of this class.
*/

/*!
  Constructor.
*/
SoX3DShaderProgram::SoX3DShaderProgram(void)
{
  PRIVATE(this) = new SoX3DShaderSource;
  this->isBuiltIn = TRUE;
  this->type.setValue("VERTEX");
  this->userfields = new SoX3DUserFields(this);
  this->userfields->addStandard(this->metadata, "metadata", SoX3DTypeInfo::INPUT_OUTPUT);
  this->userfields->addStandard(this->type, "type", SoX3DTypeInfo::INITIALIZE_ONLY);
  this->userfields->addStandard(this->url, "url", SoX3DTypeInfo::INPUT_OUTPUT);
}

/*!
  Destructor.
*/
SoX3DShaderProgram::~SoX3DShaderProgram()
{
  SoX3DShaderSource * source = PRIVATE(this);
  PRIVATE(this) = NULL;
  delete source;
  SoX3DUserFields * fields = this->userfields;
  this->userfields = NULL;
  delete fields;
}

/*!
  Adds a field with a \a type such as "SFVec3f". Returns \c NULL if there is no such
  type, or there is already a field with the \a name.

  The value is used for the uniform variable of the shader with
  the same name, if it has one.
*/
SoField *
SoX3DShaderProgram::addField(const SoX3DTypeInfo::AccessType access, const char * type, const char * name)
{
  return this->userfields->add(access, type, name);
}

/*!
  \fn int SoX3DShaderProgram::getNumUserFields(void) const
  Returns how many fields have been added to this node.
*/

/*!
  \fn const SoX3DTypeInfo::FieldInfo * SoX3DShaderProgram::getUserField(const int index) const
  Returns one of the fields which have been added.
*/

/*!
  \fn const SoX3DTypeInfo::FieldInfo * SoX3DShaderProgram::findUserField(const char * name) const
  Returns the field with the \a name, or \c NULL if none has been added.
*/

/*!
  Returns the source code. The file is read if necessary. Returns an empty string if
  there is none.
*/
const SbString &
SoX3DShaderProgram::getSource(void)
{
  return PRIVATE(this)->get(this->url);
}

// Doc in parent
SbBool
SoX3DShaderProgram::readInstance(SoInput * in, unsigned short flags)
{
  PRIVATE(this)->directories = SoX3DUrl::getInputDirectories();
  return inherited::readInstance(in, flags);
}

// Doc in parent
void
SoX3DShaderProgram::notify(SoNotList * list)
{
  if (PRIVATE(this) && list->getLastField() == &this->url) PRIVATE(this)->invalidate();
  inherited::notify(list);
}

// Doc in parent
void
SoX3DShaderProgram::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  this->userfields->add(*static_cast<const SoX3DShaderProgram *>(from)->userfields);
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->directories = PRIVATE(static_cast<const SoX3DShaderProgram *>(from))->directories;
  PRIVATE(this)->invalidate();
}

#undef PRIVATE

#endif // HAVE_X3D
