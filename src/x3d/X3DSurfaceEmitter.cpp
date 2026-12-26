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
  \class SoX3DSurfaceEmitter SoX3DSurfaceEmitter.h Inventor/X3Dnodes/SoX3DSurfaceEmitter.h
  \brief The SoX3DSurfaceEmitter class is the X3D SurfaceEmitter node.

  \ingroup coin_X3Dnodes

  Creates particles on the surface of a geometry node. They move in the direction of the normal, and if the \a solid field of
  the geometry is \c FALSE, also in the opposite one. See ISO/IEC 19775-1, 40.4.8.

  Each part of the surface gets as many particles as its area requires. There are none if the geometry has no surface.
*/

/*!
  \var SoMFInt32 SoX3DSurfaceEmitter::set_coordIndex
  Event which changes \a coordIndex.
*/

/*!
  \var SoMFInt32 SoX3DSurfaceEmitter::coordIndex
  The standard does not describe this field. Coin does not use it.
*/

/*!
  \var SoSFNode SoX3DSurfaceEmitter::surface
  The geometry node. It is not drawn.
*/

#include <Inventor/X3Dnodes/SoX3DSurfaceEmitter.h>

#include "x3d/SoX3DInputFieldsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DParticlesP.h"

class SoX3DSurfaceEmitterP : public SoX3DInputFields {
public:
  SoX3DSurface surface;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DSurfaceEmitter);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSurfaceEmitter::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSurfaceEmitter);
}

/*!
  Constructor.
*/
SoX3DSurfaceEmitter::SoX3DSurfaceEmitter(void)
{
  PRIVATE(this) = new SoX3DSurfaceEmitterP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSurfaceEmitter);
  SO_X3D_ADD_FIELDS_SurfaceEmitter();
  PRIVATE(this)->add(&this->set_coordIndex, &this->coordIndex);
}

/*!
  Destructor.
*/
SoX3DSurfaceEmitter::~SoX3DSurfaceEmitter()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DSurfaceEmitter::prepareParticles(void)
{
  PRIVATE(this)->surface.set(this->surface.getValue());
}

// Doc in parent
SbBool
SoX3DSurfaceEmitter::emitParticle(SoX3DParticle & particle, SoX3DRandom & random)
{
  if (!PRIVATE(this)->surface.getPointOn(random, particle.position, particle.velocity)) return FALSE;
  if (!PRIVATE(this)->surface.isSolid() && random.get() < 0.5f) particle.velocity.negate();
  return TRUE;
}

// Doc in parent
void
SoX3DSurfaceEmitter::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
