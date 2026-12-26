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
  \class SoX3DVolumeEmitter SoX3DVolumeEmitter.h Inventor/X3Dnodes/SoX3DVolumeEmitter.h
  \brief The SoX3DVolumeEmitter class is the X3D VolumeEmitter node.

  \ingroup coin_X3Dnodes

  Creates particles inside of a closed volume. See ISO/IEC 19775-1, 40.4.9. If there are no faces, they start at the origin. If the
  faces do not surround any volume, there are no particles.
*/

/*!
  \var SoMFInt32 SoX3DVolumeEmitter::set_coordIndex
  Event which changes \a coordIndex.
*/

/*!
  \var SoSFNode SoX3DVolumeEmitter::coord
  The coordinates, for example an SoX3DCoordinate node.
*/

/*!
  \var SoMFInt32 SoX3DVolumeEmitter::coordIndex
  The coordinates of the faces around the volume, with -1 after each face. Nothing is drawn for them.
*/

/*!
  \var SoSFVec3f SoX3DVolumeEmitter::direction
  The direction of the particles. If the length is 0, they have random ones.
*/

/*!
  \var SoSFBool SoX3DVolumeEmitter::internal
  The standard does not describe this field. Coin does not use it.
*/

#include <Inventor/X3Dnodes/SoX3DVolumeEmitter.h>

#include <vector>

#include "x3d/SoX3DInputFieldsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DParticlesP.h"

class SoX3DVolumeEmitterP : public SoX3DInputFields {
public:
  SoX3DVolumeEmitterP(void) : valid(FALSE) { }
  SoX3DSurface surface;
  SbBool valid;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DVolumeEmitter);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DVolumeEmitter::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DVolumeEmitter);
}

/*!
  Constructor.
*/
SoX3DVolumeEmitter::SoX3DVolumeEmitter(void)
{
  PRIVATE(this) = new SoX3DVolumeEmitterP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DVolumeEmitter);
  SO_X3D_ADD_FIELDS_VolumeEmitter();
  PRIVATE(this)->add(&this->set_coordIndex, &this->coordIndex);
}

/*!
  Destructor.
*/
SoX3DVolumeEmitter::~SoX3DVolumeEmitter()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DVolumeEmitter::prepareParticles(void)
{
  if (PRIVATE(this)->valid) return;
  PRIVATE(this)->valid = TRUE;
  SoX3DMesh mesh;
  mesh.begin(SoX3DMesh::Source(this->coord.getValue(), NULL, NULL, NULL), TRUE);
  std::vector<SoX3DMesh::Corner> corners;
  const int num = this->coordIndex.getNum();
  for (int i = 0; mesh.source.numcoords > 0 && i <= num; i++) {
    const int32_t index = i < num ? this->coordIndex[i] : -1;
    if (index >= 0) {
      const SoX3DMesh::Corner corner = { index, 0, 0, 0 };
      corners.push_back(corner);
      continue;
    }
    if (corners.size() >= 3) mesh.addFace(&corners[0], int(corners.size()));
    corners.clear();
  }
  mesh.end(FALSE, 0.0f, FALSE);
  PRIVATE(this)->surface.set(mesh);
}

// Doc in parent
SbBool
SoX3DVolumeEmitter::emitParticle(SoX3DParticle & particle, SoX3DRandom & random)
{
  particle.position.setValue(0.0f, 0.0f, 0.0f);
  particle.velocity = random.getDirection(this->direction.getValue(), 0.0f);
  return PRIVATE(this)->surface.isEmpty() || PRIVATE(this)->surface.getPointInside(random, particle.position);
}

// Doc in parent
void
SoX3DVolumeEmitter::notify(SoNotList * list)
{
  // Also called when the coordinates change.
  const SoField * field = list->getLastField();
  if (field == &this->coord || field == &this->coordIndex) PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

// Doc in parent
void
SoX3DVolumeEmitter::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
