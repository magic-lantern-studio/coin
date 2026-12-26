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

#ifndef COIN_SOTOX3DACTION_H
#define COIN_SOTOX3DACTION_H

#include <Inventor/actions/SoAction.h>
#include <Inventor/actions/SoSubAction.h>

class SoToX3DActionP;
class SoX3DScene;

class COIN_DLL_API SoToX3DAction : public SoAction {
  typedef SoAction inherited;

  SO_ACTION_HEADER(SoToX3DAction);

public:
  static void initClass(void);

  SoToX3DAction(void);
  virtual ~SoToX3DAction();

  void apply(SoNode * node) override;
  void apply(SoPath * path) override;
  void apply(const SoPathList & paths, SbBool obeysrules = FALSE) override;

  SoX3DScene * getX3DSceneGraph(void) const;

protected:
  void beginTraversal(SoNode * node) override;

private:
  SoToX3DAction(const SoToX3DAction &); // not implemented
  SoToX3DAction & operator=(const SoToX3DAction &);

  SoToX3DActionP * pimpl;
};

#endif // !COIN_SOTOX3DACTION_H
