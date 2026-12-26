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
