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
  \class SoX3DBoundedPhysicsModel SoX3DBoundedPhysicsModel.h Inventor/X3Dnodes/SoX3DBoundedPhysicsModel.h
  \brief The SoX3DBoundedPhysicsModel class is the X3D BoundedPhysicsModel node.

  \ingroup coin_X3Dnodes

  A surface which reflects particles on both sides. They do not lose any energy. See ISO/IEC 19775-1, 40.4.1.

  The size of the particles is not taken into account.
*/

/*!
  \var SoSFNode SoX3DBoundedPhysicsModel::geometry
  The geometry node with the surface. It is not drawn.
*/

#include <Inventor/X3Dnodes/SoX3DBoundedPhysicsModel.h>

#include "coindefs.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DParticlesP.h"

class SoX3DBoundedPhysicsModelP {
public:
  SoX3DSurface surface;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DBoundedPhysicsModel);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DBoundedPhysicsModel::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DBoundedPhysicsModel);
}

/*!
  Constructor.
*/
SoX3DBoundedPhysicsModel::SoX3DBoundedPhysicsModel(void)
{
  PRIVATE(this) = new SoX3DBoundedPhysicsModelP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DBoundedPhysicsModel);
  SO_X3D_ADD_FIELDS_BoundedPhysicsModel();
}

/*!
  Destructor.
*/
SoX3DBoundedPhysicsModel::~SoX3DBoundedPhysicsModel()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DBoundedPhysicsModel::addForces(SoX3DParticleForces & forces, const float COIN_UNUSED_ARG(area), SoX3DRandom & COIN_UNUSED_ARG(random))
{
  PRIVATE(this)->surface.set(this->geometry.getValue());
  if (!PRIVATE(this)->surface.isEmpty()) forces.addBounds(&PRIVATE(this)->surface);
}

#undef PRIVATE

#endif // HAVE_X3D
