// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2026 Wizzer Works
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  For information concerning this source file, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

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
