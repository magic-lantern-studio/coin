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

#ifndef COIN_SOX3DELEMENTREADERP_H
#define COIN_SOX3DELEMENTREADERP_H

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
