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
