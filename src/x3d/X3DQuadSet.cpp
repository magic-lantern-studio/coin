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
  \class SoX3DQuadSet SoX3DQuadSet.h Inventor/X3Dnodes/SoX3DQuadSet.h
  \brief The SoX3DQuadSet class is the X3D QuadSet node.

  \ingroup coin_X3Dnodes

  A set of quadrilaterals, each made from the next four coordinates. There is always
  one color, normal and texture coordinate for each coordinate. See ISO/IEC
  19775-1, 32.4.6.
*/

#include <Inventor/X3Dnodes/SoX3DQuadSet.h>

#include <cmath>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

SO_NODE_SOURCE(SoX3DQuadSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DQuadSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DQuadSet);
}

/*!
  Constructor.
*/
SoX3DQuadSet::SoX3DQuadSet(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DQuadSet);
  SO_X3D_ADD_FIELDS_QuadSet();
}

/*!
  Destructor.
*/
SoX3DQuadSet::~SoX3DQuadSet()
{
}

// Doc in parent
void
SoX3DQuadSet::createFaces(SoX3DMesh & mesh)
{
  for (int i = 0; i + 3 < mesh.source.numcoords; i += 4) mesh.addQuad(i, i + 1, i + 2, i + 3);
  const float angle = this->normalPerVertex.getValue() ? float(M_PI) : 0.0f;
  mesh.end(this->normalPerVertex.getValue(), angle, TRUE);
}

#endif // HAVE_X3D
