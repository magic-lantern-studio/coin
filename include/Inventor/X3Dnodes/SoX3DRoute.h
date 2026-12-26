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

#ifndef COIN_SOX3DROUTE_H
#define COIN_SOX3DROUTE_H

#include <Inventor/SbString.h>

class SoNode;
class SoX3DRouteP;

class COIN_DLL_API SoX3DRoute {
public:
  SoX3DRoute(void);
  SoX3DRoute(const SoX3DRoute & other);
  ~SoX3DRoute();
  SoX3DRoute & operator=(const SoX3DRoute & other);

  SbBool isValid(void) const;
  SoNode * getSourceNode(void) const;
  SbString getSourceField(void) const;
  SoNode * getDestinationNode(void) const;
  SbString getDestinationField(void) const;

private:
  friend class SoX3DExecutionContext;
  SoX3DRouteP * pimpl;
};

#endif // !COIN_SOX3DROUTE_H
