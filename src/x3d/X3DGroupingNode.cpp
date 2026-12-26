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
  \class SoX3DGroupingNode SoX3DGroupingNode.h Inventor/X3Dnodes/SoX3DGroupingNode.h
  \brief The SoX3DGroupingNode class is the base class for X3D grouping nodes.

  \ingroup coin_X3Dnodes

  See SoX3DChildrenNode for how the children are used. These nodes also have events
  which add and remove children.
*/

/*!
  \var SoMFNode SoX3DGroupingNode::addChildren
  Event which adds nodes to \a children. Nodes already there are ignored.
*/

/*!
  \var SoMFNode SoX3DGroupingNode::removeChildren
  Event which removes nodes from \a children. Nodes not there are ignored.
*/

/*!
  \var SoSFVec3f SoX3DGroupingNode::bboxCenter
  Center of the bounding box given by the author of the scene. This is only a
  hint, which Coin does not use: it computes the actual bounding box.
*/

/*!
  \var SoSFVec3f SoX3DGroupingNode::bboxSize
  Size of the bounding box given by the author of the scene, see \a bboxCenter.
  The default value, (-1, -1, -1), means it is not specified.
*/

#include <Inventor/X3Dnodes/SoX3DGroupingNode.h>

#include "x3d/SoX3DChildEventsP.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DGroupingNodeP : public SoX3DChildEvents {
public:
  SoX3DGroupingNodeP(SoX3DGroupingNode * node) : SoX3DChildEvents(node, &node->addChildren, &node->removeChildren) { }
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_ABSTRACT_SOURCE(SoX3DGroupingNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGroupingNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DGroupingNode);
}

/*!
  Constructor.
*/
SoX3DGroupingNode::SoX3DGroupingNode(void)
{
  PRIVATE(this) = new SoX3DGroupingNodeP(this);

  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGroupingNode);
  SO_X3D_ADD_FIELDS_X3DGroupingNode();

  PRIVATE(this)->attach();
}

/*!
  Destructor.
*/
SoX3DGroupingNode::~SoX3DGroupingNode()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DGroupingNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  // Copying the event fields should not trigger the events.
  PRIVATE(this)->detach();
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->attach();
}

#undef PRIVATE

#endif // HAVE_X3D
