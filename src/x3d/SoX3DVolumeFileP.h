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

#ifndef COIN_SOX3DVOLUMEFILEP_H
#define COIN_SOX3DVOLUMEFILEP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <string>

#include <Inventor/SbBasic.h>

class SbImage;

// Reads files with three-dimensional images, which are DDS, DICOM, NRRD and .vol
// (see http://paulbourke.net/dataformats/volumetric/). Values which are not unsigned
// bytes are scaled, so that the smallest is 0 and the largest is 255, unless the file
// has the range to use. The first image is at depth 0.
class SoX3DVolumeFile {
public:
  // Returns FALSE and sets the problem if the file can not be read. The problem is
  // empty if the file has another format.
  static SbBool read(const char * filename, SbImage & image, std::string & problem);

  // Reads the sides of a cube from a DDS file. The order is right, left, top, bottom,
  // front and back.
  static SbBool readCube(const char * filename, SbImage images[6], std::string & problem);
};

#endif // !COIN_SOX3DVOLUMEFILEP_H
