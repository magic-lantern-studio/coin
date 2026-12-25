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
  \class SoX3DComposedGeometryNode SoX3DComposedGeometryNode.h Inventor/X3Dnodes/SoX3DComposedGeometryNode.h
  \brief The SoX3DComposedGeometryNode class is the base class for X3D geometry made of faces.

  \ingroup coin_X3Dnodes

  The subclasses only differ in how the faces are specified. See ISO/IEC
  19775-1, 11.3.2.

  Faces with a coordinate index which is out of range are not drawn.
*/

/*!
  \var SoMFNode SoX3DComposedGeometryNode::attrib
  Values for the vertices which are used by shaders, as nodes which are derived from
  SoX3DVertexAttributeNode.
*/

/*!
  \var SoSFBool SoX3DComposedGeometryNode::ccw
  Whether the vertices of a face are counterclockwise when seen from the front.
  Default value is \c TRUE.
*/

/*!
  \var SoSFNode SoX3DComposedGeometryNode::color
  The colors, as an SoX3DColor or SoX3DColorRGBA node.
*/

/*!
  \var SoSFBool SoX3DComposedGeometryNode::colorPerVertex
  Whether there is one color for each vertex, or for each face.
*/

/*!
  \var SoSFNode SoX3DComposedGeometryNode::coord
  The coordinates, as an SoX3DCoordinate node.
*/

/*!
  \var SoSFNode SoX3DComposedGeometryNode::fogCoord
  Fog depth of the vertices. Not used yet.
*/

/*!
  \var SoSFNode SoX3DComposedGeometryNode::normal
  The normals, as an SoX3DNormal node. If \c NULL, they are generated.
*/

/*!
  \var SoSFBool SoX3DComposedGeometryNode::normalPerVertex
  Whether there is one normal for each vertex, or for each face.
*/

/*!
  \var SoSFBool SoX3DComposedGeometryNode::solid
  If \c TRUE, which is the default, only the front of the faces is drawn.
*/

/*!
  \var SoSFNode SoX3DComposedGeometryNode::texCoord
  The texture coordinates. If \c NULL, they are generated from the bounding
  box.
*/

#include <Inventor/X3Dnodes/SoX3DComposedGeometryNode.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DComposedGeometryNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DComposedGeometryNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DComposedGeometryNode);
}

/*!
  Constructor.
*/
SoX3DComposedGeometryNode::SoX3DComposedGeometryNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DComposedGeometryNode);
  SO_X3D_ADD_FIELDS_X3DComposedGeometryNode();
}

/*!
  Destructor.
*/
SoX3DComposedGeometryNode::~SoX3DComposedGeometryNode()
{
}

// Doc in parent
void
SoX3DComposedGeometryNode::getProperties(Properties & properties)
{
  properties.coord = this->coord.getValue();
  properties.color = this->color.getValue();
  properties.normal = this->normal.getValue();
  properties.texcoord = this->texCoord.getValue();
  properties.ccw = this->ccw.getValue();
  properties.solid = this->solid.getValue();
}

#endif // HAVE_X3D
