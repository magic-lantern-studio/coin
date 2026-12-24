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
  \class SoX3DGeometryNode SoX3DGeometryNode.h Inventor/X3Dnodes/SoX3DGeometryNode.h
  \brief The SoX3DGeometryNode class is the base class for X3D geometry.

  \ingroup coin_X3Dnodes
*/

/*!
  \var SoSFNode SoX3DGeometryNode::metadata
  Information about the node.
*/

#include <Inventor/X3Dnodes/SoX3DGeometryNode.h>

#include <Inventor/elements/SoOverrideElement.h>
#include <Inventor/elements/SoShapeHintsElement.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DGeometryNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGeometryNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DGeometryNode);
}

/*!
  Constructor.
*/
SoX3DGeometryNode::SoX3DGeometryNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGeometryNode);
  SO_X3D_ADD_FIELDS_X3DNode();
}

/*!
  Destructor.
*/
SoX3DGeometryNode::~SoX3DGeometryNode()
{
}

/*!
  Sets up vertex ordering, and back face culling if \a solid is \c TRUE. Call
  this between a push and a pop of \a state.
*/
void
SoX3DGeometryNode::setupShapeHints(SoState * state, const SbBool ccw, const SbBool solid)
{
  if (SoOverrideElement::getFlags(state) & SoOverrideElement::SHAPE_HINTS) return;
  SoShapeHintsElement::set(state, this,
                           ccw ? SoShapeHintsElement::COUNTERCLOCKWISE :
                           SoShapeHintsElement::CLOCKWISE,
                           solid ? SoShapeHintsElement::SOLID :
                           SoShapeHintsElement::UNKNOWN_SHAPE_TYPE,
                           SoShapeHintsElement::FACE_TYPE_AS_IS);
}

#endif // HAVE_X3D
