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

/*!
  \class SoX3DTriangleSet SoX3DTriangleSet.h Inventor/X3Dnodes/SoX3DTriangleSet.h
  \brief The SoX3DTriangleSet class is the X3D TriangleSet node.

  \ingroup coin_X3Dnodes

  A set of triangles, each made from the next three coordinates. There is always one
  color, normal and texture coordinate for each coordinate. See ISO/IEC
  19775-1, 11.4.13.
*/

#include <Inventor/X3Dnodes/SoX3DTriangleSet.h>

#include <cmath>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

SO_NODE_SOURCE(SoX3DTriangleSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTriangleSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTriangleSet);
}

/*!
  Constructor.
*/
SoX3DTriangleSet::SoX3DTriangleSet(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTriangleSet);
  SO_X3D_ADD_FIELDS_TriangleSet();
}

/*!
  Destructor.
*/
SoX3DTriangleSet::~SoX3DTriangleSet()
{
}

// Doc in parent
void
SoX3DTriangleSet::createFaces(SoX3DMesh & mesh)
{
  for (int i = 0; i + 2 < mesh.source.numcoords; i += 3) mesh.addTriangle(i, i + 1, i + 2);
  const float angle = this->normalPerVertex.getValue() ? float(M_PI) : 0.0f;
  mesh.end(this->normalPerVertex.getValue(), angle, TRUE);
}

#endif // HAVE_X3D
