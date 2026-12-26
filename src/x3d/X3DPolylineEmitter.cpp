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
  \class SoX3DPolylineEmitter SoX3DPolylineEmitter.h Inventor/X3Dnodes/SoX3DPolylineEmitter.h
  \brief The SoX3DPolylineEmitter class is the X3D PolylineEmitter node.

  \ingroup coin_X3Dnodes

  Creates particles along a line. See ISO/IEC 19775-1, 40.4.7. If there are no lines, they start at the origin.
*/

/*!
  \var SoMFInt32 SoX3DPolylineEmitter::set_coordIndex
  Event which changes \a coordIndex.
*/

/*!
  \var SoSFNode SoX3DPolylineEmitter::coord
  The coordinates, for example an SoX3DCoordinate node.
*/

/*!
  \var SoMFInt32 SoX3DPolylineEmitter::coordIndex
  The coordinates of the line. There can be several, with -1 between them. Nothing is drawn for them.
*/

/*!
  \var SoSFVec3f SoX3DPolylineEmitter::direction
  The direction of the particles. If the length is 0, they have random ones.
*/

#include <Inventor/X3Dnodes/SoX3DPolylineEmitter.h>

#include <algorithm>
#include <vector>

#include "x3d/SoX3DInputFieldsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DParticlesP.h"

class SoX3DPolylineEmitterP : public SoX3DInputFields {
public:
  SoX3DPolylineEmitterP(void) : valid(FALSE) { }
  std::vector<SbVec3f> points; // two for each part
  std::vector<double> lengths; // sums
  SbBool valid;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DPolylineEmitter);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DPolylineEmitter::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DPolylineEmitter);
}

/*!
  Constructor.
*/
SoX3DPolylineEmitter::SoX3DPolylineEmitter(void)
{
  PRIVATE(this) = new SoX3DPolylineEmitterP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DPolylineEmitter);
  SO_X3D_ADD_FIELDS_PolylineEmitter();
  PRIVATE(this)->add(&this->set_coordIndex, &this->coordIndex);
}

/*!
  Destructor.
*/
SoX3DPolylineEmitter::~SoX3DPolylineEmitter()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DPolylineEmitter::prepareParticles(void)
{
  if (PRIVATE(this)->valid) return;
  PRIVATE(this)->valid = TRUE;
  PRIVATE(this)->points.clear();
  PRIVATE(this)->lengths.clear();
  const SoX3DMesh::Source source(this->coord.getValue(), NULL, NULL, NULL);
  double sum = 0.0;
  for (int i = 1; i < this->coordIndex.getNum(); i++) {
    const int32_t from = this->coordIndex[i - 1], to = this->coordIndex[i];
    if (from < 0 || to < 0 || from >= source.numcoords || to >= source.numcoords) continue;
    const double length = (source.coords[to] - source.coords[from]).length();
    if (!(length > 0.0) || length > 1e30) continue;
    sum += length;
    PRIVATE(this)->points.push_back(source.coords[from]);
    PRIVATE(this)->points.push_back(source.coords[to]);
    PRIVATE(this)->lengths.push_back(sum);
  }
}

// Doc in parent
SbBool
SoX3DPolylineEmitter::emitParticle(SoX3DParticle & particle, SoX3DRandom & random)
{
  particle.position.setValue(0.0f, 0.0f, 0.0f);
  particle.velocity = random.getDirection(this->direction.getValue(), 0.0f);
  const std::vector<double> & lengths = PRIVATE(this)->lengths;
  if (lengths.empty()) return TRUE;
  size_t part = std::upper_bound(lengths.begin(), lengths.end(), random.get() * lengths.back()) - lengths.begin();
  part = SbMin(part, lengths.size() - 1);
  const SbVec3f & from = PRIVATE(this)->points[part * 2], & to = PRIVATE(this)->points[part * 2 + 1];
  particle.position = from + (to - from) * random.get();
  return TRUE;
}

// Doc in parent
void
SoX3DPolylineEmitter::notify(SoNotList * list)
{
  // Also called when the coordinates change.
  const SoField * field = list->getLastField();
  if (field == &this->coord || field == &this->coordIndex) PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

// Doc in parent
void
SoX3DPolylineEmitter::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
