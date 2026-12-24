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

#ifndef COIN_SOX3DSCRIPTENGINE_H
#define COIN_SOX3DSCRIPTENGINE_H

#include <Inventor/SbBasic.h>

class SbString;
class SbTime;
class SoField;
class SoX3DScript;

class COIN_DLL_API SoX3DScriptEngine {
public:
  typedef SoX3DScriptEngine * CreateCB(SoX3DScript * script, void * closure);
  static void registerEngine(const char * protocol, const char * extension, CreateCB * callback, void * closure);
  static SbBool isSupported(const char * protocol);
  static SoX3DScriptEngine * create(SoX3DScript * script, const SbString & url);

  virtual ~SoX3DScriptEngine();

  virtual SbBool load(const SbString & url, const SbString & filename) = 0;
  virtual void initialize(void);
  virtual SbBool hasPrepareEvents(void) const;
  virtual void prepareEvents(const SbTime & time);
  virtual void processEvent(const char * fieldname, const SoField & value, const SbTime & time) = 0;
  virtual void eventsProcessed(void);
  virtual void shutdown(void);

protected:
  SoX3DScriptEngine(void);

private:
  SoX3DScriptEngine(const SoX3DScriptEngine &); // not implemented
  SoX3DScriptEngine & operator=(const SoX3DScriptEngine &);
};

#endif // !COIN_SOX3DSCRIPTENGINE_H
