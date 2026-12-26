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

#ifndef COIN_SOX3DVERTEXATTRIBUTESP_H
#define COIN_SOX3DVERTEXATTRIBUTESP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <vector>

#include <Inventor/SbVec3f.h>

class SoNode;
class SoState;
struct cc_glglue;

// Sends the vertices of a geometry node, and the values of the nodes in its "attrib"
// field if a shader uses them, and of the node in its "fogCoord" field if there is fog.
class SoX3DVertexAttributes {
public:
  SoX3DVertexAttributes(SoState * state, const SoNode * geometry);

  ~SoX3DVertexAttributes();

  // The index is the one of the coordinate. This is called after everything else
  // about the vertex has been sent.
  void send(const int index, const SbVec3f & point) const;

private:
  // A matrix has one for each row.
  struct Attribute {
    int location;
    const float * values;
    int width;
    int stride;
    int num;
  };
  SoX3DVertexAttributes(const SoX3DVertexAttributes &); // not implemented
  SoX3DVertexAttributes & operator=(const SoX3DVertexAttributes &);

  void setupAttributes(SoState * state, const SoNode * geometry);
  void setupFog(SoState * state, const SoNode * geometry);
  void sendValue(const Attribute & attribute, const int index) const;

  const cc_glglue * glue;
  std::vector<Attribute> attributes;
  SbBool replaced; // the first one is sent instead of the coordinates

  const float * depths; // NULL if there are none
  int numdepths;
  float visibility;
  void * sendfog;
};

#endif // !COIN_SOX3DVERTEXATTRIBUTESP_H
