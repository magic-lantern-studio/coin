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
