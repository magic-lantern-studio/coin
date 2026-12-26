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

#ifndef COIN_SOX3DURLP_H
#define COIN_SOX3DURLP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <memory>
#include <string>
#include <vector>

#include <Inventor/SbString.h>

// Finds the files for the values of url fields.
class SoX3DUrl {
public:
  typedef std::vector<SbString> Directories;

  // The directories SoInput uses at the moment.
  static Directories getInputDirectories(void);

  // About the file which is being read.
  struct Context {
    Directories directories;
    std::vector<std::string> files;  // this one, after those it is inlined by
    std::shared_ptr<int> numfiles;   // how many there are in all
  };

  // While it exists, nodes which are made in this thread get the context from
  // getContext(). It must exist as long.
  class ReadScope {
  public:
    ReadScope(const Context & context);
    ~ReadScope();
  private:
    const Context * previous;
  };
  // Returns NULL if there is no such object.
  static const Context * getContext(void);
  // Returns an empty list if there is no such object.
  static Directories getReadDirectories(void);

  // Returns the name of a local file, or an empty string if it does not exist
  // or the URL is not for a local file.
  static SbString findFile(const SbString & url, const Directories & directories);
};

#endif // !COIN_SOX3DURLP_H
