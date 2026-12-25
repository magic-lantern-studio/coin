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
  \class SoX3DNurbsSurfaceGeometryNode SoX3DNurbsSurfaceGeometryNode.h Inventor/X3Dnodes/SoX3DNurbsSurfaceGeometryNode.h
  \brief The SoX3DNurbsSurfaceGeometryNode class is the base class of X3D NURBS surfaces.

  \ingroup coin_X3Dnodes

  See ISO/IEC 19775-1, 27.3.2, and SoX3DNurbsCurve for the knots.

  The surface is made of triangles, with normals which are calculated from the curves. Their number does not depend on the viewer.
  Surfaces which have the same control points along a border are drawn without gaps if they have the same tessellation. See
  SoX3DNurbsSet for other cases.

  \a texCoord nodes with one value for each control point use the knots and weights of the surface.
*/

/*!
  \var SoSFNode SoX3DNurbsSurfaceGeometryNode::metadata
  Information about the node.
*/

/*!
  \var SoSFNode SoX3DNurbsSurfaceGeometryNode::controlPoint
  The control points, first those along u with the lowest v. Any coordinate node can be used.
*/

/*!
  \var SoSFBool SoX3DNurbsSurfaceGeometryNode::solid
  Whether only the front is visible. Default value is \c TRUE. The front is where u goes to the right
  and v goes up.
*/

/*!
  \var SoSFNode SoX3DNurbsSurfaceGeometryNode::texCoord
  An SoX3DNurbsTextureCoordinate node, or texture coordinates with a value for each control point. If \c NULL, the
  image covers the surface once.
*/

/*!
  \var SoSFBool SoX3DNurbsSurfaceGeometryNode::uClosed
  Whether the surface is smooth where it meets itself. This needs the same control points at both ends, without other
  weights than one near them, and periodic knots, or none.
*/

/*!
  \var SoSFInt32 SoX3DNurbsSurfaceGeometryNode::uDimension
  The number of control points along u.
*/

/*!
  \var SoMFDouble SoX3DNurbsSurfaceGeometryNode::uKnot
  The knots, in ascending order. There is one for each control point, and as many more as the order. If the number is not right, a uniform vector is used.
*/

/*!
  \var SoSFInt32 SoX3DNurbsSurfaceGeometryNode::uOrder
  The degree plus one. It can be from 2 to 32.
*/

/*!
  \var SoSFInt32 SoX3DNurbsSurfaceGeometryNode::uTessellation
  How many steps the surface is drawn with. A negative number is multiplied with the number of control points. With 0, Coin chooses it.
*/

/*!
  \var SoSFBool SoX3DNurbsSurfaceGeometryNode::vClosed
  See \a uClosed.
*/

/*!
  \var SoSFInt32 SoX3DNurbsSurfaceGeometryNode::vDimension
  See \a uDimension.
*/

/*!
  \var SoMFDouble SoX3DNurbsSurfaceGeometryNode::vKnot
  See \a uKnot.
*/

/*!
  \var SoSFInt32 SoX3DNurbsSurfaceGeometryNode::vOrder
  See \a uOrder.
*/

/*!
  \var SoSFInt32 SoX3DNurbsSurfaceGeometryNode::vTessellation
  See \a uTessellation.
*/

/*!
  \var SoMFDouble SoX3DNurbsSurfaceGeometryNode::weight
  The weight of each control point. If there are not enough, all of them are one.
*/

#include <Inventor/X3Dnodes/SoX3DNurbsSurfaceGeometryNode.h>

#include <mutex>

#include <Inventor/X3Dnodes/SoX3DCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DNormal.h>

#include "coindefs.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DNurbsP.h"

class SoX3DNurbsSurfaceGeometryNodeP {
public:
  SoX3DNurbsSurfaceGeometryNodeP(void) : valid(FALSE), isinset(FALSE) { this->steps[0] = this->steps[1] = 0; }

  std::mutex mutex;
  SoX3DNurbsShape shape;
  SbBool valid;
  // From an SoX3DNurbsSet, if it is in one.
  SbBool isinset;
  int steps[2];
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_ABSTRACT_SOURCE(SoX3DNurbsSurfaceGeometryNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNurbsSurfaceGeometryNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DNurbsSurfaceGeometryNode);
}

/*!
  Constructor.
*/
SoX3DNurbsSurfaceGeometryNode::SoX3DNurbsSurfaceGeometryNode(void)
{
  PRIVATE(this) = new SoX3DNurbsSurfaceGeometryNodeP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNurbsSurfaceGeometryNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DNurbsSurfaceGeometryNode();
}

/*!
  Destructor.
*/
SoX3DNurbsSurfaceGeometryNode::~SoX3DNurbsSurfaceGeometryNode()
{
  delete PRIVATE(this);
}

/*!
  Implemented in subclasses to add contours to \a trimming. The default has none.
*/
void
SoX3DNurbsSurfaceGeometryNode::getTrimming(SoX3DNurbsTrimming & COIN_UNUSED_ARG(trimming))
{
}

// Doc in parent
void
SoX3DNurbsSurfaceGeometryNode::getProperties(Properties & properties)
{
  const std::lock_guard<std::mutex> lock(PRIVATE(this)->mutex);
  int steps[2] = { 0, 0 };
  const SbBool isinset = SoX3DNurbsSeams::getSteps(this, steps);
  if (!PRIVATE(this)->valid || isinset != PRIVATE(this)->isinset || steps[0] != PRIVATE(this)->steps[0] || steps[1] != PRIVATE(this)->steps[1]) {
    PRIVATE(this)->valid = TRUE;
    PRIVATE(this)->isinset = isinset;
    PRIVATE(this)->steps[0] = steps[0];
    PRIVATE(this)->steps[1] = steps[1];
    SoX3DNurbsNet net;
    if (net.set(this)) {
      if (!isinset) {
        steps[0] = SoX3DNurbsNet::getSteps(net.getBasis(0), this->uTessellation.getValue(), TRUE);
        steps[1] = SoX3DNurbsNet::getSteps(net.getBasis(1), this->vTessellation.getValue(), TRUE);
      }
      SoX3DNurbsTrimming trimming;
      this->getTrimming(trimming);
      PRIVATE(this)->shape.set(net, steps[0], steps[1], trimming, this->texCoord.getValue());
    }
    else PRIVATE(this)->shape.clear();
    this->invalidateMesh();
  }
  properties.coord = PRIVATE(this)->shape.coord;
  properties.color = NULL;
  properties.normal = PRIVATE(this)->shape.normal;
  properties.texcoord = PRIVATE(this)->shape.texcoord;
  properties.ccw = TRUE;
  properties.solid = this->solid.getValue();
}

// Doc in parent
void
SoX3DNurbsSurfaceGeometryNode::createFaces(SoX3DMesh & mesh)
{
  PRIVATE(this)->shape.addTo(mesh);
}

// Doc in parent
void
SoX3DNurbsSurfaceGeometryNode::notify(SoNotList * list)
{
  PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
