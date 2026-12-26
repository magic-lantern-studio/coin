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
  \class SoX3DParticlePhysicsModelNode SoX3DParticlePhysicsModelNode.h Inventor/X3Dnodes/SoX3DParticlePhysicsModelNode.h
  \brief The SoX3DParticlePhysicsModelNode class is the base class of X3D nodes which move particles.

  \ingroup coin_X3Dnodes

  Subclasses are for the \a physics field of SoX3DParticleSystem. See ISO/IEC 19775-1, 40.3.2.
*/

/*!
  \var SoSFNode SoX3DParticlePhysicsModelNode::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DParticlePhysicsModelNode::enabled
  Whether the particles are affected.
*/

#include <Inventor/X3Dnodes/SoX3DParticlePhysicsModelNode.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DParticlePhysicsModelNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DParticlePhysicsModelNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DParticlePhysicsModelNode);
}

/*!
  Constructor.
*/
SoX3DParticlePhysicsModelNode::SoX3DParticlePhysicsModelNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DParticlePhysicsModelNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DParticlePhysicsModelNode();
}

/*!
  Destructor.
*/
SoX3DParticlePhysicsModelNode::~SoX3DParticlePhysicsModelNode()
{
}

/*!
  \fn void SoX3DParticlePhysicsModelNode::addForces(SoX3DParticleForces & forces, const float area, SoX3DRandom & random)
  Implemented in subclasses to add what they do to particles with the given surface \a area. It is called each time the system changes.
*/

#endif // HAVE_X3D
