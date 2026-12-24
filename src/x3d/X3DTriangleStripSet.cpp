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
  \class SoX3DTriangleStripSet SoX3DTriangleStripSet.h Inventor/X3Dnodes/SoX3DTriangleStripSet.h
  \brief The SoX3DTriangleStripSet class is the X3D TriangleStripSet node.

  \ingroup coin_X3Dnodes

  A set of triangle strips, made from consecutive coordinates. There is always one
  color, normal and texture coordinate for each coordinate. See ISO/IEC
  19775-1, 11.4.14.
*/

/*!
  \var SoMFInt32 SoX3DTriangleStripSet::stripCount
  The number of coordinates in each strip. Must be at least 3.
*/

#include <Inventor/X3Dnodes/SoX3DTriangleStripSet.h>

#include <cmath>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

SO_NODE_SOURCE(SoX3DTriangleStripSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTriangleStripSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTriangleStripSet);
}

/*!
  Constructor.
*/
SoX3DTriangleStripSet::SoX3DTriangleStripSet(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTriangleStripSet);
  SO_X3D_ADD_FIELDS_TriangleStripSet();
}

/*!
  Destructor.
*/
SoX3DTriangleStripSet::~SoX3DTriangleStripSet()
{
}

// Doc in parent
void
SoX3DTriangleStripSet::createFaces(SoX3DMesh & mesh)
{
  int start = 0;
  for (int i = 0; i < this->stripCount.getNum(); i++) {
    const int count = this->stripCount[i];
    if (count < 0 || count > mesh.source.numcoords - start) break;
    // Every other triangle is reversed, to give all the same orientation.
    for (int j = 2; j < count; j++) {
      mesh.addTriangle(start + j - 2 + (j & 1), start + j - 1 - (j & 1), start + j);
    }
    start += count;
  }
  const float angle = this->normalPerVertex.getValue() ? float(M_PI) : 0.0f;
  mesh.end(this->normalPerVertex.getValue(), angle, TRUE);
}

#endif // HAVE_X3D
