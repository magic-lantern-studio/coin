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
  \class SoX3DWindPhysicsModel SoX3DWindPhysicsModel.h Inventor/X3Dnodes/SoX3DWindPhysicsModel.h
  \brief The SoX3DWindPhysicsModel class is the X3D WindPhysicsModel node.

  \ingroup coin_X3Dnodes

  Wind which moves particles. See ISO/IEC 19775-1, 40.4.10.

  The force is 0.64615 times the square of the speed, times the \a surfaceArea of a particle. This is the formula
  in the standard, with a logarithm to the base 10. There is no effect if the \a mass or the area of the particles is 0.
*/

/*!
  \var SoSFVec3f SoX3DWindPhysicsModel::direction
  Where the wind goes. There is none if the length is 0.
*/

/*!
  \var SoSFFloat SoX3DWindPhysicsModel::gustiness
  How much the speed varies, as a proportion of it. It changes with each frame, for all particles.
*/

/*!
  \var SoSFFloat SoX3DWindPhysicsModel::speed
  The speed of the wind.
*/

/*!
  \var SoSFFloat SoX3DWindPhysicsModel::turbulence
  How much the direction varies for each particle, from 0 to 1. With 1, it can be any direction.
*/

#include <Inventor/X3Dnodes/SoX3DWindPhysicsModel.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DParticlesP.h"

SO_NODE_SOURCE(SoX3DWindPhysicsModel);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DWindPhysicsModel::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DWindPhysicsModel);
}

/*!
  Constructor.
*/
SoX3DWindPhysicsModel::SoX3DWindPhysicsModel(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DWindPhysicsModel);
  SO_X3D_ADD_FIELDS_WindPhysicsModel();
}

/*!
  Destructor.
*/
SoX3DWindPhysicsModel::~SoX3DWindPhysicsModel()
{
}

// Doc in parent
void
SoX3DWindPhysicsModel::addForces(SoX3DParticleForces & forces, const float area, SoX3DRandom & random)
{
  const float now = random.vary(SbMax(this->speed.getValue(), 0.0f), SbMax(this->gustiness.getValue(), 0.0f));
  const float strength = 0.64615f * now * now * area;
  if (strength > 0.0f) forces.addWind(this->direction.getValue(), strength, this->turbulence.getValue());
}

#endif // HAVE_X3D
