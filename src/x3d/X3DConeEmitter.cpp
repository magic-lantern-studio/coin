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
  \class SoX3DConeEmitter SoX3DConeEmitter.h Inventor/X3Dnodes/SoX3DConeEmitter.h
  \brief The SoX3DConeEmitter class is the X3D ConeEmitter node.

  \ingroup coin_X3Dnodes

  Creates particles at a point, which move away from it inside a cone. See ISO/IEC 19775-1, 40.4.2.
*/

/*!
  \var SoSFFloat SoX3DConeEmitter::angle
  The angle between the axis and the side of the cone. With pi, the particles go in all directions.
*/

/*!
  \var SoSFVec3f SoX3DConeEmitter::direction
  The axis of the cone. If the length is 0, the particles go in all directions.
*/

/*!
  \var SoSFVec3f SoX3DConeEmitter::position
  Where the particles start.
*/

#include <Inventor/X3Dnodes/SoX3DConeEmitter.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DParticlesP.h"

SO_NODE_SOURCE(SoX3DConeEmitter);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DConeEmitter::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DConeEmitter);
}

/*!
  Constructor.
*/
SoX3DConeEmitter::SoX3DConeEmitter(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DConeEmitter);
  SO_X3D_ADD_FIELDS_ConeEmitter();
}

/*!
  Destructor.
*/
SoX3DConeEmitter::~SoX3DConeEmitter()
{
}

// Doc in parent
SbBool
SoX3DConeEmitter::emitParticle(SoX3DParticle & particle, SoX3DRandom & random)
{
  particle.position = this->position.getValue();
  particle.velocity = random.getDirection(this->direction.getValue(), this->angle.getValue());
  return TRUE;
}

#endif // HAVE_X3D
