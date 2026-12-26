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

#include "x3d/SoX3DArcP.h"

#include <cmath>

#include "x3d/SoX3DMeshP.h"

SbBool
SoX3DArc::add(std::vector<SbVec2f> & points, const float radius, const float start, const float end)
{
  static const int NUM_LINES = 64; // for a whole circle
  const double whole = 2.0 * M_PI;
  if (!(radius > 0.0f) || !(std::fabs(start) < 1e6f) || !(std::fabs(end) < 1e6f)) return FALSE;
  double angle = double(end) - double(start);
  const SbBool closed = angle == 0.0 || std::fabs(angle) >= whole - 1e-6;
  if (closed) angle = whole;
  else if (angle < 0.0) angle += whole; // it is always counterclockwise

  const int num = SbMax(int(std::ceil(angle / whole * NUM_LINES - 1e-6)), 1);
  for (int i = 0; i <= num; i++) {
    const double a = double(start) + angle * (closed && i == num ? 0 : i) / num;
    points.push_back(SbVec2f(float(std::cos(a) * radius), float(std::sin(a) * radius)));
  }
  return closed;
}

void
SoX3DArc::addLine(SoX3DPolylines & lines)
{
  std::vector<SoX3DPolylines::Vertex> vertices(size_t(lines.source.numcoords));
  for (size_t i = 0; i < vertices.size(); i++) {
    vertices[i].coord = int(i);
    vertices[i].color = 0;
  }
  if (vertices.size() > 1) lines.add(&vertices[0], int(vertices.size()));
}

#endif // HAVE_X3D
