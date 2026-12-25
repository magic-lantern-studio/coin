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
  \class SoX3DNurbsTextureCoordinate SoX3DNurbsTextureCoordinate.h Inventor/X3Dnodes/SoX3DNurbsTextureCoordinate.h
  \brief The SoX3DNurbsTextureCoordinate class is the X3D NurbsTextureCoordinate node.

  \ingroup coin_X3Dnodes

  Texture coordinates of a NURBS surface, as another surface with the same parameters. See ISO/IEC 19775-1, 27.4.13.

  It is only for \a texCoord of an SoX3DNurbsPatchSurface or SoX3DNurbsTrimmedSurface node.
*/

/*!
  \var SoSFNode SoX3DNurbsTextureCoordinate::metadata
  Information about the node.
*/

/*!
  \var SoMFVec2f SoX3DNurbsTextureCoordinate::controlPoint
  The texture coordinates of the control points, first those along u with the lowest v.
*/

/*!
  \var SoSFInt32 SoX3DNurbsTextureCoordinate::uDimension
  The number of control points along u.
*/

/*!
  \var SoMFDouble SoX3DNurbsTextureCoordinate::uKnot
  The knots, see SoX3DNurbsSurfaceGeometryNode::uKnot. The uniform vector has the same range as the surface.
*/

/*!
  \var SoSFInt32 SoX3DNurbsTextureCoordinate::uOrder
  The degree plus one.
*/

/*!
  \var SoSFInt32 SoX3DNurbsTextureCoordinate::vDimension
  See \a uDimension.
*/

/*!
  \var SoMFDouble SoX3DNurbsTextureCoordinate::vKnot
  See \a uKnot.
*/

/*!
  \var SoSFInt32 SoX3DNurbsTextureCoordinate::vOrder
  See \a uOrder.
*/

/*!
  \var SoMFFloat SoX3DNurbsTextureCoordinate::weight
  The weight of each control point. If there are not enough, all of them are one.
*/

#include <Inventor/X3Dnodes/SoX3DNurbsTextureCoordinate.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DNurbsTextureCoordinate);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNurbsTextureCoordinate::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DNurbsTextureCoordinate);
}

/*!
  Constructor.
*/
SoX3DNurbsTextureCoordinate::SoX3DNurbsTextureCoordinate(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNurbsTextureCoordinate);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_NurbsTextureCoordinate();
}

/*!
  Destructor.
*/
SoX3DNurbsTextureCoordinate::~SoX3DNurbsTextureCoordinate()
{
}

#endif // HAVE_X3D
