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

#ifndef COIN_SOX3DSHADERNODE_H
#define COIN_SOX3DSHADERNODE_H

#include <vector>

#include <Inventor/nodes/SoNode.h>
#include <Inventor/nodes/SoSubNode.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFString.h>

class SoGLRenderAction;
class SoX3DShaderNodeP;
class SoX3DUserFields;
struct SoX3DShaderSources;

class COIN_DLL_API SoX3DShaderNode : public SoNode {
  typedef SoNode inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DShaderNode);

public:
  static void initClass(void);
  static SbBool isLanguageSupported(const char * language);

  SoSFNode metadata;
  SoSFBool activate;
  SoSFBool isSelected;
  SoSFBool isValid;
  SoSFString language;

  void notify(SoNotList * list) override;

protected:
  SoX3DShaderNode(void);
  virtual ~SoX3DShaderNode();

  // Not part of the API, the types are only known in Coin.
  virtual SbBool getSources(SoX3DShaderSources & sources);
  virtual void getUniforms(std::vector<const SoX3DUserFields *> & fields) const;

  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  friend class SoX3DAppearance;
  SbBool use(SoGLRenderAction * action);
  void setSelected(const SbBool selected);
  void reportLanguage(void);

  SoX3DShaderNodeP * pimpl;
};

#endif // !COIN_SOX3DSHADERNODE_H
