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

#ifndef COIN_SOX3DDEFORMERP_H
#define COIN_SOX3DDEFORMERP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <vector>

#include <Inventor/SbVec3f.h>

class SoNode;

// Moves the coordinates and normals which geometry gets from a node, for a skin or a segment
// of a humanoid. The fields of that node keep their values.
class SoX3DDeformer {
public:
  SoX3DDeformer(void);
  virtual ~SoX3DDeformer();

  // The nodes this is for, which can be NULL. Shapes which use them are drawn again if they change.
  void setNodes(SoNode * coord, SoNode * normal);
  // Must be called when something which the result depends on has changed.
  void invalidate(void);

  // Returns the array to use instead of the values of a coordinate or normal node, or the
  // same one if there is no deformer for it.
  static const SbVec3f * getCoords(SoNode * node, const SbVec3f * values, const int num);
  static const SbVec3f * getNormals(SoNode * node, const SbVec3f * values, const int num);

protected:
  typedef std::vector<SbVec3f> Vectors;
  // The arrays have the original values, and get the new ones. Returns FALSE if nothing is moved.
  virtual SbBool deform(Vectors & coords) = 0;
  virtual SbBool deformNormals(Vectors & normals) = 0;

private:
  SoX3DDeformer(const SoX3DDeformer &); // not implemented
  SoX3DDeformer & operator=(const SoX3DDeformer &);

  struct Part {
    Part(void) : node(NULL), source(NULL), num(0), used(FALSE), valid(FALSE) { }
    SoNode * node;
    const SbVec3f * source;
    int num;
    SbBool used, valid;
    Vectors values;
  };
  static SoX3DDeformer * find(const SoNode * node, const int part);
  const SbVec3f * get(const int part, const SbVec3f * values, const int num);

  Part parts[2]; // coordinates and normals
  SbBool touching;
};

#endif // !COIN_SOX3DDEFORMERP_H
