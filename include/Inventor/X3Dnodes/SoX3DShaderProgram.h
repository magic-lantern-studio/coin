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

#ifndef COIN_SOX3DSHADERPROGRAM_H
#define COIN_SOX3DSHADERPROGRAM_H

#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>
#include <Inventor/fields/SoMFString.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFString.h>
#include <Inventor/nodes/SoNode.h>

class SoFieldData;
class SoX3DShaderSource;
class SoX3DUserFields;

class COIN_DLL_API SoX3DShaderProgram : public SoNode {
  typedef SoNode inherited;

public:
  static void initClass(void);
  static SoType getClassTypeId(void);
  SoType getTypeId(void) const override;
  SoX3DShaderProgram(void);

  SoSFNode metadata;
  SoSFString type;
  SoMFString url;

  SoField * addField(const SoX3DTypeInfo::AccessType access, const char * type, const char * name);
  int getNumUserFields(void) const;
  const SoX3DTypeInfo::FieldInfo * getUserField(const int index) const;
  const SoX3DTypeInfo::FieldInfo * findUserField(const char * name) const;

  const SbString & getSource(void);

  void notify(SoNotList * list) override;

protected:
  virtual ~SoX3DShaderProgram();
  const SoFieldData * getFieldData(void) const override;
  SbBool readInstance(SoInput * in, unsigned short flags) override;
  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  static SoType classTypeId;
  static void * createInstance(void);

  friend class SoX3DUserFields;
  SoX3DShaderSource * pimpl;
  SoX3DUserFields * userfields;
};

#endif // !COIN_SOX3DSHADERPROGRAM_H
