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
  \class SoX3DComposedShader SoX3DComposedShader.h Inventor/X3Dnodes/SoX3DComposedShader.h
  \brief The SoX3DComposedShader class is the X3D ComposedShader node.

  \ingroup coin_X3Dnodes

  A shader which consists of SoX3DShaderPart nodes. Each node can have fields for the
  uniform variables of the shader, see addField(). See ISO/IEC 19775-1, 31.4.1 and
  annex I.
*/

/*!
  \var SoMFNode SoX3DComposedShader::parts
  The parts, as SoX3DShaderPart nodes.
*/

#include <Inventor/X3Dnodes/SoX3DComposedShader.h>

#include <Inventor/X3Dnodes/SoX3DShaderPart.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DShaderSourceP.h"
#include "x3d/SoX3DUserFieldsP.h"

SO_X3D_USER_FIELDS_NODE_SOURCE(SoX3DComposedShader)

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DComposedShader::initClass(void)
{
  SO_X3D_USER_FIELDS_NODE_INIT_CLASS(SoX3DComposedShader, "X3DComposedShader");
}

/*!
  \fn SoType SoX3DComposedShader::getClassTypeId(void)
  Returns the type of this class.
*/

/*!
  Constructor.
*/
SoX3DComposedShader::SoX3DComposedShader(void)
{
  this->isBuiltIn = TRUE;
  this->userfields = new SoX3DUserFields(this, inherited::getFieldData());
  this->userfields->addStandard(this->parts, "parts", SoX3DTypeInfo::INPUT_OUTPUT);
}

/*!
  Destructor.
*/
SoX3DComposedShader::~SoX3DComposedShader()
{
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
SoX3DComposedShader::addField(const SoX3DTypeInfo::AccessType access, const char * type, const char * name)
{
  return this->userfields->add(access, type, name);
}

/*!
  \fn int SoX3DComposedShader::getNumUserFields(void) const
  Returns how many fields have been added to this node.
*/

/*!
  \fn const SoX3DTypeInfo::FieldInfo * SoX3DComposedShader::getUserField(const int index) const
  Returns one of the fields which have been added.
*/

/*!
  \fn const SoX3DTypeInfo::FieldInfo * SoX3DComposedShader::findUserField(const char * name) const
  Returns the field with the \a name, or \c NULL if none has been added.
*/

// Doc in parent
SbBool
SoX3DComposedShader::getSources(SoX3DShaderSources & sources)
{
  SbBool complete = TRUE;
  for (int i = 0; i < this->parts.getNum(); i++) {
    SoNode * node = this->parts[i];
    if (!node || !node->isOfType(SoX3DShaderPart::getClassTypeId())) continue;
    SoX3DShaderPart * part = static_cast<SoX3DShaderPart *>(node);
    if (!sources.add(part->type, part->getSource())) complete = FALSE;
  }
  return complete;
}

// Doc in parent
void
SoX3DComposedShader::getUniforms(std::vector<const SoX3DUserFields *> & fields) const
{
  fields.push_back(this->userfields);
}

// Doc in parent
void
SoX3DComposedShader::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  this->userfields->add(*static_cast<const SoX3DComposedShader *>(from)->userfields);
  inherited::copyContents(from, copyconnections);
}

#endif // HAVE_X3D
