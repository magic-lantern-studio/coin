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
