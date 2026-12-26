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

#ifndef COIN_SOX3DOWNCOORDINATESP_H
#define COIN_SOX3DOWNCOORDINATESP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <Inventor/X3Dnodes/SoX3DCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DTextureCoordinate.h>

// Coordinates which are made from the fields of a geometry node.
class SoX3DOwnCoordinates {
public:
  SoX3DOwnCoordinates(void)
    : coord(new SoX3DCoordinate), texcoord(new SoX3DTextureCoordinate), valid(FALSE) {
    this->coord->ref();
    this->texcoord->ref();
  }
  ~SoX3DOwnCoordinates() {
    this->coord->unref();
    this->texcoord->unref();
  }

  // For shapes in the plane z = 0. Images cover their bounding box.
  void set(const SbVec2f * points, const int num);

  SoX3DCoordinate * coord;
  SoX3DTextureCoordinate * texcoord;
  SbBool valid;

private:
  SoX3DOwnCoordinates(const SoX3DOwnCoordinates &); // not implemented
  SoX3DOwnCoordinates & operator=(const SoX3DOwnCoordinates &);
};

#endif // !COIN_SOX3DOWNCOORDINATESP_H
