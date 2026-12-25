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
  \class SoX3DNurbsControlCurveNode SoX3DNurbsControlCurveNode.h Inventor/X3Dnodes/SoX3DNurbsControlCurveNode.h
  \brief The SoX3DNurbsControlCurveNode class is the base class of X3D curves with two dimensions.

  \ingroup coin_X3Dnodes

  Subclasses are used by other nodes. They are not drawn. See ISO/IEC 19775-1, 27.3.1.
*/

/*!
  \var SoSFNode SoX3DNurbsControlCurveNode::metadata
  Information about the node.
*/

/*!
  \var SoMFVec2d SoX3DNurbsControlCurveNode::controlPoint
  The points. Those of a contour are in the parameter space of the surface.
*/

#include <Inventor/X3Dnodes/SoX3DNurbsControlCurveNode.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DNurbsControlCurveNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNurbsControlCurveNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DNurbsControlCurveNode);
}

/*!
  Constructor.
*/
SoX3DNurbsControlCurveNode::SoX3DNurbsControlCurveNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNurbsControlCurveNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DNurbsControlCurveNode();
}

/*!
  Destructor.
*/
SoX3DNurbsControlCurveNode::~SoX3DNurbsControlCurveNode()
{
}

#endif // HAVE_X3D
