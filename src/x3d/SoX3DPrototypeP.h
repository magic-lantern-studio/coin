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

#ifndef COIN_SOX3DPROTOTYPEP_H
#define COIN_SOX3DPROTOTYPEP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <map>
#include <memory>
#include <string>
#include <vector>

#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>

#include "x3d/SoX3DUrlP.h"

class SoField;
class SoX3DPrototype;

// A field which is declared in a prototype or a script.
struct SoX3DDeclaration {
  SoX3DDeclaration(const std::string & fieldname, const std::string & fieldtype, const SoX3DTypeInfo::AccessType access)
    : name(fieldname), type(fieldtype) {
    const SoX3DTypeInfo::FieldInfo description = {
      this->name.c_str(), this->type.c_str(), access, 1, NULL, NULL, NULL, FALSE, NULL, FALSE
    };
    this->info = description;
  }
  std::string name, type;
  SoX3DTypeInfo::FieldInfo info; // this uses the strings
private:
  SoX3DDeclaration(const SoX3DDeclaration &); // not implemented
  SoX3DDeclaration & operator=(const SoX3DDeclaration &);
};

// A call of SoX3DSceneBuilder, to be done for each instance of a prototype.
struct SoX3DCommand {
  enum Type { BEGIN, FIELD, DEFINE, VALUE, NODES, IS, END, USE, ROUTE };

  SoX3DCommand(const Type commandtype, const int linenumber) : type(commandtype), line(linenumber), info(NULL) { }

  Type type;
  int line;
  const SoX3DTypeInfo::NodeInfo * info;      // BEGIN, unless it is an instance
  std::shared_ptr<SoX3DPrototype> prototype; // BEGIN, for an instance
  std::shared_ptr<const SoX3DDeclaration> field; // FIELD
  std::string names[4];
  std::shared_ptr<const SoField> value;
};

// A declaration of a prototype. The names in it have been looked up already, so it
// does not depend on where it is used.
class SoX3DPrototype {
public:
  struct Field : public SoX3DDeclaration {
    Field(const std::string & fieldname, const std::string & fieldtype, const SoX3DTypeInfo::AccessType access)
      : SoX3DDeclaration(fieldname, fieldtype, access) { }
    std::shared_ptr<const SoField> value;  // the default, unless it has nodes
    std::vector<SoX3DCommand> nodes;       // the default, if it has nodes
  };

  SoX3DPrototype(const std::string & protoname, const SoX3DUrl::Context & protocontext)
    : name(protoname), context(protocontext), external(FALSE), searched(FALSE), active(FALSE) { }
  const Field * findField(const std::string & fieldname) const {
    for (size_t i = 0; i < this->fields.size(); i++) {
      if (this->fields[i]->name == fieldname) return this->fields[i].get();
    }
    return NULL;
  }

  // The same with another name.
  std::shared_ptr<SoX3DPrototype> copy(const std::string & newname) const {
    const std::shared_ptr<SoX3DPrototype> result(new SoX3DPrototype(*this));
    result->name = newname;
    result->active = FALSE;
    return result;
  }

  std::string name;
  SoX3DUrl::Context context; // of the file it is in
  std::vector<std::shared_ptr<Field> > fields;
  std::vector<std::shared_ptr<SoX3DPrototype> > prototypes; // which are declared in it
  std::vector<SoX3DCommand> body;
  SbBool external; // the body is in another file
  SbBool searched;
  SbBool active;   // while an instance is made
  std::vector<std::string> urls;
  std::shared_ptr<SoX3DPrototype> actual; // the one in the other file
};

// The files with prototypes which have been read.
class SoX3DLibrary {
public:
  typedef std::vector<std::shared_ptr<SoX3DPrototype> > Prototypes;

  // Prototypes in several files can use each other, also in a loop.
  ~SoX3DLibrary() {
    for (size_t i = 0; i < this->external.size(); i++) this->external[i]->actual.reset();
  }

  std::map<std::string, Prototypes> files;
  Prototypes external;
  std::vector<std::shared_ptr<SoX3DLibrary> > others; // of other scenes
};

#endif // !COIN_SOX3DPROTOTYPEP_H
