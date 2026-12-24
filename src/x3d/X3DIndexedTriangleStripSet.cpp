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
  \class SoX3DIndexedTriangleStripSet SoX3DIndexedTriangleStripSet.h Inventor/X3Dnodes/SoX3DIndexedTriangleStripSet.h
  \brief The SoX3DIndexedTriangleStripSet class is the X3D IndexedTriangleStripSet node.

  \ingroup coin_X3Dnodes

  A set of triangle strips. There is always one
  color, normal and texture coordinate for each coordinate. See ISO/IEC
  19775-1, 11.4.8.
*/

/*!
  \var SoMFInt32 SoX3DIndexedTriangleStripSet::set_index
  Event which sets \a index.
*/

/*!
  \var SoMFInt32 SoX3DIndexedTriangleStripSet::index
  The coordinates of each strip, with -1 between them.
*/

#include <Inventor/X3Dnodes/SoX3DIndexedTriangleStripSet.h>

#include <cmath>

#include "x3d/SoX3DInputFieldsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

class SoX3DIndexedTriangleStripSetP : public SoX3DInputFields { };

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DIndexedTriangleStripSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DIndexedTriangleStripSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DIndexedTriangleStripSet);
}

/*!
  Constructor.
*/
SoX3DIndexedTriangleStripSet::SoX3DIndexedTriangleStripSet(void)
{
  PRIVATE(this) = new SoX3DIndexedTriangleStripSetP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DIndexedTriangleStripSet);
  SO_X3D_ADD_FIELDS_IndexedTriangleStripSet();
  PRIVATE(this)->add(&this->set_index, &this->index);
}

/*!
  Destructor.
*/
SoX3DIndexedTriangleStripSet::~SoX3DIndexedTriangleStripSet()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DIndexedTriangleStripSet::createFaces(SoX3DMesh & mesh)
{
  const int32_t * indices = this->index.getValues(0);
  int start = 0;
  for (int i = 0; i < this->index.getNum(); i++) {
    if (indices[i] < 0) {
      start = i + 1;
      continue;
    }
    const int j = i - start;
    if (j < 2) continue;
    // Every other triangle is reversed, to give all the same orientation.
    mesh.addTriangle(indices[i - 2 + (j & 1)], indices[i - 1 - (j & 1)], indices[i]);
  }
  const float angle = this->normalPerVertex.getValue() ? float(M_PI) : 0.0f;
  mesh.end(this->normalPerVertex.getValue(), angle, TRUE);
}

// Doc in parent
void
SoX3DIndexedTriangleStripSet::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
