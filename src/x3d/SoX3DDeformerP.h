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
