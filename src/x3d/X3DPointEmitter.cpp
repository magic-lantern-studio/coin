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
  \class SoX3DPointEmitter SoX3DPointEmitter.h Inventor/X3Dnodes/SoX3DPointEmitter.h
  \brief The SoX3DPointEmitter class is the X3D PointEmitter node.

  \ingroup coin_X3Dnodes

  Creates particles at a point. See ISO/IEC 19775-1, 40.4.6.
*/

/*!
  \var SoSFVec3f SoX3DPointEmitter::direction
  The direction of the particles. If the length is 0, they have random ones.
*/

/*!
  \var SoSFVec3f SoX3DPointEmitter::position
  Where the particles start.
*/

#include <Inventor/X3Dnodes/SoX3DPointEmitter.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DParticlesP.h"

SO_NODE_SOURCE(SoX3DPointEmitter);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DPointEmitter::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DPointEmitter);
}

/*!
  Constructor.
*/
SoX3DPointEmitter::SoX3DPointEmitter(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DPointEmitter);
  SO_X3D_ADD_FIELDS_PointEmitter();
}

/*!
  Destructor.
*/
SoX3DPointEmitter::~SoX3DPointEmitter()
{
}

// Doc in parent
SbBool
SoX3DPointEmitter::emitParticle(SoX3DParticle & particle, SoX3DRandom & random)
{
  particle.position = this->position.getValue();
  particle.velocity = random.getDirection(this->direction.getValue(), 0.0f);
  return TRUE;
}

#endif // HAVE_X3D
