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

#ifndef COIN_SOX3DUPDATESP_H
#define COIN_SOX3DUPDATESP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <memory>
#include <vector>

#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>

class SoField;
class SoNode;
class SoX3DScript;

// Stores values for fields until it is destroyed, and then sends them as one
// cascade. This is done for each call of a function in a script, and also when an
// application asks for it.
class SoX3DUpdates {
public:
  SoX3DUpdates(SoX3DScript * caller = NULL);
  ~SoX3DUpdates();

  static SbBool isActive(void);
  // Returns the value, also if it has not been sent yet.
  static const SoField * getValue(const SoField * field);
  // Whether the node is the script whose function is being called.
  static SbBool isCaller(const SoNode * node);
  // Returns a value which can be changed, or NULL if there is no SoX3DUpdates.
  static SoField * change(SoNode * node, SoField * field, const SoX3DTypeInfo::AccessType access);

private:
  SoX3DUpdates(const SoX3DUpdates &); // not implemented
  SoX3DUpdates & operator=(const SoX3DUpdates &);

  struct Change {
    SoNode * node;
    SoField * field;
    SoX3DTypeInfo::AccessType access;
    std::shared_ptr<SoField> value;
  };
  SoX3DScript * script;
  SoX3DUpdates * previous;
  std::vector<Change> changes;
};

#endif // !COIN_SOX3DUPDATESP_H
