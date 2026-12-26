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
