/**************************************************************************\
 * Copyright (c) Kongsberg Oil & Gas Technologies AS
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *
 * Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the following disclaimer.
 *
 * Redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the distribution.
 *
 * Neither the name of the copyright holder nor the names of its
 * contributors may be used to endorse or promote products derived from
 * this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
\**************************************************************************/

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif // HAVE_CONFIG_H

#ifdef HAVE_X3D

/*!
  \class SoX3DIndexedLineSet SoX3DIndexedLineSet.h Inventor/X3Dnodes/SoX3DIndexedLineSet.h
  \brief The SoX3DIndexedLineSet class is the X3D IndexedLineSet node.

  \ingroup coin_X3Dnodes

  A set of polylines. See ISO/IEC 19775-1, 11.4.5.
*/

/*!
  \var SoMFInt32 SoX3DIndexedLineSet::set_colorIndex
  Event which sets \a colorIndex.
*/

/*!
  \var SoMFInt32 SoX3DIndexedLineSet::set_coordIndex
  Event which sets \a coordIndex.
*/

/*!
  \var SoMFInt32 SoX3DIndexedLineSet::colorIndex
  The color of each vertex or line. If empty, \a coordIndex or the line number is
  used.
*/

/*!
  \var SoSFBool SoX3DIndexedLineSet::colorPerVertex
  Whether there is one color for each vertex, or for each line.
*/

/*!
  \var SoMFInt32 SoX3DIndexedLineSet::coordIndex
  The coordinates of each line, with -1 between the lines.
*/

#include <Inventor/X3Dnodes/SoX3DIndexedLineSet.h>

#include <vector>

#include "x3d/SoX3DInputFieldsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"

class SoX3DIndexedLineSetP : public SoX3DInputFields { };

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DIndexedLineSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DIndexedLineSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DIndexedLineSet);
}

/*!
  Constructor.
*/
SoX3DIndexedLineSet::SoX3DIndexedLineSet(void)
{
  PRIVATE(this) = new SoX3DIndexedLineSetP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DIndexedLineSet);
  SO_X3D_ADD_FIELDS_IndexedLineSet();
  PRIVATE(this)->add(&this->set_colorIndex, &this->colorIndex);
  PRIVATE(this)->add(&this->set_coordIndex, &this->coordIndex);
}

/*!
  Destructor.
*/
SoX3DIndexedLineSet::~SoX3DIndexedLineSet()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DIndexedLineSet::createLines(SoX3DPolylines & lines)
{
  const int num = this->coordIndex.getNum();
  const int numcolors = this->colorIndex.getNum();
  const int32_t * coords = this->coordIndex.getValues(0);
  const SbBool pervertex = this->colorPerVertex.getValue();

  std::vector<SoX3DPolylines::Vertex> vertices;
  int line = 0;
  for (int i = 0; i <= num; i++) {
    if (i == num || coords[i] < 0) {
      if (i == num && vertices.empty()) break;
      lines.add(vertices.empty() ? NULL : &vertices[0], int(vertices.size()));
      vertices.clear();
      line++;
      continue;
    }
    SoX3DPolylines::Vertex vertex;
    vertex.coord = coords[i];
    const int position = pervertex ? i : line;
    if (numcolors == 0) vertex.color = pervertex ? coords[i] : line;
    else vertex.color = position < numcolors ? this->colorIndex[position] : -1;
    vertices.push_back(vertex);
  }
}

// Doc in parent
void
SoX3DIndexedLineSet::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
