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
  \class SoX3DEnvironmentalSensorNode SoX3DEnvironmentalSensorNode.h Inventor/X3Dnodes/SoX3DEnvironmentalSensorNode.h
  \brief The SoX3DEnvironmentalSensorNode class is the base class for X3D sensors for where the viewer is.

  \ingroup coin_X3Dnodes

  These are for a box in the scene, and are updated by the SoX3DScene they are in
  after it has been rendered. See ISO/IEC 19775-1, 22.3.1.
*/

/*!
  \var SoSFNode SoX3DEnvironmentalSensorNode::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DEnvironmentalSensorNode::enabled
  Whether the sensor sends events. Default value is \c TRUE.
*/

/*!
  \var SoSFTime SoX3DEnvironmentalSensorNode::enterTime
  Event with the time when \a isActive became \c TRUE.
*/

/*!
  \var SoSFTime SoX3DEnvironmentalSensorNode::exitTime
  Event with the time when \a isActive became \c FALSE.
*/

/*!
  \var SoSFBool SoX3DEnvironmentalSensorNode::isActive
  Event for when the sensor is activated and deactivated.
*/

/*!
  \var SoSFVec3f SoX3DEnvironmentalSensorNode::size
  The size of the box.
*/

#include <Inventor/X3Dnodes/SoX3DEnvironmentalSensorNode.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DEnvironmentalSensorNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DEnvironmentalSensorNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DEnvironmentalSensorNode);
}

/*!
  Constructor.
*/
SoX3DEnvironmentalSensorNode::SoX3DEnvironmentalSensorNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DEnvironmentalSensorNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DSensorNode();
  SO_X3D_ADD_FIELDS_X3DEnvironmentalSensorNode();
}

/*!
  Destructor.
*/
SoX3DEnvironmentalSensorNode::~SoX3DEnvironmentalSensorNode()
{
}

/*!
  \fn void SoX3DEnvironmentalSensorNode::update(const SoX3DView & view, const SbMatrix * instances, const int numinstances)
  Implemented in subclasses to send the events when something may have changed.
  The \a instances are the matrices to the scene for all places where the sensor is.
*/

/*!
  Sets \a isActive, and sends the time, if it has another value.
*/
void
SoX3DEnvironmentalSensorNode::setActive(const SbBool active, const SbTime & time)
{
  if (active == this->isActive.getValue()) return;
  this->isActive = active;
  (active ? this->enterTime : this->exitTime) = time;
}

// Doc in parent
void
SoX3DEnvironmentalSensorNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  this->isActive = FALSE;
}

#endif // HAVE_X3D
