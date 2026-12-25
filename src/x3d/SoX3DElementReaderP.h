#ifndef COIN_SOX3DELEMENTREADERP_H
#define COIN_SOX3DELEMENTREADERP_H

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

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <string>
#include <vector>

#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>

class SoX3DSceneBuilder;

// Makes a scene from the elements of the XML encoding, see ISO/IEC 19776-1. The
// binary encoding has the same ones.
class SoX3DElementReader {
public:
  SoX3DElementReader(SoX3DSceneBuilder & builder);

  // The line is 0 if there are no lines. The attributes are names and values, with
  // a NULL at the end.
  void start(const int line, const char * name, const char ** attributes);
  void text(const char * text, const size_t length);
  void startSection(void); // a CDATA section
  void finish(const int line);
  // Must be called after the last element.
  void end(void);
  // Whether there was an error, which has been reported. The rest of the file must
  // not be read then.
  SbBool hasFailed(void) const { return this->failed; }

private:
  enum Element {
    DOCUMENT, X3D, HEAD, SCENE,
    NODE,   // a node which is ended with the element
    VALUE,  // nodes for a field of an instance
    PROTOTYPE, INTERFACE, FIELD, DEFAULT, BODY, EXTERNAL,
    IS,
    EMPTY   // everything in it is ignored
  };
  struct Open {
    Element element;
    std::string field; // containerField of a node, or the field it must have
    int line;
    SbBool hascode;    // it can have text, which is one more URL
    SbBool isscript;
    std::string text, url;
  };

  Element startNode(const char * name, const char ** attributes, std::string & field);
  void readHeadElement(const char * name, const char ** attributes);
  void readRoute(const char ** attributes);
  Element readNode(const char * name, const char ** attributes, std::string & field, const SbBool instance);
  void readFields(const char ** attributes);
  Element readFieldValue(const char ** attributes, std::string & field);
  Element readInterfaceField(const char ** attributes, const SbBool value);
  Element readDeclaration(const char ** attributes, std::string & field);
  const SoX3DTypeInfo::FieldInfo * readFieldElement(const char ** attributes, const SbBool ofnode);
  void readUrls(const char * text, std::vector<std::string> & result);
  void setField(const SoX3DTypeInfo::FieldInfo * field, const char * text);

  SoX3DSceneBuilder & builder;
  std::vector<Open> open;
  std::vector<std::string> urls; // of the current external prototype
  int line; // of what is being read
  SbBool failed;
  SbBool hasscene;
};

#endif // !COIN_SOX3DELEMENTREADERP_H
