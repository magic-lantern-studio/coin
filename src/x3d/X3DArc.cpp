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
