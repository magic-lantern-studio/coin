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
