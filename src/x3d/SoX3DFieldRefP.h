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

#ifndef COIN_SOX3DFIELDREFP_H
#define COIN_SOX3DFIELDREFP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <memory>
#include <string>
#include <vector>

#include "x3d/SoX3DContextP.h"

class SoField;

class SoX3DFieldRefP {
public:
  SoX3DFieldRefP(void) : access(SoX3DTypeInfo::INITIALIZE_ONLY) { }
  std::vector<SoX3DInterface::Target> getTargets(void) const;
  // The value if the prototype does not use the field, or NULL.
  SoField * getUnused(void) const;
  // Also for the outputs of a script, which it can set itself.
  SbBool setValue(const SoField & value) const;

  std::shared_ptr<SoX3DWeakNode> node; // NULL if there is none
  std::shared_ptr<const SoX3DInterface> links;
  std::string name, type;
  SoX3DTypeInfo::AccessType access;
};

#endif // !COIN_SOX3DFIELDREFP_H
