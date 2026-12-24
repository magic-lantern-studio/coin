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
  \class SoX3DIndexedTriangleFanSet SoX3DIndexedTriangleFanSet.h Inventor/X3Dnodes/SoX3DIndexedTriangleFanSet.h
  \brief The SoX3DIndexedTriangleFanSet class is the X3D IndexedTriangleFanSet node.

  \ingroup coin_X3Dnodes

  A set of triangle fans. There is always one
  color, normal and texture coordinate for each coordinate. See ISO/IEC
  19775-1, 11.4.6.
*/

/*!
  \var SoMFInt32 SoX3DIndexedTriangleFanSet::set_index
  Event which sets \a index.
*/

/*!
  \var SoMFInt32 SoX3DIndexedTriangleFanSet::index
  The coordinates of each fan, with -1 between them.
*/

#include <Inventor/X3Dnodes/SoX3DIndexedTriangleFanSet.h>

#include <cmath>

#include "x3d/SoX3DInputFieldsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

class SoX3DIndexedTriangleFanSetP : public SoX3DInputFields { };

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DIndexedTriangleFanSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DIndexedTriangleFanSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DIndexedTriangleFanSet);
}

/*!
  Constructor.
*/
SoX3DIndexedTriangleFanSet::SoX3DIndexedTriangleFanSet(void)
{
  PRIVATE(this) = new SoX3DIndexedTriangleFanSetP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DIndexedTriangleFanSet);
  SO_X3D_ADD_FIELDS_IndexedTriangleFanSet();
  PRIVATE(this)->add(&this->set_index, &this->index);
}

/*!
  Destructor.
*/
SoX3DIndexedTriangleFanSet::~SoX3DIndexedTriangleFanSet()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DIndexedTriangleFanSet::createFaces(SoX3DMesh & mesh)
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
    // All triangles share the first vertex.
    mesh.addTriangle(indices[start], indices[i - 1], indices[i]);
  }
  const float angle = this->normalPerVertex.getValue() ? float(M_PI) : 0.0f;
  mesh.end(this->normalPerVertex.getValue(), angle, TRUE);
}

// Doc in parent
void
SoX3DIndexedTriangleFanSet::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
