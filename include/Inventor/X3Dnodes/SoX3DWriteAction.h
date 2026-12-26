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

#ifndef COIN_SOX3DWRITEACTION_H
#define COIN_SOX3DWRITEACTION_H

#include <Inventor/actions/SoAction.h>
#include <Inventor/actions/SoSubAction.h>

class SoOutput;
class SoX3DWriteActionP;

class COIN_DLL_API SoX3DWriteAction : public SoAction {
  typedef SoAction inherited;

  SO_ACTION_HEADER(SoX3DWriteAction);

public:
  enum Encoding { CLASSIC, XML, BINARY };

  static void initClass(void);

  SoX3DWriteAction(void);
  SoX3DWriteAction(SoOutput * output);
  virtual ~SoX3DWriteAction();

  SoOutput * getOutput(void) const;

  void setEncoding(const Encoding encoding);
  Encoding getEncoding(void) const;

  void apply(SoNode * node) override;
  void apply(SoPath * path) override;
  void apply(const SoPathList & paths, SbBool obeysrules = FALSE) override;

protected:
  void beginTraversal(SoNode * node) override;

private:
  SoX3DWriteAction(const SoX3DWriteAction &); // not implemented
  SoX3DWriteAction & operator=(const SoX3DWriteAction &);

  SoX3DWriteActionP * pimpl;
};

#endif // !COIN_SOX3DWRITEACTION_H
