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
  \class SoX3DContour2D SoX3DContour2D.h Inventor/X3Dnodes/SoX3DContour2D.h
  \brief The SoX3DContour2D class is the X3D Contour2D node.

  \ingroup coin_X3Dnodes

  A closed curve in the parameter space of an SoX3DNurbsTrimmedSurface node. See ISO/IEC 19775-1, 27.4.1.
*/

/*!
  \var SoSFNode SoX3DContour2D::metadata
  Information about the node.
*/

/*!
  \var SoMFNode SoX3DContour2D::addChildren
  Event which adds nodes to \a children.
*/

/*!
  \var SoMFNode SoX3DContour2D::children
  The SoX3DNurbsCurve2D and SoX3DContourPolyline2D nodes, in their order along the contour. Each one starts where the one before it ends.
*/

/*!
  \var SoMFNode SoX3DContour2D::removeChildren
  Event which removes nodes from \a children.
*/

#include <Inventor/X3Dnodes/SoX3DContour2D.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DNodeListEventsP.h"

class SoX3DContour2DP : public SoX3DNodeListEvents {
public:
  SoX3DContour2DP(SoX3DContour2D * node) : SoX3DNodeListEvents(&node->addChildren, &node->removeChildren, &node->children) { }
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DContour2D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DContour2D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DContour2D);
}

/*!
  Constructor.
*/
SoX3DContour2D::SoX3DContour2D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DContour2D);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_Contour2D();
  PRIVATE(this) = new SoX3DContour2DP(this);
}

/*!
  Destructor.
*/
SoX3DContour2D::~SoX3DContour2D()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DContour2D::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
