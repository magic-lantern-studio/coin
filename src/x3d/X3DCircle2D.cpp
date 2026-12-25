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
  \class SoX3DCircle2D SoX3DCircle2D.h Inventor/X3Dnodes/SoX3DCircle2D.h
  \brief The SoX3DCircle2D class is the X3D Circle2D node.

  \ingroup coin_X3Dnodes

  A circle in the plane z = 0. See SoX3DDisk2D for one which is filled.
  The number of lines does not depend on the complexity in the state.
  See ISO/IEC 19775-1, 14.3.3.
*/

/*!
  \var SoSFFloat SoX3DCircle2D::radius
  The radius of the circle.
*/

#include <Inventor/X3Dnodes/SoX3DCircle2D.h>

#include "x3d/SoX3DArcP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMeshP.h"
#include "x3d/SoX3DOwnCoordinatesP.h"

SO_NODE_SOURCE(SoX3DCircle2D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DCircle2D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DCircle2D);
}

/*!
  Constructor.
*/
SoX3DCircle2D::SoX3DCircle2D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DCircle2D);
  SO_X3D_ADD_FIELDS_Circle2D();
  this->own = new SoX3DOwnCoordinates;
}

/*!
  Destructor.
*/
SoX3DCircle2D::~SoX3DCircle2D()
{
  delete this->own;
}

// Doc in parent
void
SoX3DCircle2D::getProperties(Properties & properties)
{
  if (!this->own->valid) {
    std::vector<SbVec2f> points;
    (void) SoX3DArc::add(points, this->radius.getValue(), 0.0f, 0.0f);
    this->own->set(points.empty() ? NULL : &points[0], int(points.size()));
  }
  properties.coord = this->own->coord;
  properties.color = NULL;
}

// Doc in parent
void
SoX3DCircle2D::createLines(SoX3DPolylines & lines)
{
  SoX3DArc::addLine(lines);
}

// Doc in parent
void
SoX3DCircle2D::notify(SoNotList * list)
{
  this->own->valid = FALSE;
  inherited::notify(list);
}

#endif // HAVE_X3D
