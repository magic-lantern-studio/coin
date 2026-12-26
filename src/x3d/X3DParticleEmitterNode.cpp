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
  \class SoX3DParticleEmitterNode SoX3DParticleEmitterNode.h Inventor/X3Dnodes/SoX3DParticleEmitterNode.h
  \brief The SoX3DParticleEmitterNode class is the base class of X3D nodes which create particles.

  \ingroup coin_X3Dnodes

  Subclasses are for the \a emitter field of SoX3DParticleSystem. See ISO/IEC 19775-1, 40.3.1.
*/

/*!
  \var SoSFNode SoX3DParticleEmitterNode::metadata
  Information about the node.
*/

/*!
  \var SoSFFloat SoX3DParticleEmitterNode::mass
  The mass of each particle. Forces have no effect if it is 0.
*/

/*!
  \var SoSFFloat SoX3DParticleEmitterNode::speed
  The speed particles start with.
*/

/*!
  \var SoSFFloat SoX3DParticleEmitterNode::surfaceArea
  The area of each particle, for wind.
*/

/*!
  \var SoSFFloat SoX3DParticleEmitterNode::variation
  How much the speed varies, as a proportion of it. With 0.25, it is from 75% to 125% of the value. It is never negative.
*/

#include <Inventor/X3Dnodes/SoX3DParticleEmitterNode.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DParticleEmitterNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DParticleEmitterNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DParticleEmitterNode);
}

/*!
  Constructor.
*/
SoX3DParticleEmitterNode::SoX3DParticleEmitterNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DParticleEmitterNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DParticleEmitterNode();
}

/*!
  Destructor.
*/
SoX3DParticleEmitterNode::~SoX3DParticleEmitterNode()
{
}

/*!
  Called before particles are created, each time the system changes. The default method does nothing.
*/
void
SoX3DParticleEmitterNode::prepareParticles(void)
{
}

/*!
  \fn SbBool SoX3DParticleEmitterNode::emitParticle(SoX3DParticle & particle, SoX3DRandom & random)
  Implemented in subclasses to set the position of a new \a particle, and its velocity for a speed of 1. Returns \c FALSE
  if there can not be one.
*/

/*!
  Returns \c TRUE if all particles are created at the same time. The default method returns \c FALSE.
*/
SbBool
SoX3DParticleEmitterNode::isExplosion(void) const
{
  return FALSE;
}

#endif // HAVE_X3D
