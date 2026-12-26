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
  \class SoX3DNBodyCollisionSpaceNode SoX3DNBodyCollisionSpaceNode.h Inventor/X3Dnodes/SoX3DNBodyCollisionSpaceNode.h
  \brief The SoX3DNBodyCollisionSpaceNode class is the base class for collision spaces.

  \ingroup coin_X3Dnodes

  Base class for groups of collidable objects. See ISO/IEC 19775-1, 37.3.2.
*/

/*!
  \var SoSFNode SoX3DNBodyCollisionSpaceNode::metadata
  Information about the node.
*/

/*!
  \var SoSFVec3f SoX3DNBodyCollisionSpaceNode::bboxCenter
  Center of the bounding box given by the author of the scene. This is only a
  hint, which Coin does not use: it computes the actual bounding box.
*/

/*!
  \var SoSFVec3f SoX3DNBodyCollisionSpaceNode::bboxSize
  Size of the bounding box given by the author of the scene, see \a bboxCenter.
  The default value, (-1, -1, -1), means it is not specified.
*/

/*!
  \var SoSFBool SoX3DNBodyCollisionSpaceNode::enabled
  Whether the objects can collide.
*/

#include <Inventor/X3Dnodes/SoX3DNBodyCollisionSpaceNode.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DNBodyCollisionSpaceNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNBodyCollisionSpaceNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DNBodyCollisionSpaceNode);
}

/*!
  Constructor.
*/
SoX3DNBodyCollisionSpaceNode::SoX3DNBodyCollisionSpaceNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNBodyCollisionSpaceNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DNBodyCollisionSpaceNode();
}

/*!
  Destructor.
*/
SoX3DNBodyCollisionSpaceNode::~SoX3DNBodyCollisionSpaceNode()
{
}

#endif // HAVE_X3D
