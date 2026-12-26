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

#ifndef COIN_SOX3DFIELDREF_H
#define COIN_SOX3DFIELDREF_H

#include <Inventor/SbString.h>
#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>

class SoField;
class SoNode;
class SoX3DFieldRefP;

class COIN_DLL_API SoX3DFieldRef {
public:
  SoX3DFieldRef(void);
  SoX3DFieldRef(const SoX3DFieldRef & other);
  ~SoX3DFieldRef();
  SoX3DFieldRef & operator=(const SoX3DFieldRef & other);

  SbBool isValid(void) const;
  SoNode * getNode(void) const;
  SbString getName(void) const;
  SbString getType(void) const;
  SoX3DTypeInfo::AccessType getAccessType(void) const;
  SbBool isReadable(void) const;
  SbBool isWritable(void) const;

  SoField * getField(void) const;
  const SoField * getValue(void) const;
  SbBool setValue(const SoField & value) const;
  SoField * change(void) const;

private:
  friend class SoX3DExecutionContext;
  SoX3DFieldRefP * pimpl;
};

#endif // !COIN_SOX3DFIELDREF_H
