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
