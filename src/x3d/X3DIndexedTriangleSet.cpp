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
  \class SoX3DIndexedTriangleSet SoX3DIndexedTriangleSet.h Inventor/X3Dnodes/SoX3DIndexedTriangleSet.h
  \brief The SoX3DIndexedTriangleSet class is the X3D IndexedTriangleSet node.

  \ingroup coin_X3Dnodes

  A set of triangles. There is always one
  color, normal and texture coordinate for each coordinate. See ISO/IEC
  19775-1, 11.4.7.
*/

/*!
  \var SoMFInt32 SoX3DIndexedTriangleSet::set_index
  Event which sets \a index.
*/

/*!
  \var SoMFInt32 SoX3DIndexedTriangleSet::index
  The three coordinates of each triangle.
*/

#include <Inventor/X3Dnodes/SoX3DIndexedTriangleSet.h>

#include <cmath>

#include "x3d/SoX3DInputFieldsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

class SoX3DIndexedTriangleSetP : public SoX3DInputFields { };

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DIndexedTriangleSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DIndexedTriangleSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DIndexedTriangleSet);
}

/*!
  Constructor.
*/
SoX3DIndexedTriangleSet::SoX3DIndexedTriangleSet(void)
{
  PRIVATE(this) = new SoX3DIndexedTriangleSetP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DIndexedTriangleSet);
  SO_X3D_ADD_FIELDS_IndexedTriangleSet();
  PRIVATE(this)->add(&this->set_index, &this->index);
}

/*!
  Destructor.
*/
SoX3DIndexedTriangleSet::~SoX3DIndexedTriangleSet()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DIndexedTriangleSet::createFaces(SoX3DMesh & mesh)
{
  const int32_t * indices = this->index.getValues(0);
  for (int i = 0; i + 2 < this->index.getNum(); i += 3) {
    mesh.addTriangle(indices[i], indices[i + 1], indices[i + 2]);
  }
  const float angle = this->normalPerVertex.getValue() ? float(M_PI) : 0.0f;
  mesh.end(this->normalPerVertex.getValue(), angle, TRUE);
}

// Doc in parent
void
SoX3DIndexedTriangleSet::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
