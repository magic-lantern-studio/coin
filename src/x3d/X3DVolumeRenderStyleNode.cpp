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
  \class SoX3DVolumeRenderStyleNode SoX3DVolumeRenderStyleNode.h Inventor/X3Dnodes/SoX3DVolumeRenderStyleNode.h
  \brief The SoX3DVolumeRenderStyleNode class is the base class of all X3D styles for volumes.

  \ingroup coin_X3Dnodes

  See ISO/IEC 19775-1, 41.3.3. Volumes are drawn with a shader. Each style adds its part of
  the source code.
*/

/*!
  \var SoSFNode SoX3DVolumeRenderStyleNode::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DVolumeRenderStyleNode::enabled
  Whether the style is used. If not, the volume it is for is not drawn, or a list of
  styles is used without it.
*/

#include <Inventor/X3Dnodes/SoX3DVolumeRenderStyleNode.h>


#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DVolumeRenderStyleNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DVolumeRenderStyleNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DVolumeRenderStyleNode);
}

/*!
  Constructor.
*/
SoX3DVolumeRenderStyleNode::SoX3DVolumeRenderStyleNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DVolumeRenderStyleNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DVolumeRenderStyleNode();
}

/*!
  Destructor.
*/
SoX3DVolumeRenderStyleNode::~SoX3DVolumeRenderStyleNode()
{
}

/*!
  \fn void SoX3DVolumeRenderStyleNode::addShaderCode(SoX3DVolumeShader & shader) const
  Adds what the style does to a voxel. \a shader is an internal class.
*/

#endif // HAVE_X3D
