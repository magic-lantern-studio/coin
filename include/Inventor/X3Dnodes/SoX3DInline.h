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
