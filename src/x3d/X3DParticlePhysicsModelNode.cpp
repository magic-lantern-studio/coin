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
