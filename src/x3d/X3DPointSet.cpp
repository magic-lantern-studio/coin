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
  \class SoX3DPointSet SoX3DPointSet.h Inventor/X3Dnodes/SoX3DPointSet.h
  \brief The SoX3DPointSet class is the X3D PointSet node.

  \ingroup coin_X3Dnodes

  A set of points, with one color for each coordinate. See ISO/IEC 19775-1,
  11.4.11.
*/

#include <Inventor/X3Dnodes/SoX3DPointSet.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

SO_NODE_SOURCE(SoX3DPointSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DPointSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DPointSet);
}

/*!
  Constructor.
*/
SoX3DPointSet::SoX3DPointSet(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DPointSet);
  SO_X3D_ADD_FIELDS_PointSet();
}

/*!
  Destructor.
*/
SoX3DPointSet::~SoX3DPointSet()
{
}

// Doc in parent
void
SoX3DPointSet::createLines(SoX3DPolylines & lines)
{
  for (int i = 0; i < lines.source.numcoords; i++) {
    const SoX3DPolylines::Vertex vertex = { i, i };
    lines.add(&vertex, 1);
  }
}

// Doc in parent
SbBool
SoX3DPointSet::isPoints(void) const
{
  return TRUE;
}

#endif // HAVE_X3D
