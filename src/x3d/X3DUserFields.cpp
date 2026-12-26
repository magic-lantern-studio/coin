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

#include "x3d/SoX3DUserFieldsP.h"

#include <cstring>

#include <Inventor/X3Dnodes/SoX3DComposedShader.h>
#include <Inventor/X3Dnodes/SoX3DPackagedShader.h>
#include <Inventor/X3Dnodes/SoX3DScript.h>
#include <Inventor/X3Dnodes/SoX3DShaderProgram.h>
#include <Inventor/fields/SoField.h>

// Coin does not initialize the value of all types.
static void
init_value(SoField * field, const char * type)
{
  static const struct { const char * type, * value; } values[] = {
    { "SFBool", "FALSE" }, { "SFInt32", "0" }, { "SFFloat", "0" }, { "SFDouble", "0" }, { "SFTime", "0" },
    { "SFVec2f", "0 0" }, { "SFVec2d", "0 0" }, { "SFVec3f", "0 0 0" }, { "SFVec3d", "0 0 0" },
    { "SFVec4f", "0 0 0 1" }, { "SFVec4d", "0 0 0 1" }, { "SFColor", "0 0 0" }, { "SFColorRGBA", "0 0 0 0" },
    { "SFRotation", "0 0 1 0" }, { "SFImage", "0 0 0" },
    { "SFMatrix3f", "1 0 0 0 1 0 0 0 1" }, { "SFMatrix3d", "1 0 0 0 1 0 0 0 1" },
    { "SFMatrix4f", "1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1" }, { "SFMatrix4d", "1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1" }
  };
  for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++) {
    if (strcmp(type, values[i].type) == 0) (void) field->set(values[i].value);
  }
}

static int
get_field_type(const SoX3DTypeInfo::AccessType access)
{
  static const int types[] = {
    SoField::NORMAL_FIELD, SoField::EVENTIN_FIELD, SoField::EVENTOUT_FIELD, SoField::EXPOSED_FIELD
  };
  return types[access];
}

SoX3DUserFields::SoX3DUserFields(SoNode * node, const SoFieldData * inherited)
  : owner(node), data(inherited)
{
}

SoX3DUserFields::~SoX3DUserFields()
{
}

const SoX3DUserFields *
SoX3DUserFields::get(const SoNode * node)
{
  if (node->isOfType(SoX3DScript::getClassTypeId())) return static_cast<const SoX3DScript *>(node)->userfields;
  if (node->isOfType(SoX3DComposedShader::getClassTypeId())) return static_cast<const SoX3DComposedShader *>(node)->userfields;
  if (node->isOfType(SoX3DShaderProgram::getClassTypeId())) return static_cast<const SoX3DShaderProgram *>(node)->userfields;
  if (node->isOfType(SoX3DPackagedShader::getClassTypeId())) return static_cast<const SoX3DPackagedShader *>(node)->userfields;
  return NULL;
}

SoX3DUserFields *
SoX3DUserFields::get(SoNode * node)
{
  return const_cast<SoX3DUserFields *>(SoX3DUserFields::get(static_cast<const SoNode *>(node)));
}

void
SoX3DUserFields::addStandard(SoField & field, const char * name, const SoX3DTypeInfo::AccessType access)
{
  field.setDefault(TRUE);
  field.setFieldType(get_field_type(access));
  field.setContainer(this->owner);
  this->data.addField(this->owner, name, &field);
}

SoField *
SoX3DUserFields::add(const SoX3DTypeInfo::AccessType access, const char * type, const char * name)
{
  const std::string text = type;
  const SoType fieldtype = SoType::fromName(text == "SFMatrix4f" ? "SFMatrix" : text == "MFMatrix4f" ? "MFMatrix" : type);
  if (fieldtype.isBad() || !fieldtype.isDerivedFrom(SoField::getClassTypeId()) || !fieldtype.canCreateInstance() ||
      !*name || this->owner->getField(name)) return NULL;
  std::unique_ptr<Field> added(new Field);
  added->name = name;
  added->type = type;
  const SoX3DTypeInfo::FieldInfo info = {
    added->name.c_str(), added->type.c_str(), access, 1, NULL, NULL, NULL, FALSE, NULL, FALSE
  };
  added->info = info;
  SoField * field = static_cast<SoField *>(fieldtype.createInstance());
  added->field.reset(field);
  init_value(field, type);
  field->setDefault(TRUE);
  field->setFieldType(get_field_type(access));
  field->setContainer(this->owner);
  this->data.addField(this->owner, name, field);
  this->fields.push_back(std::move(added));
  return field;
}

void
SoX3DUserFields::add(const SoX3DUserFields & other)
{
  for (int i = 0; i < other.getNum(); i++) {
    const SoX3DTypeInfo::FieldInfo * info = other.getInfo(i);
    (void) this->add(info->access, info->type, info->name);
  }
}

int
SoX3DUserFields::find(const char * name) const
{
  for (size_t i = 0; i < this->fields.size(); i++) if (this->fields[i]->name == name) return int(i);
  return -1;
}

const SoX3DTypeInfo::FieldInfo *
SoX3DUserFields::findInfo(const char * name) const
{
  const int index = this->find(name);
  return index < 0 ? NULL : this->getInfo(index);
}

#endif // HAVE_X3D
