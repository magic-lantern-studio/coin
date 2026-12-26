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
