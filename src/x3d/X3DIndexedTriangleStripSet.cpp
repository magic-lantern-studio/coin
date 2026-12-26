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
  \class SoX3DIndexedTriangleStripSet SoX3DIndexedTriangleStripSet.h Inventor/X3Dnodes/SoX3DIndexedTriangleStripSet.h
  \brief The SoX3DIndexedTriangleStripSet class is the X3D IndexedTriangleStripSet node.

  \ingroup coin_X3Dnodes

  A set of triangle strips. There is always one
  color, normal and texture coordinate for each coordinate. See ISO/IEC
  19775-1, 11.4.8.
*/

/*!
  \var SoMFInt32 SoX3DIndexedTriangleStripSet::set_index
  Event which sets \a index.
*/

/*!
  \var SoMFInt32 SoX3DIndexedTriangleStripSet::index
  The coordinates of each strip, with -1 between them.
*/

#include <Inventor/X3Dnodes/SoX3DIndexedTriangleStripSet.h>

#include <cmath>

#include "x3d/SoX3DInputFieldsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

class SoX3DIndexedTriangleStripSetP : public SoX3DInputFields { };

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DIndexedTriangleStripSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DIndexedTriangleStripSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DIndexedTriangleStripSet);
}

/*!
  Constructor.
*/
SoX3DIndexedTriangleStripSet::SoX3DIndexedTriangleStripSet(void)
{
  PRIVATE(this) = new SoX3DIndexedTriangleStripSetP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DIndexedTriangleStripSet);
  SO_X3D_ADD_FIELDS_IndexedTriangleStripSet();
  PRIVATE(this)->add(&this->set_index, &this->index);
}

/*!
  Destructor.
*/
SoX3DIndexedTriangleStripSet::~SoX3DIndexedTriangleStripSet()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DIndexedTriangleStripSet::createFaces(SoX3DMesh & mesh)
{
  const int32_t * indices = this->index.getValues(0);
  int start = 0;
  for (int i = 0; i < this->index.getNum(); i++) {
    if (indices[i] < 0) {
      start = i + 1;
      continue;
    }
    const int j = i - start;
    if (j < 2) continue;
    // Every other triangle is reversed, to give all the same orientation.
    mesh.addTriangle(indices[i - 2 + (j & 1)], indices[i - 1 - (j & 1)], indices[i]);
  }
  const float angle = this->normalPerVertex.getValue() ? float(M_PI) : 0.0f;
  mesh.end(this->normalPerVertex.getValue(), angle, TRUE);
}

// Doc in parent
void
SoX3DIndexedTriangleStripSet::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
