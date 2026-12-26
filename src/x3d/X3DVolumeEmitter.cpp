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
  \class SoX3DVolumeEmitter SoX3DVolumeEmitter.h Inventor/X3Dnodes/SoX3DVolumeEmitter.h
  \brief The SoX3DVolumeEmitter class is the X3D VolumeEmitter node.

  \ingroup coin_X3Dnodes

  Creates particles inside of a closed volume. See ISO/IEC 19775-1, 40.4.9. If there are no faces, they start at the origin. If the
  faces do not surround any volume, there are no particles.
*/

/*!
  \var SoMFInt32 SoX3DVolumeEmitter::set_coordIndex
  Event which changes \a coordIndex.
*/

/*!
  \var SoSFNode SoX3DVolumeEmitter::coord
  The coordinates, for example an SoX3DCoordinate node.
*/

/*!
  \var SoMFInt32 SoX3DVolumeEmitter::coordIndex
  The coordinates of the faces around the volume, with -1 after each face. Nothing is drawn for them.
*/

/*!
  \var SoSFVec3f SoX3DVolumeEmitter::direction
  The direction of the particles. If the length is 0, they have random ones.
*/

/*!
  \var SoSFBool SoX3DVolumeEmitter::internal
  The standard does not describe this field. Coin does not use it.
*/

#include <Inventor/X3Dnodes/SoX3DVolumeEmitter.h>

#include <vector>

#include "x3d/SoX3DInputFieldsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DParticlesP.h"

class SoX3DVolumeEmitterP : public SoX3DInputFields {
public:
  SoX3DVolumeEmitterP(void) : valid(FALSE) { }
  SoX3DSurface surface;
  SbBool valid;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DVolumeEmitter);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DVolumeEmitter::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DVolumeEmitter);
}

/*!
  Constructor.
*/
SoX3DVolumeEmitter::SoX3DVolumeEmitter(void)
{
  PRIVATE(this) = new SoX3DVolumeEmitterP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DVolumeEmitter);
  SO_X3D_ADD_FIELDS_VolumeEmitter();
  PRIVATE(this)->add(&this->set_coordIndex, &this->coordIndex);
}

/*!
  Destructor.
*/
SoX3DVolumeEmitter::~SoX3DVolumeEmitter()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DVolumeEmitter::prepareParticles(void)
{
  if (PRIVATE(this)->valid) return;
  PRIVATE(this)->valid = TRUE;
  SoX3DMesh mesh;
  mesh.begin(SoX3DMesh::Source(this->coord.getValue(), NULL, NULL, NULL), TRUE);
  std::vector<SoX3DMesh::Corner> corners;
  const int num = this->coordIndex.getNum();
  for (int i = 0; mesh.source.numcoords > 0 && i <= num; i++) {
    const int32_t index = i < num ? this->coordIndex[i] : -1;
    if (index >= 0) {
      const SoX3DMesh::Corner corner = { index, 0, 0, 0 };
      corners.push_back(corner);
      continue;
    }
    if (corners.size() >= 3) mesh.addFace(&corners[0], int(corners.size()));
    corners.clear();
  }
  mesh.end(FALSE, 0.0f, FALSE);
  PRIVATE(this)->surface.set(mesh);
}

// Doc in parent
SbBool
SoX3DVolumeEmitter::emitParticle(SoX3DParticle & particle, SoX3DRandom & random)
{
  particle.position.setValue(0.0f, 0.0f, 0.0f);
  particle.velocity = random.getDirection(this->direction.getValue(), 0.0f);
  return PRIVATE(this)->surface.isEmpty() || PRIVATE(this)->surface.getPointInside(random, particle.position);
}

// Doc in parent
void
SoX3DVolumeEmitter::notify(SoNotList * list)
{
  // Also called when the coordinates change.
  const SoField * field = list->getLastField();
  if (field == &this->coord || field == &this->coordIndex) PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

// Doc in parent
void
SoX3DVolumeEmitter::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
