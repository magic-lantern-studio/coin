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
  \class SoX3DNurbsCurve2D SoX3DNurbsCurve2D.h Inventor/X3Dnodes/SoX3DNurbsCurve2D.h
  \brief The SoX3DNurbsCurve2D class is the X3D NurbsCurve2D node.

  \ingroup coin_X3Dnodes

  A NURBS curve with two dimensions, as a part of an SoX3DContour2D node, or for an SoX3DNurbsSweptSurface or
  SoX3DNurbsSwungSurface node. See ISO/IEC 19775-1, 27.4.5, and SoX3DNurbsCurve.
*/

/*!
  \var SoSFBool SoX3DNurbsCurve2D::closed
  Whether the curve is smooth where it meets itself. This needs the same control points at both ends, without other weights
  than one near them, and periodic knots, or none.
*/

/*!
  \var SoMFDouble SoX3DNurbsCurve2D::knot
  The knots, in ascending order. There is one for each control point, and as many more as the order. If the number is not right, a uniform vector is used.
*/

/*!
  \var SoSFInt32 SoX3DNurbsCurve2D::order
  The degree plus one. It can be from 2 to 32.
*/

/*!
  \var SoSFInt32 SoX3DNurbsCurve2D::tessellation
  How many steps the curve is drawn with. A negative number is multiplied with the number of control points. With 0, Coin chooses it.
*/

/*!
  \var SoMFDouble SoX3DNurbsCurve2D::weight
  The weight of each control point. If there are not enough, all of them are one.
*/

#include <Inventor/X3Dnodes/SoX3DNurbsCurve2D.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DNurbsCurve2D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNurbsCurve2D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DNurbsCurve2D);
}

/*!
  Constructor.
*/
SoX3DNurbsCurve2D::SoX3DNurbsCurve2D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNurbsCurve2D);
  SO_X3D_ADD_FIELDS_NurbsCurve2D();
}

/*!
  Destructor.
*/
SoX3DNurbsCurve2D::~SoX3DNurbsCurve2D()
{
}

#endif // HAVE_X3D
