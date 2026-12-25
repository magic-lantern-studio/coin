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
  \class SoX3DNurbsTrimmedSurface SoX3DNurbsTrimmedSurface.h Inventor/X3Dnodes/SoX3DNurbsTrimmedSurface.h
  \brief The SoX3DNurbsTrimmedSurface class is the X3D NurbsTrimmedSurface node.

  \ingroup coin_X3Dnodes

  A NURBS surface with holes, or with another border. See ISO/IEC 19775-1, 27.2.5 and 27.4.14.

  The contours are in the parameter space of the surface, so their range is that of the knots. If the outermost contour is
  clockwise, which the standard does not allow, it is a hole in the whole surface. Contours which are not closed
  are closed with a line.
*/

/*!
  \var SoMFNode SoX3DNurbsTrimmedSurface::addTrimmingContour
  Event which adds nodes to \a trimmingContour.
*/

/*!
  \var SoMFNode SoX3DNurbsTrimmedSurface::removeTrimmingContour
  Event which removes nodes from \a trimmingContour.
*/

/*!
  \var SoMFNode SoX3DNurbsTrimmedSurface::trimmingContour
  SoX3DContour2D nodes. The surface is inside counterclockwise contours, and outside of clockwise ones in them. If there are none, all of it is drawn.
*/

#include <Inventor/X3Dnodes/SoX3DNurbsTrimmedSurface.h>

#include <Inventor/X3Dnodes/SoX3DContour2D.h>
#include <Inventor/errors/SoDebugError.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DNodeListEventsP.h"
#include "x3d/SoX3DNurbsP.h"

class SoX3DNurbsTrimmedSurfaceP : public SoX3DNodeListEvents {
public:
  SoX3DNurbsTrimmedSurfaceP(SoX3DNurbsTrimmedSurface * node)
    : SoX3DNodeListEvents(&node->addTrimmingContour, &node->removeTrimmingContour, &node->trimmingContour) { }
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DNurbsTrimmedSurface);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNurbsTrimmedSurface::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DNurbsTrimmedSurface);
}

/*!
  Constructor.
*/
SoX3DNurbsTrimmedSurface::SoX3DNurbsTrimmedSurface(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNurbsTrimmedSurface);
  SO_X3D_ADD_FIELDS_NurbsTrimmedSurface();
  PRIVATE(this) = new SoX3DNurbsTrimmedSurfaceP(this);
}

/*!
  Destructor.
*/
SoX3DNurbsTrimmedSurface::~SoX3DNurbsTrimmedSurface()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DNurbsTrimmedSurface::getTrimming(SoX3DNurbsTrimming & trimming)
{
  SbBool isopen = FALSE;
  for (int i = 0; i < this->trimmingContour.getNum(); i++) {
    SoNode * node = this->trimmingContour[i];
    if (!node || !node->isOfType(SoX3DContour2D::getClassTypeId())) continue;
    const SoMFNode & children = static_cast<SoX3DContour2D *>(node)->children;
    SoX3DNurbsTrimming::Loop loop;
    double size = 0.0, gap = 0.0;
    for (int j = 0; j < children.getNum(); j++) {
      SoX3DNurbsPath path;
      if (!path.set(children[j], TRUE)) continue;
      for (size_t k = 0; k < path.points.size(); k++) {
        if (path.points[k].same != int(k)) continue;
        const SbVec2d point(path.points[k].place[0], path.points[k].place[1]);
        if (!loop.empty()) {
          if (k == 0) gap = SbMax(gap, (point - loop.back()).length());
          size = SbMax(size, (point - loop[0]).length());
        }
        // A point which is only different because of rounding would make very small triangles.
        if (k == 0 && !loop.empty() && (point - loop.back()).length() <= 1e-6 * size) continue;
        loop.push_back(point);
      }
    }
    if (loop.size() < 3) continue;
    gap = SbMax(gap, (loop.back() - loop.front()).length());
    if (gap > 1e-3 * size) isopen = TRUE;
    if ((loop.back() - loop.front()).length() <= 1e-6 * size) loop.pop_back();
    trimming.add(loop);
  }
  if (isopen) SoDebugError::postWarning("SoX3DNurbsTrimmedSurface", "A contour is not closed. A line is added.");
}

// Doc in parent
void
SoX3DNurbsTrimmedSurface::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
