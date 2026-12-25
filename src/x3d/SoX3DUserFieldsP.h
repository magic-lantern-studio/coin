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

#ifndef COIN_SOX3DUSERFIELDSP_H
#define COIN_SOX3DUSERFIELDSP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <memory>
#include <string>
#include <vector>

#include <Inventor/SoType.h>
#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>
#include <Inventor/fields/SoFieldData.h>
#include <Inventor/misc/SoNotification.h>
#include <Inventor/nodes/SoNode.h>

class SoField;

// The fields of nodes like Script which can have others than those of the class. Such
// a node has its own SoFieldData, which this contains.
class SoX3DUserFields {
public:
  // The data has the fields of the base class at first.
  SoX3DUserFields(SoNode * node, const SoFieldData * inherited = NULL);
  ~SoX3DUserFields();

  // Returns NULL for nodes which can not have such fields.
  static const SoX3DUserFields * get(const SoNode * node);
  static SoX3DUserFields * get(SoNode * node);

  // Adds one of the fields of the class.
  void addStandard(SoField & field, const char * name, const SoX3DTypeInfo::AccessType access);
  // Returns NULL if there is no such type, or a field with this name.
  SoField * add(const SoX3DTypeInfo::AccessType access, const char * type, const char * name);
  void add(const SoX3DUserFields & fields);

  int getNum(void) const { return int(this->fields.size()); }
  const SoX3DTypeInfo::FieldInfo * getInfo(const int index) const { return &this->fields[index]->info; }
  SoField * getField(const int index) const { return this->fields[index]->field.get(); }
  // Returns -1 if there is none.
  int find(const char * name) const;
  const SoX3DTypeInfo::FieldInfo * findInfo(const char * name) const;
  const SoFieldData * getData(void) const { return &this->data; }

private:
  SoX3DUserFields(const SoX3DUserFields &); // not implemented
  SoX3DUserFields & operator=(const SoX3DUserFields &);

  struct Field {
    std::string name, type;
    SoX3DTypeInfo::FieldInfo info; // this uses the strings
    std::unique_ptr<SoField> field;
  };
  SoNode * owner;
  SoFieldData data;
  std::vector<std::unique_ptr<Field> > fields;
};

// What SO_NODE_SOURCE() does for other nodes, and the functions which
// return the fields. The class has a member "userfields", which its constructor sets.
#define SO_X3D_USER_FIELDS_NODE_SOURCE(_class_) \
SoType _class_::classTypeId STATIC_SOTYPE_INIT; \
SoType _class_::getClassTypeId(void) { return _class_::classTypeId; } \
SoType _class_::getTypeId(void) const { return _class_::classTypeId; } \
void * _class_::createInstance(void) { return new _class_; } \
/* The fields are destroyed later, and can ask for this. */ \
const SoFieldData * _class_::getFieldData(void) const \
{ \
  return this->userfields ? this->userfields->getData() : inherited::getFieldData(); \
} \
int _class_::getNumUserFields(void) const { return this->userfields->getNum(); } \
const SoX3DTypeInfo::FieldInfo * _class_::getUserField(const int index) const \
{ \
  return this->userfields->getInfo(index); \
} \
const SoX3DTypeInfo::FieldInfo * _class_::findUserField(const char * name) const \
{ \
  return this->userfields->findInfo(name); \
}

// The name is the one in SoType, like "X3DScript".
#define SO_X3D_USER_FIELDS_NODE_INIT_CLASS(_class_, _name_) \
  do { \
    classTypeId = SoType::createType(inherited::getClassTypeId(), SbName(_name_), createInstance, \
                                     SoNode::nextActionMethodIndex++); \
    SoNode::setCompatibilityTypes(classTypeId, SO_FROM_COIN_4_0); \
  } while (0)

#endif // !COIN_SOX3DUSERFIELDSP_H
