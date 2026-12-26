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

#ifndef COIN_SOX3DBROWSER_H
#define COIN_SOX3DBROWSER_H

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
  friend class SoX3DJavaScriptEngine;
  static void addGlobalListener(EventCB * callback, void * closure);
  static void removeGlobalListener(EventCB * callback, void * closure);

  SoX3DBrowser(const SoX3DBrowser &); // not implemented
  SoX3DBrowser & operator=(const SoX3DBrowser &);

  SoX3DBrowserP * pimpl;
};

#endif // !COIN_SOX3DBROWSER_H
