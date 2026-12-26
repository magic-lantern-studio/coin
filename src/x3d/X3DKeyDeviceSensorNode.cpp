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
  \class SoX3DKeyDeviceSensorNode SoX3DKeyDeviceSensorNode.h Inventor/X3Dnodes/SoX3DKeyDeviceSensorNode.h
  \brief The SoX3DKeyDeviceSensorNode class is the base class for X3D sensors for the keyboard.

  \ingroup coin_X3Dnodes

  These get the keyboard events from the SoX3DScene they are in, which does not use
  them for something else. See ISO/IEC 19775-1, 21.3.1.
*/

/*!
  \var SoSFNode SoX3DKeyDeviceSensorNode::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DKeyDeviceSensorNode::enabled
  Whether the sensor sends events. Default value is \c TRUE.
*/

/*!
  \var SoSFBool SoX3DKeyDeviceSensorNode::isActive
  Event for when the sensor is activated and deactivated.
*/

#include <Inventor/X3Dnodes/SoX3DKeyDeviceSensorNode.h>

#include <Inventor/events/SoKeyboardEvent.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DKeyDeviceSensorNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DKeyDeviceSensorNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DKeyDeviceSensorNode);
}

/*!
  Constructor.
*/
SoX3DKeyDeviceSensorNode::SoX3DKeyDeviceSensorNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DKeyDeviceSensorNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DSensorNode();
  SO_X3D_ADD_FIELDS_X3DKeyDeviceSensorNode();
  this->enabledinput = new SoX3DEventInput(&this->enabled, SoX3DKeyDeviceSensorNode::enabledCB, this);
}

/*!
  Destructor.
*/
SoX3DKeyDeviceSensorNode::~SoX3DKeyDeviceSensorNode()
{
  delete this->enabledinput;
}

/*!
  \fn void SoX3DKeyDeviceSensorNode::processKey(const SoKeyboardEvent * event)
  Implemented in subclasses to send the events for a key. It is not called while
  the sensor is disabled.
*/

/*!
  Called when the sensor is disabled. The default method sets \a isActive to
  \c FALSE.
*/
void
SoX3DKeyDeviceSensorNode::reset(void)
{
  if (this->isActive.getValue()) this->isActive = FALSE;
}

/*!
  Returns the character for a key in UTF-8, or an empty string if it has none.
*/
SbString
SoX3DKeyDeviceSensorNode::getCharacter(const SoKeyboardEvent * event)
{
  const unsigned char c = static_cast<unsigned char>(event->getPrintableCharacter());
  // Keys without a character have a period.
  if (c < 0x20 || (c >= 0x7f && c < 0xa0)) return "";
  if (c == '.' && event->getKey() != SoKeyboardEvent::PERIOD && event->getKey() != SoKeyboardEvent::PAD_PERIOD &&
      event->getKey() != SoKeyboardEvent::ANY && event->getKey() != SoKeyboardEvent::UNDEFINED) return "";
  const char latin[] = { char(0xc0 | (c >> 6)), char(0x80 | (c & 0x3f)), 0 };
  const char ascii[] = { char(c), 0 };
  return c < 0x80 ? ascii : latin;
}

// Doc in parent
void
SoX3DKeyDeviceSensorNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  this->enabledinput->detach();
  inherited::copyContents(from, copyconnections);
  this->isActive = FALSE;
  this->enabledinput->attach();
}

void
SoX3DKeyDeviceSensorNode::enabledCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DKeyDeviceSensorNode * thisp = static_cast<SoX3DKeyDeviceSensorNode *>(closure);
  if (!thisp->enabled.getValue()) thisp->reset();
}

#endif // HAVE_X3D
