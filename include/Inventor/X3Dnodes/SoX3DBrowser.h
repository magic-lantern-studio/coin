#ifndef COIN_SOX3DBROWSER_H
#define COIN_SOX3DBROWSER_H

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

#include <Inventor/SbString.h>
#include <Inventor/X3Dnodes/SoX3DExecutionContext.h>
#include <Inventor/fields/SoMFString.h>

class SoInput;
class SoSeparator;
class SoX3DBrowserP;
class SoX3DScene;

class COIN_DLL_API SoX3DBrowser {
public:
  enum Event { INITIALIZED, SHUTDOWN, URL_ERROR, CONNECTION_ERROR };

  SoX3DBrowser(void);
  ~SoX3DBrowser();

  static SoX3DBrowser * find(SoX3DScene * scene);

  SoSeparator * getSceneGraph(void) const;
  SoX3DScene * getCurrentScene(void) const;
  void replaceWorld(SoX3DScene * scene);
  SbBool loadURL(const SoMFString & url, const SoMFString & parameter,
                 const SoX3DExecutionContext & context = SoX3DExecutionContext());

  static SoX3DScene * createScene(const char * profile);
  static SoX3DScene * createX3DFromString(const SbString & text);
  static SoX3DScene * createX3DFromStream(SoInput * in);
  SoX3DScene * createX3DFromURL(const SoMFString & url,
                                const SoX3DExecutionContext & context = SoX3DExecutionContext());

  static SbString getName(void);
  static SbString getVersion(void);
  static SbBool isProfileSupported(const char * profile);
  static int getComponentLevel(const char * component);
  float getCurrentSpeed(void) const;
  float getCurrentFrameRate(void) const;
  void setDescription(const SbString & description);
  const SbString & getDescription(void) const;

  void nextViewpoint(void);
  void previousViewpoint(void);
  void firstViewpoint(void);
  void lastViewpoint(void);
  SbBool changeViewpoint(const char * name);

  void beginUpdate(void);
  void endUpdate(void);

  typedef void EventCB(SoX3DBrowser * browser, Event event, void * closure);
  void addBrowserListener(EventCB * callback, void * closure);
  void removeBrowserListener(EventCB * callback, void * closure);

  typedef void PrintCB(const SbString & text, void * closure);
  void setPrintCallBack(PrintCB * callback, void * closure);
  void print(const SbString & text);

  typedef SbBool LoadURLCB(SoX3DBrowser * browser, const SoMFString & url, const SoMFString & parameter, void * closure);
  void setLoadURLCallBack(LoadURLCB * callback, void * closure);

private:
  friend class SoX3DBrowserP;
  friend class SoX3DEcmaScriptEngine;
  static void addGlobalListener(EventCB * callback, void * closure);
  static void removeGlobalListener(EventCB * callback, void * closure);

  SoX3DBrowser(const SoX3DBrowser &); // not implemented
  SoX3DBrowser & operator=(const SoX3DBrowser &);

  SoX3DBrowserP * pimpl;
};

#endif // !COIN_SOX3DBROWSER_H
