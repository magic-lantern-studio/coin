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
