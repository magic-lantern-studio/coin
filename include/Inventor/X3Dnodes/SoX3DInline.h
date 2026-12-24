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

#ifndef COIN_SOX3DINLINE_H
#define COIN_SOX3DINLINE_H

#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoSubNode.h>
#include <Inventor/fields/SoMFString.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFVec3f.h>

class SbString;
class SoX3DInline;
class SoX3DInlineP;
class SoX3DScene;

class COIN_DLL_API SoX3DInline : public SoSeparator {
  typedef SoSeparator inherited;
  SO_NODE_HEADER(SoX3DInline);

public:
  static void initClass(void);
  SoX3DInline(void);

  SoSFNode metadata;
  SoSFVec3f bboxCenter;
  SoSFVec3f bboxSize;
  SoSFBool load;
  SoMFString url;

  void update(void);
  SoX3DScene * getScene(void) const;
  void setScene(SoX3DScene * scene);

  typedef void FetchURLCB(const SbString & url, void * closure, SoX3DInline * node);
  static void setFetchURLCallBack(FetchURLCB * callback, void * closure);

  void write(SoWriteAction * action) override;
  void addWriteReference(SoOutput * out, SbBool isfromfield = FALSE) override;

protected:
  virtual ~SoX3DInline();

  SbBool readInstance(SoInput * in, unsigned short flags) override;
  SoNode * addToCopyDict(void) const override;
  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  friend class SoX3DLoadSensorP;
  friend class SoX3DScene;
  SbBool isFetching(void) const;
  void addImporter(SoX3DScene * scene);
  void removeImporter(SoX3DScene * scene);

  SoX3DInlineP * pimpl;
};

#endif // !COIN_SOX3DINLINE_H
