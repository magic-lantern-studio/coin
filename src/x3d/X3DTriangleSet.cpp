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
  \class SoX3DTriangleSet SoX3DTriangleSet.h Inventor/X3Dnodes/SoX3DTriangleSet.h
  \brief The SoX3DTriangleSet class is the X3D TriangleSet node.

  \ingroup coin_X3Dnodes

  A set of triangles, each made from the next three coordinates. There is always one
  color, normal and texture coordinate for each coordinate. See ISO/IEC
  19775-1, 11.4.13.
*/

#include <Inventor/X3Dnodes/SoX3DTriangleSet.h>

#include <cmath>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

SO_NODE_SOURCE(SoX3DTriangleSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTriangleSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTriangleSet);
}

/*!
  Constructor.
*/
SoX3DTriangleSet::SoX3DTriangleSet(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTriangleSet);
  SO_X3D_ADD_FIELDS_TriangleSet();
}

/*!
  Destructor.
*/
SoX3DTriangleSet::~SoX3DTriangleSet()
{
}

// Doc in parent
void
SoX3DTriangleSet::createFaces(SoX3DMesh & mesh)
{
  for (int i = 0; i + 2 < mesh.source.numcoords; i += 3) mesh.addTriangle(i, i + 1, i + 2);
  const float angle = this->normalPerVertex.getValue() ? float(M_PI) : 0.0f;
  mesh.end(this->normalPerVertex.getValue(), angle, TRUE);
}

#endif // HAVE_X3D
