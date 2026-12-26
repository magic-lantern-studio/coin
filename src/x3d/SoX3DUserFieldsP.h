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
