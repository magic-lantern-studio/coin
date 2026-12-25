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
