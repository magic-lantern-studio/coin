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
  \class SoX3DIndexedTriangleFanSet SoX3DIndexedTriangleFanSet.h Inventor/X3Dnodes/SoX3DIndexedTriangleFanSet.h
  \brief The SoX3DIndexedTriangleFanSet class is the X3D IndexedTriangleFanSet node.

  \ingroup coin_X3Dnodes

  A set of triangle fans. There is always one
  color, normal and texture coordinate for each coordinate. See ISO/IEC
  19775-1, 11.4.6.
*/

/*!
  \var SoMFInt32 SoX3DIndexedTriangleFanSet::set_index
  Event which sets \a index.
*/

/*!
  \var SoMFInt32 SoX3DIndexedTriangleFanSet::index
  The coordinates of each fan, with -1 between them.
*/

#include <Inventor/X3Dnodes/SoX3DIndexedTriangleFanSet.h>

#include <cmath>

#include "x3d/SoX3DInputFieldsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

class SoX3DIndexedTriangleFanSetP : public SoX3DInputFields { };

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DIndexedTriangleFanSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DIndexedTriangleFanSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DIndexedTriangleFanSet);
}

/*!
  Constructor.
*/
SoX3DIndexedTriangleFanSet::SoX3DIndexedTriangleFanSet(void)
{
  PRIVATE(this) = new SoX3DIndexedTriangleFanSetP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DIndexedTriangleFanSet);
  SO_X3D_ADD_FIELDS_IndexedTriangleFanSet();
  PRIVATE(this)->add(&this->set_index, &this->index);
}

/*!
  Destructor.
*/
SoX3DIndexedTriangleFanSet::~SoX3DIndexedTriangleFanSet()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DIndexedTriangleFanSet::createFaces(SoX3DMesh & mesh)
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
    // All triangles share the first vertex.
    mesh.addTriangle(indices[start], indices[i - 1], indices[i]);
  }
  const float angle = this->normalPerVertex.getValue() ? float(M_PI) : 0.0f;
  mesh.end(this->normalPerVertex.getValue(), angle, TRUE);
}

// Doc in parent
void
SoX3DIndexedTriangleFanSet::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
