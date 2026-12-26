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

#ifndef COIN_SOX3DSCRIPT_H
#define COIN_SOX3DSCRIPT_H

#include <Inventor/X3Dnodes/SoX3DExecutionContext.h>
#include <Inventor/X3Dnodes/SoX3DScriptNode.h>
#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>
#include <Inventor/fields/SoSFBool.h>

class SoFieldData;
class SoX3DScriptP;
class SoX3DUserFields;

class COIN_DLL_API SoX3DScript : public SoX3DScriptNode {
  typedef SoX3DScriptNode inherited;

public:
  static void initClass(void);
  static SoType getClassTypeId(void);
  SoType getTypeId(void) const override;
  SoX3DScript(void);

  SoSFBool directOutput;
  SoSFBool mustEvaluate;

  SoField * addField(const SoX3DTypeInfo::AccessType access, const char * type, const char * name);
  int getNumUserFields(void) const;
  const SoX3DTypeInfo::FieldInfo * getUserField(const int index) const;
  const SoX3DTypeInfo::FieldInfo * findUserField(const char * name) const;

  SoX3DExecutionContext getExecutionContext(void) const;
  SbBool isRunning(void) const;

  void notify(SoNotList * list) override;

protected:
  virtual ~SoX3DScript();
  const SoFieldData * getFieldData(void) const override;
  SbBool readInstance(SoInput * in, unsigned short flags) override;
  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  static SoType classTypeId;
  static void * createInstance(void);

  friend class SoX3DEcmaScriptEngine;
  friend class SoX3DExecutionContext;
  friend class SoX3DJavaScriptEngine;
  friend class SoX3DScene;
  friend class SoX3DSceneBuilder;
  friend class SoX3DScriptP;
  friend class SoX3DUpdates;
  friend class SoX3DUserFields;
  void setContext(const std::shared_ptr<SoX3DContext> & context);
  const std::shared_ptr<SoX3DContext> & getContext(void) const;
  void run(void (*function)(void * closure), void * closure);
  void activate(void);
  void leaveScene(void);
  void setOwnField(SoField * field, const SoField & value);

  SoX3DScriptP * pimpl;
  SoX3DUserFields * userfields;
};

#endif // !COIN_SOX3DSCRIPT_H
