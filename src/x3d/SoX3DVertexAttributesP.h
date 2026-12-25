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
