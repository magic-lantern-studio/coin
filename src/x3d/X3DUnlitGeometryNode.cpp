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
  \class SoX3DUnlitGeometryNode SoX3DUnlitGeometryNode.h Inventor/X3Dnodes/SoX3DUnlitGeometryNode.h
  \brief The SoX3DUnlitGeometryNode class is the base class for X3D lines and points.

  \ingroup coin_X3Dnodes

  This class is not an X3D node type. Lines and points are neither lit nor
  textured. Those with a coordinate index which is out of range are not drawn.
*/

/*!
  \var SoMFNode SoX3DUnlitGeometryNode::attrib
  Values for the vertices which are used by shaders, as nodes which are derived from
  SoX3DVertexAttributeNode.
*/

/*!
  \var SoSFNode SoX3DUnlitGeometryNode::color
  The colors, as an SoX3DColor or SoX3DColorRGBA node. If \c NULL, the emissive
  color of the material is used.
*/

/*!
  \var SoSFNode SoX3DUnlitGeometryNode::coord
  The coordinates, as an SoX3DCoordinate node.
*/

/*!
  \var SoSFNode SoX3DUnlitGeometryNode::fogCoord
  Fog depth of the vertices. Not used yet.
*/

#include <Inventor/X3Dnodes/SoX3DUnlitGeometryNode.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DUnlitGeometryNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DUnlitGeometryNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DUnlitGeometryNode);
}

/*!
  Constructor.
*/
SoX3DUnlitGeometryNode::SoX3DUnlitGeometryNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DUnlitGeometryNode);
}

/*!
  Destructor.
*/
SoX3DUnlitGeometryNode::~SoX3DUnlitGeometryNode()
{
}

// Doc in parent
void
SoX3DUnlitGeometryNode::getProperties(Properties & properties)
{
  properties.coord = this->coord.getValue();
  properties.color = this->color.getValue();
}

#endif // HAVE_X3D
