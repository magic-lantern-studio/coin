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
  \class SoX3DLineSet SoX3DLineSet.h Inventor/X3Dnodes/SoX3DLineSet.h
  \brief The SoX3DLineSet class is the X3D LineSet node.

  \ingroup coin_X3Dnodes

  A set of polylines, made from consecutive coordinates, with one color for each
  coordinate. See ISO/IEC 19775-1, 11.4.9.
*/

/*!
  \var SoMFInt32 SoX3DLineSet::vertexCount
  The number of coordinates in each line. Must be at least 2.
*/

#include <Inventor/X3Dnodes/SoX3DLineSet.h>

#include <vector>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

SO_NODE_SOURCE(SoX3DLineSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DLineSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DLineSet);
}

/*!
  Constructor.
*/
SoX3DLineSet::SoX3DLineSet(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DLineSet);
  SO_X3D_ADD_FIELDS_LineSet();
}

/*!
  Destructor.
*/
SoX3DLineSet::~SoX3DLineSet()
{
}

// Doc in parent
void
SoX3DLineSet::createLines(SoX3DPolylines & lines)
{
  std::vector<SoX3DPolylines::Vertex> vertices;
  int start = 0;
  for (int i = 0; i < this->vertexCount.getNum(); i++) {
    const int count = this->vertexCount[i];
    if (count < 0 || count > lines.source.numcoords - start) break;
    vertices.resize(count);
    for (int j = 0; j < count; j++) vertices[j].coord = vertices[j].color = start + j;
    lines.add(count ? &vertices[0] : NULL, count);
    start += count;
  }
}

#endif // HAVE_X3D
