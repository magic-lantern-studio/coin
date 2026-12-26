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
  \class SoX3DHAnimDisplacer SoX3DHAnimDisplacer.h Inventor/X3Dnodes/SoX3DHAnimDisplacer.h
  \brief The SoX3DHAnimDisplacer class is the X3D HAnimDisplacer node.

  \ingroup coin_X3Dnodes

  Moves points of the mesh of an SoX3DHAnimSegment, or of the skin of an SoX3DHAnimHumanoid.
  See ISO/IEC 19775-1, 26.3.1, and ISO/IEC 19774, 6.6.
*/

/*!
  \var SoSFNode SoX3DHAnimDisplacer::metadata
  Information about the node.
*/

/*!
  \var SoMFInt32 SoX3DHAnimDisplacer::coordIndex
  The points, as indices for the coordinates of the mesh.
*/

/*!
  \var SoMFVec3f SoX3DHAnimDisplacer::displacements
  How far each point is moved if \a weight is 1. This is in the coordinate system of the segment or joint.
*/

/*!
  \var SoSFString SoX3DHAnimDisplacer::name
  Names which identify features end with "_feature", those for movements with "_action", and those for
  a complete shape with "_config".
*/

/*!
  \var SoSFFloat SoX3DHAnimDisplacer::weight
  A factor for all displacements.
*/

#include <Inventor/X3Dnodes/SoX3DHAnimDisplacer.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DHAnimDisplacer);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DHAnimDisplacer::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DHAnimDisplacer);
}

/*!
  Constructor.
*/
SoX3DHAnimDisplacer::SoX3DHAnimDisplacer(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DHAnimDisplacer);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_HAnimDisplacer();
}

/*!
  Destructor.
*/
SoX3DHAnimDisplacer::~SoX3DHAnimDisplacer()
{
}

#endif // HAVE_X3D
