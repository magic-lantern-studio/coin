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
  \class SoX3DIndexedFaceSet SoX3DIndexedFaceSet.h Inventor/X3Dnodes/SoX3DIndexedFaceSet.h
  \brief The SoX3DIndexedFaceSet class is the X3D IndexedFaceSet node.

  \ingroup coin_X3Dnodes

  A set of polygons. See ISO/IEC 19775-1, 13.3.6.
*/

/*!
  \var SoMFInt32 SoX3DIndexedFaceSet::set_colorIndex
  Event which sets \a colorIndex.
*/

/*!
  \var SoMFInt32 SoX3DIndexedFaceSet::set_coordIndex
  Event which sets \a coordIndex.
*/

/*!
  \var SoMFInt32 SoX3DIndexedFaceSet::set_normalIndex
  Event which sets \a normalIndex.
*/

/*!
  \var SoMFInt32 SoX3DIndexedFaceSet::set_texCoordIndex
  Event which sets \a texCoordIndex.
*/

/*!
  \var SoMFInt32 SoX3DIndexedFaceSet::colorIndex
  The color of each vertex or face. If empty, \a coordIndex or the face number is
  used.
*/

/*!
  \var SoSFBool SoX3DIndexedFaceSet::convex
  Must be \c FALSE if there are faces which are not convex. Default value is
  \c TRUE.
*/

/*!
  \var SoMFInt32 SoX3DIndexedFaceSet::coordIndex
  The coordinates of each face, with -1 between the faces.
*/

/*!
  \var SoSFFloat SoX3DIndexedFaceSet::creaseAngle
  Generated normals are smooth between faces with a smaller angle than this.
*/

/*!
  \var SoMFInt32 SoX3DIndexedFaceSet::normalIndex
  The normal of each vertex or face. If empty, \a coordIndex or the face number
  is used.
*/

/*!
  \var SoMFInt32 SoX3DIndexedFaceSet::texCoordIndex
  The texture coordinate of each vertex. If empty, \a coordIndex is used.
*/

#include <Inventor/X3Dnodes/SoX3DIndexedFaceSet.h>

#include <vector>

#include "x3d/SoX3DInputFieldsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

class SoX3DIndexedFaceSetP : public SoX3DInputFields { };

#define PRIVATE(obj) ((obj)->pimpl)

// An index field is optional. If it is too short, the result is an invalid
// index, which SoX3DMesh handles.
static int
get_index(const SoMFInt32 & field, const int position, const int defaultindex)
{
  if (field.getNum() == 0) return defaultindex;
  return position < field.getNum() ? field[position] : -1;
}

SO_NODE_SOURCE(SoX3DIndexedFaceSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DIndexedFaceSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DIndexedFaceSet);
}

/*!
  Constructor.
*/
SoX3DIndexedFaceSet::SoX3DIndexedFaceSet(void)
{
  PRIVATE(this) = new SoX3DIndexedFaceSetP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DIndexedFaceSet);
  SO_X3D_ADD_FIELDS_IndexedFaceSet();
  PRIVATE(this)->add(&this->set_colorIndex, &this->colorIndex);
  PRIVATE(this)->add(&this->set_coordIndex, &this->coordIndex);
  PRIVATE(this)->add(&this->set_normalIndex, &this->normalIndex);
  PRIVATE(this)->add(&this->set_texCoordIndex, &this->texCoordIndex);
}

/*!
  Destructor.
*/
SoX3DIndexedFaceSet::~SoX3DIndexedFaceSet()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DIndexedFaceSet::createFaces(SoX3DMesh & mesh)
{
  const int num = this->coordIndex.getNum();
  const int32_t * coords = this->coordIndex.getValues(0);
  const SbBool colorpervertex = this->colorPerVertex.getValue();
  const SbBool normalpervertex = this->normalPerVertex.getValue();

  std::vector<SoX3DMesh::Corner> corners;
  int face = 0;
  for (int i = 0; i <= num; i++) {
    if (i == num || coords[i] < 0) {
      if (i == num && corners.empty()) break;
      mesh.addFace(corners.empty() ? NULL : &corners[0], int(corners.size()));
      corners.clear();
      face++;
      continue;
    }
    SoX3DMesh::Corner corner;
    corner.coord = coords[i];
    corner.color = colorpervertex ? get_index(this->colorIndex, i, coords[i]) :
      get_index(this->colorIndex, face, face);
    corner.normal = normalpervertex ? get_index(this->normalIndex, i, coords[i]) :
      get_index(this->normalIndex, face, face);
    corner.texcoord = get_index(this->texCoordIndex, i, coords[i]);
    corners.push_back(corner);
  }
  mesh.end(normalpervertex, this->creaseAngle.getValue(), this->convex.getValue());
}

// Doc in parent
void
SoX3DIndexedFaceSet::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
