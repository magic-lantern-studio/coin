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
  \class SoX3DNurbsSet SoX3DNurbsSet.h Inventor/X3Dnodes/SoX3DNurbsSet.h
  \brief The SoX3DNurbsSet class is the X3D NurbsSet node.

  \ingroup coin_X3Dnodes

  Surfaces which are drawn without gaps between them. See ISO/IEC 19775-1, 27.4.9.

  The surfaces must also be in SoX3DShape nodes, as this node does not draw anything. Those which have the same control points and weights
  along a border, in the same or the opposite order, get as many steps there as the one which needs the most.
*/

/*!
  \var SoSFNode SoX3DNurbsSet::metadata
  Information about the node.
*/

/*!
  \var SoMFNode SoX3DNurbsSet::addGeometry
  Event which adds nodes to \a geometry.
*/

/*!
  \var SoSFVec3f SoX3DNurbsSet::bboxCenter
  Center of the bounding box given by the author of the scene. Coin does not use it.
*/

/*!
  \var SoSFVec3f SoX3DNurbsSet::bboxSize
  Size of the bounding box, see \a bboxCenter.
*/

/*!
  \var SoMFNode SoX3DNurbsSet::geometry
  The surfaces.
*/

/*!
  \var SoMFNode SoX3DNurbsSet::removeGeometry
  Event which removes nodes from \a geometry.
*/

/*!
  \var SoSFFloat SoX3DNurbsSet::tessellationScale
  A factor for the tessellation of all the surfaces.
*/

#include <Inventor/X3Dnodes/SoX3DNurbsSet.h>

#include <Inventor/sensors/SoOneShotSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DNodeListEventsP.h"
#include "x3d/SoX3DNurbsP.h"

class SoX3DNurbsSetP : public SoX3DNodeListEvents {
public:
  SoX3DNurbsSetP(SoX3DNurbsSet * node)
    : SoX3DNodeListEvents(&node->addGeometry, &node->removeGeometry, &node->geometry), seams(node), sensor(changedCB, this) { }

  static void changedCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) { static_cast<SoX3DNurbsSetP *>(closure)->seams.notifyChanged(); }

  SoX3DNurbsSeams seams;
  SoOneShotSensor sensor;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DNurbsSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNurbsSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DNurbsSet);
}

/*!
  Constructor.
*/
SoX3DNurbsSet::SoX3DNurbsSet(void)
{
  PRIVATE(this) = NULL;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNurbsSet);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_NurbsSet();
  PRIVATE(this) = new SoX3DNurbsSetP(this);
}

/*!
  Destructor.
*/
SoX3DNurbsSet::~SoX3DNurbsSet()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DNurbsSet::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

// Doc in parent
void
SoX3DNurbsSet::notify(SoNotList * list)
{
  // Also called when a surface changes.
  if (PRIVATE(this)) {
    PRIVATE(this)->seams.invalidate();
    PRIVATE(this)->sensor.schedule();
  }
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
