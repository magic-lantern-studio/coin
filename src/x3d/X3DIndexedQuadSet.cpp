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
  \class SoX3DIndexedQuadSet SoX3DIndexedQuadSet.h Inventor/X3Dnodes/SoX3DIndexedQuadSet.h
  \brief The SoX3DIndexedQuadSet class is the X3D IndexedQuadSet node.

  \ingroup coin_X3Dnodes

  A set of quadrilaterals. There is always one color, normal and texture coordinate
  for each coordinate. See ISO/IEC 19775-1, 32.4.5.
*/

/*!
  \var SoMFInt32 SoX3DIndexedQuadSet::set_index
  Event which sets \a index.
*/

/*!
  \var SoMFInt32 SoX3DIndexedQuadSet::index
  The four coordinates of each quadrilateral.
*/

#include <Inventor/X3Dnodes/SoX3DIndexedQuadSet.h>

#include <cmath>

#include "x3d/SoX3DInputFieldsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

class SoX3DIndexedQuadSetP : public SoX3DInputFields { };

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DIndexedQuadSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DIndexedQuadSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DIndexedQuadSet);
}

/*!
  Constructor.
*/
SoX3DIndexedQuadSet::SoX3DIndexedQuadSet(void)
{
  PRIVATE(this) = new SoX3DIndexedQuadSetP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DIndexedQuadSet);
  SO_X3D_ADD_FIELDS_IndexedQuadSet();
  PRIVATE(this)->add(&this->set_index, &this->index);
}

/*!
  Destructor.
*/
SoX3DIndexedQuadSet::~SoX3DIndexedQuadSet()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DIndexedQuadSet::createFaces(SoX3DMesh & mesh)
{
  const int32_t * indices = this->index.getValues(0);
  for (int i = 0; i + 3 < this->index.getNum(); i += 4) {
    mesh.addQuad(indices[i], indices[i + 1], indices[i + 2], indices[i + 3]);
  }
  const float angle = this->normalPerVertex.getValue() ? float(M_PI) : 0.0f;
  mesh.end(this->normalPerVertex.getValue(), angle, TRUE);
}

// Doc in parent
void
SoX3DIndexedQuadSet::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
