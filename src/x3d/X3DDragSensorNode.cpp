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
  \class SoX3DDragSensorNode SoX3DDragSensorNode.h Inventor/X3Dnodes/SoX3DDragSensorNode.h
  \brief The SoX3DDragSensorNode class is the base class for X3D sensors for dragging.

  \ingroup coin_X3Dnodes

  See ISO/IEC 19775-1, 20.2.2 and 20.3.1.

  All events are in the coordinate system the sensor has when the button is
  pressed, without the \a axisRotation some of them have. Geometry which is moved
  by them then follows the pointer.
*/

/*!
  \var SoSFBool SoX3DDragSensorNode::autoOffset
  Whether \a offset is set when a drag ends, so that the next one continues from
  there. Default value is \c TRUE.
*/

/*!
  \var SoSFVec3f SoX3DDragSensorNode::trackPoint_changed
  Event with the point on the shape the pointer is moved on. It is not limited
  by other fields.
*/

#include <Inventor/X3Dnodes/SoX3DDragSensorNode.h>

#include <Inventor/SbLine.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DDragSensorNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DDragSensorNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DDragSensorNode);
}

/*!
  Constructor.
*/
SoX3DDragSensorNode::SoX3DDragSensorNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DDragSensorNode);
  SO_X3D_ADD_FIELDS_X3DDragSensorNode();
  this->moved = FALSE;
}

/*!
  Destructor.
*/
SoX3DDragSensorNode::~SoX3DDragSensorNode()
{
}

/*!
  \fn void SoX3DDragSensorNode::startDrag(const SbVec3f & point, const SbLine & ray)
  Implemented in subclasses to store what is needed for the drag.
*/

/*!
  \fn SbBool SoX3DDragSensorNode::moveDrag(const SbLine & ray)
  Implemented in subclasses to send the events for a movement. Returns \c FALSE if
  the pointer is where there is no value.
*/

/*!
  \fn void SoX3DDragSensorNode::setOffset(void)
  Implemented in subclasses to set \a offset to the last value which was sent.
*/

// Doc in parent
void
SoX3DDragSensorNode::activate(const SbVec3f & point, const SbLine & ray)
{
  inherited::activate(point, ray);
  this->moved = FALSE;
  this->startDrag(point, ray);
}

// Doc in parent
void
SoX3DDragSensorNode::drag(const SbLine & ray)
{
  if (this->moveDrag(ray)) this->moved = TRUE;
}

// Doc in parent
void
SoX3DDragSensorNode::deactivate()
{
  inherited::deactivate();
  if (this->autoOffset.getValue() && this->moved) this->setOffset();
  this->moved = FALSE;
}

#endif // HAVE_X3D
