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
  \class SoX3DExplosionEmitter SoX3DExplosionEmitter.h Inventor/X3Dnodes/SoX3DExplosionEmitter.h
  \brief The SoX3DExplosionEmitter class is the X3D ExplosionEmitter node.

  \ingroup coin_X3Dnodes

  Creates all particles at once at a point. They go in all directions. See ISO/IEC 19775-1, 40.4.3.

  To repeat it, set the \a enabled field of the SoX3DParticleSystem to \c TRUE when \a isActive has become \c FALSE.
*/

/*!
  \var SoSFVec3f SoX3DExplosionEmitter::position
  Where the particles start.
*/

#include <Inventor/X3Dnodes/SoX3DExplosionEmitter.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DParticlesP.h"

SO_NODE_SOURCE(SoX3DExplosionEmitter);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DExplosionEmitter::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DExplosionEmitter);
}

/*!
  Constructor.
*/
SoX3DExplosionEmitter::SoX3DExplosionEmitter(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DExplosionEmitter);
  SO_X3D_ADD_FIELDS_ExplosionEmitter();
}

/*!
  Destructor.
*/
SoX3DExplosionEmitter::~SoX3DExplosionEmitter()
{
}

// Doc in parent
SbBool
SoX3DExplosionEmitter::emitParticle(SoX3DParticle & particle, SoX3DRandom & random)
{
  particle.position = this->position.getValue();
  particle.velocity = random.getDirection();
  return TRUE;
}

// Doc in parent
SbBool
SoX3DExplosionEmitter::isExplosion(void) const
{
  return TRUE;
}

#endif // HAVE_X3D
