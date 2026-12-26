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
