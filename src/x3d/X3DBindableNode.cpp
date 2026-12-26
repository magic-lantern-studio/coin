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
  \class SoX3DBindableNode SoX3DBindableNode.h Inventor/X3Dnodes/SoX3DBindableNode.h
  \brief The SoX3DBindableNode class is the base class for X3D nodes which can be bound.

  \ingroup coin_X3Dnodes

  Only one node of each kind, such as viewpoints, is used at a time. It is the one
  which is bound. The rest are in a stack, and the next is bound when that one is
  unbound. An SoX3DScene has one stack for each kind, and binds the first node,
  but not one from the file of an SoX3DInline, or one which was made by
  SoX3DBrowser::createX3DFromString() or createX3DFromURL() and moved to another scene.
  A node which is not in such a scene is bound and unbound on its own. See ISO/IEC
  19775-1, 7.2.2.
*/

/*!
  \var SoSFNode SoX3DBindableNode::metadata
  Information about the node.
*/

/*!
  \var SoSFTime SoX3DBindableNode::bindTime
  Event which is sent when the node is bound or unbound, with the time.
*/

/*!
  \var SoSFBool SoX3DBindableNode::isBound
  Whether the node is bound. This is sent when it changes.
*/

/*!
  \var SoSFBool SoX3DBindableNode::set_bind
  Event which binds the node, or unbinds it if \c FALSE.
*/

#include <Inventor/X3Dnodes/SoX3DBindableNode.h>

#include <Inventor/SbTime.h>
#include <Inventor/sensors/SoFieldSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DBindingStackP.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DBindableNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DBindableNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DBindableNode);
}

/*!
  Constructor.
*/
SoX3DBindableNode::SoX3DBindableNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DBindableNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DBindableNode();

  this->stack = NULL;
  this->created = FALSE;
  this->bindsensor = new SoFieldSensor(SoX3DBindableNode::setBindCB, this);
  this->bindsensor->setPriority(0); // process events immediately
  this->bindsensor->attach(&this->set_bind);
}

/*!
  Destructor.
*/
SoX3DBindableNode::~SoX3DBindableNode()
{
  delete this->bindsensor;
  if (this->stack) this->stack->remove(this);
}

/*!
  Returns whether an SoX3DScene decides if the node is bound.
*/
SbBool
SoX3DBindableNode::isInScene(void) const
{
  return this->stack != NULL;
}

// Doc in parent
void
SoX3DBindableNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  // Copying set_bind should not send an event. The copy is not bound.
  this->bindsensor->detach();
  inherited::copyContents(from, copyconnections);
  this->isBound = FALSE;
  this->bindsensor->attach(&this->set_bind);
}

void
SoX3DBindableNode::setBindCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DBindableNode * thisp = static_cast<SoX3DBindableNode *>(closure);
  // Binding changes other nodes too, so there can be a loop without an output
  // sending twice.
  if (!SoX3DEvents::canSend(thisp)) return;
  const SbBool on = thisp->set_bind.getValue();
  if (thisp->stack) thisp->stack->bind(thisp, on);
  else if (on != thisp->isBound.getValue()) thisp->setBound(on, SoX3DEvents::getTime());
}

void
SoX3DBindableNode::setBound(const SbBool on, const SbTime & now)
{
  this->isBound = on;
  this->bindTime = now;
}

#endif // HAVE_X3D
