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
  \class SoX3DNurbsCurve SoX3DNurbsCurve.h Inventor/X3Dnodes/SoX3DNurbsCurve.h
  \brief The SoX3DNurbsCurve class is the X3D NurbsCurve node.

  \ingroup coin_X3Dnodes

  A NURBS curve in space, which is drawn as a line. See ISO/IEC 19775-1, 27.4.4.

  The knots are not checked as strictly as the standard says: as many equal knots as the order are allowed at the
  ends, which most files have, as the curve then goes through the first and the last control point. The uniform
  vector which is used without knots is also like this, and is from 0 to 1. A closed curve has a periodic one.
*/

/*!
  \var SoSFNode SoX3DNurbsCurve::metadata
  Information about the node.
*/

/*!
  \var SoSFNode SoX3DNurbsCurve::controlPoint
  The control points. Any coordinate node can be used.
*/

/*!
  \var SoSFBool SoX3DNurbsCurve::closed
  Whether the curve is smooth where it meets itself. This needs the same control points at both ends, without other weights
  than one near them, and periodic knots, or none.
*/

/*!
  \var SoMFDouble SoX3DNurbsCurve::knot
  The knots, in ascending order. There is one for each control point, and as many more as the order. If the number is not right, a uniform vector is used.
*/

/*!
  \var SoSFInt32 SoX3DNurbsCurve::order
  The degree plus one. It can be from 2 to 32.
*/

/*!
  \var SoSFInt32 SoX3DNurbsCurve::tessellation
  How many steps the curve is drawn with. A negative number is multiplied with the number of control points. With 0, Coin chooses it.
*/

/*!
  \var SoMFDouble SoX3DNurbsCurve::weight
  The weight of each control point. If there are not enough, all of them are one.
*/

#include <Inventor/X3Dnodes/SoX3DNurbsCurve.h>

#include <mutex>

#include <Inventor/X3Dnodes/SoX3DCoordinate.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DNurbsP.h"

class SoX3DNurbsCurveP {
public:
  SoX3DNurbsCurveP(void) : coord(new SoX3DCoordinate), valid(FALSE) { this->coord->ref(); }
  ~SoX3DNurbsCurveP() { this->coord->unref(); }

  std::mutex mutex;
  SoX3DCoordinate * coord;
  SbBool valid;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DNurbsCurve);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNurbsCurve::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DNurbsCurve);
}

/*!
  Constructor.
*/
SoX3DNurbsCurve::SoX3DNurbsCurve(void)
{
  PRIVATE(this) = new SoX3DNurbsCurveP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNurbsCurve);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_NurbsCurve();
}

/*!
  Destructor.
*/
SoX3DNurbsCurve::~SoX3DNurbsCurve()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DNurbsCurve::getProperties(Properties & properties)
{
  const std::lock_guard<std::mutex> lock(PRIVATE(this)->mutex);
  if (!PRIVATE(this)->valid) {
    PRIVATE(this)->valid = TRUE;
    SoMFVec3f & point = PRIVATE(this)->coord->point;
    SoX3DNurbsPath path;
    int num = 0;
    if (path.set(this, FALSE)) {
      point.setNum(int(path.points.size()));
      SbVec3f * points = point.startEditing();
      for (size_t i = 0; i < path.points.size(); i++) {
        if (path.points[i].same == int(i)) points[num++].setValue(path.points[i].place);
      }
      point.finishEditing();
    }
    point.setNum(num);
  }
  properties.coord = PRIVATE(this)->coord;
  properties.color = NULL;
}

// Doc in parent
void
SoX3DNurbsCurve::createLines(SoX3DPolylines & lines)
{
  std::vector<SoX3DPolylines::Vertex> vertices(lines.source.numcoords);
  for (int i = 0; i < lines.source.numcoords; i++) {
    vertices[i].coord = i;
    vertices[i].color = 0;
  }
  if (!vertices.empty()) lines.add(&vertices[0], int(vertices.size()));
}

// Doc in parent
void
SoX3DNurbsCurve::notify(SoNotList * list)
{
  PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
