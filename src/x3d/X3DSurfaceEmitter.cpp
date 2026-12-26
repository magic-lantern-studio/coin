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
  \class SoX3DSurfaceEmitter SoX3DSurfaceEmitter.h Inventor/X3Dnodes/SoX3DSurfaceEmitter.h
  \brief The SoX3DSurfaceEmitter class is the X3D SurfaceEmitter node.

  \ingroup coin_X3Dnodes

  Creates particles on the surface of a geometry node. They move in the direction of the normal, and if the \a solid field of
  the geometry is \c FALSE, also in the opposite one. See ISO/IEC 19775-1, 40.4.8.

  Each part of the surface gets as many particles as its area requires. There are none if the geometry has no surface.
*/

/*!
  \var SoMFInt32 SoX3DSurfaceEmitter::set_coordIndex
  Event which changes \a coordIndex.
*/

/*!
  \var SoMFInt32 SoX3DSurfaceEmitter::coordIndex
  The standard does not describe this field. Coin does not use it.
*/

/*!
  \var SoSFNode SoX3DSurfaceEmitter::surface
  The geometry node. It is not drawn.
*/

#include <Inventor/X3Dnodes/SoX3DSurfaceEmitter.h>

#include "x3d/SoX3DInputFieldsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DParticlesP.h"

class SoX3DSurfaceEmitterP : public SoX3DInputFields {
public:
  SoX3DSurface surface;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DSurfaceEmitter);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSurfaceEmitter::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSurfaceEmitter);
}

/*!
  Constructor.
*/
SoX3DSurfaceEmitter::SoX3DSurfaceEmitter(void)
{
  PRIVATE(this) = new SoX3DSurfaceEmitterP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSurfaceEmitter);
  SO_X3D_ADD_FIELDS_SurfaceEmitter();
  PRIVATE(this)->add(&this->set_coordIndex, &this->coordIndex);
}

/*!
  Destructor.
*/
SoX3DSurfaceEmitter::~SoX3DSurfaceEmitter()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DSurfaceEmitter::prepareParticles(void)
{
  PRIVATE(this)->surface.set(this->surface.getValue());
}

// Doc in parent
SbBool
SoX3DSurfaceEmitter::emitParticle(SoX3DParticle & particle, SoX3DRandom & random)
{
  if (!PRIVATE(this)->surface.getPointOn(random, particle.position, particle.velocity)) return FALSE;
  if (!PRIVATE(this)->surface.isSolid() && random.get() < 0.5f) particle.velocity.negate();
  return TRUE;
}

// Doc in parent
void
SoX3DSurfaceEmitter::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
