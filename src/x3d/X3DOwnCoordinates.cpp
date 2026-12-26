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

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif // HAVE_CONFIG_H

#ifdef HAVE_X3D

#include "x3d/SoX3DOwnCoordinatesP.h"

#include <Inventor/SbBox2f.h>

void
SoX3DOwnCoordinates::set(const SbVec2f * points, const int num)
{
  this->valid = TRUE;
  this->coord->point.setNum(num);
  this->texcoord->point.setNum(num);
  if (num == 0) return;
  SbBox2f box;
  for (int i = 0; i < num; i++) box.extendBy(points[i]);
  const SbVec2f origin = box.getMin(), size = box.getMax() - origin;
  SbVec3f * coords = this->coord->point.startEditing();
  SbVec2f * texcoords = this->texcoord->point.startEditing();
  for (int i = 0; i < num; i++) {
    coords[i].setValue(points[i][0], points[i][1], 0.0f);
    texcoords[i].setValue(size[0] > 0.0f ? (points[i][0] - origin[0]) / size[0] : 0.0f,
                          size[1] > 0.0f ? (points[i][1] - origin[1]) / size[1] : 0.0f);
  }
  this->coord->point.finishEditing();
  this->texcoord->point.finishEditing();
}

#endif // HAVE_X3D
