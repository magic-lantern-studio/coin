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
  \class SoX3DTriangleFanSet SoX3DTriangleFanSet.h Inventor/X3Dnodes/SoX3DTriangleFanSet.h
  \brief The SoX3DTriangleFanSet class is the X3D TriangleFanSet node.

  \ingroup coin_X3Dnodes

  A set of triangle fans, made from consecutive coordinates. There is always one
  color, normal and texture coordinate for each coordinate. See ISO/IEC
  19775-1, 11.4.12.
*/

/*!
  \var SoMFInt32 SoX3DTriangleFanSet::fanCount
  The number of coordinates in each fan. Must be at least 3.
*/

#include <Inventor/X3Dnodes/SoX3DTriangleFanSet.h>

#include <cmath>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

SO_NODE_SOURCE(SoX3DTriangleFanSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTriangleFanSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTriangleFanSet);
}

/*!
  Constructor.
*/
SoX3DTriangleFanSet::SoX3DTriangleFanSet(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTriangleFanSet);
  SO_X3D_ADD_FIELDS_TriangleFanSet();
}

/*!
  Destructor.
*/
SoX3DTriangleFanSet::~SoX3DTriangleFanSet()
{
}

// Doc in parent
void
SoX3DTriangleFanSet::createFaces(SoX3DMesh & mesh)
{
  int start = 0;
  for (int i = 0; i < this->fanCount.getNum(); i++) {
    const int count = this->fanCount[i];
    if (count < 0 || count > mesh.source.numcoords - start) break;
    // All triangles share the first vertex.
    for (int j = 2; j < count; j++) {
      mesh.addTriangle(start, start + j - 1, start + j);
    }
    start += count;
  }
  const float angle = this->normalPerVertex.getValue() ? float(M_PI) : 0.0f;
  mesh.end(this->normalPerVertex.getValue(), angle, TRUE);
}

#endif // HAVE_X3D
