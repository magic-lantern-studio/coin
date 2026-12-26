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

#ifndef COIN_SOX3DTYPEINFO_H
#define COIN_SOX3DTYPEINFO_H

#include <Inventor/SbBasic.h>

class SoType;

class COIN_DLL_API SoX3DTypeInfo {
public:
  enum AccessType {
    INITIALIZE_ONLY,
    INPUT_ONLY,
    OUTPUT_ONLY,
    INPUT_OUTPUT
  };

  struct FieldInfo {
    const char * name;
    const char * type;
    AccessType access;
    int level;
    const char * defaultvalue;
    const char * nodetypes;
    const char * minvalue;
    SbBool minexclusive;
    const char * maxvalue;
    SbBool maxexclusive;
  };

  struct COIN_DLL_API NodeInfo {
    const char * name;
    const char * component;
    int level;
    const char * containerfield;
    const char * const * abstracttypes;
    int numfields;
    const FieldInfo * fields;

    const FieldInfo * findField(const char * name) const;
    SbBool conformsTo(const char * x3dtype) const;
  };

  static int getNumNodes(void);
  static const NodeInfo * getNode(int index);
  static const NodeInfo * find(const char * x3dname);
  static const NodeInfo * find(const SoType & type);
  static SbBool conformsTo(const SoType & type, const char * x3dtype);
};

#endif // !COIN_SOX3DTYPEINFO_H
