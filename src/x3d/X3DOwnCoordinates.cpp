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
