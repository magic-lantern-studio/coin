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
  \class SoX3DHAnimSegment SoX3DHAnimSegment.h Inventor/X3Dnodes/SoX3DHAnimSegment.h
  \brief The SoX3DHAnimSegment class is the X3D HAnimSegment node.

  \ingroup coin_X3Dnodes

  A part of the body between the joints of an SoX3DHAnimHumanoid. See ISO/IEC 19775-1, 26.3.4, and ISO/IEC 19774, 6.4.

  The displacers move the points of the shapes which use the node in \a coord. The fields of that node do not change. Normals
  which are not given are calculated again.
*/

/*!
  \var SoSFVec3f SoX3DHAnimSegment::centerOfMass
  The center of mass. Coin does not use it.
*/

/*!
  \var SoSFNode SoX3DHAnimSegment::coord
  The coordinates of the mesh, which the shapes in this node also use.
*/

/*!
  \var SoMFNode SoX3DHAnimSegment::displacers
  SoX3DHAnimDisplacer nodes for the mesh.
*/

/*!
  \var SoSFFloat SoX3DHAnimSegment::mass
  The mass, or 0 if it is not known. Coin does not use it.
*/

/*!
  \var SoMFFloat SoX3DHAnimSegment::momentsOfInertia
  A matrix with 3 x 3 values. Coin does not use it.
*/

/*!
  \var SoSFString SoX3DHAnimSegment::name
  The name of the segment, for example "l_thigh".
*/

#include <Inventor/X3Dnodes/SoX3DHAnimSegment.h>

#include <Inventor/X3Dnodes/SoX3DHAnimDisplacer.h>

#include "coindefs.h"
#include "x3d/SoX3DDeformerP.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DHAnimSegmentP : public SoX3DDeformer {
public:
  SoX3DHAnimSegmentP(const SoX3DHAnimSegment * node) : master(node), current(FALSE) { }

  SbBool deform(Vectors & coords) override;
  SbBool deformNormals(Vectors & COIN_UNUSED_ARG(normals)) override { return FALSE; }

  const SoX3DHAnimSegment * master;
  SbBool current; // whether the deformer has the node in the field
};

#define PRIVATE(obj) ((obj)->pimpl)

SbBool
SoX3DHAnimSegmentP::deform(Vectors & coords)
{
  SbBool moved = FALSE;
  for (int i = 0; i < this->master->displacers.getNum(); i++) {
    const SoNode * node = this->master->displacers[i];
    if (!node || !node->isOfType(SoX3DHAnimDisplacer::getClassTypeId())) continue;
    const SoX3DHAnimDisplacer * displacer = static_cast<const SoX3DHAnimDisplacer *>(node);
    const float weight = displacer->weight.getValue();
    if (weight == 0.0f) continue;
    const int num = SbMin(displacer->coordIndex.getNum(), displacer->displacements.getNum());
    for (int j = 0; j < num; j++) {
      const int32_t index = displacer->coordIndex[j];
      if (index < 0 || size_t(index) >= coords.size()) continue;
      coords[index] += displacer->displacements[j] * weight;
      moved = TRUE;
    }
  }
  return moved;
}

SO_NODE_SOURCE(SoX3DHAnimSegment);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DHAnimSegment::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DHAnimSegment);
}

/*!
  Constructor.
*/
SoX3DHAnimSegment::SoX3DHAnimSegment(void)
{
  PRIVATE(this) = new SoX3DHAnimSegmentP(this);
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DHAnimSegment);
  SO_X3D_ADD_FIELDS_HAnimSegment();
}

/*!
  Destructor.
*/
SoX3DHAnimSegment::~SoX3DHAnimSegment()
{
  // This causes notifications, as the coordinates get back their own values.
  SoX3DHAnimSegmentP * deformer = PRIVATE(this);
  PRIVATE(this) = NULL;
  delete deformer;
}

// Doc in parent
SoChildList *
SoX3DHAnimSegment::getChildren(void) const
{
  // This is called before the shapes are used, and also when the node is destroyed.
  if (PRIVATE(this) && !PRIVATE(this)->current) {
    PRIVATE(this)->current = TRUE;
    PRIVATE(this)->setNodes(this->displacers.getNum() ? this->coord.getValue() : NULL, NULL);
  }
  return inherited::getChildren();
}

// Doc in parent
void
SoX3DHAnimSegment::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->current = FALSE;
}

// Doc in parent
void
SoX3DHAnimSegment::notify(SoNotList * list)
{
  if (PRIVATE(this)) {
    const SoField * field = list->getLastField();
    if (field == &this->coord || field == &this->displacers) {
      PRIVATE(this)->current = FALSE;
      if (!this->coord.isConnected() && !this->displacers.isConnected()) (void) this->getChildren();
      PRIVATE(this)->invalidate();
    }
  }
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
