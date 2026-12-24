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
  \class SoX3DKeySensor SoX3DKeySensor.h Inventor/X3Dnodes/SoX3DKeySensor.h
  \brief The SoX3DKeySensor class is the X3D KeySensor node.

  \ingroup coin_X3Dnodes

  Sends events when keys are pressed and released. See ISO/IEC 19775-1, 21.4.1.
*/

/*!
  \var SoSFInt32 SoX3DKeySensor::actionKeyPress
  Event for when a key without a character is pressed: 1 to 12 for F1 to F12, 13
  for Home, 14 for End, 15 for Page Up, 16 for Page Down, and 17 to 20 for the up,
  down, left and right arrows.
*/

/*!
  \var SoSFInt32 SoX3DKeySensor::actionKeyRelease
  Event for when such a key is released.
*/

/*!
  \var SoSFBool SoX3DKeySensor::altKey
  Event for when the Alt key is pressed or released.
*/

/*!
  \var SoSFBool SoX3DKeySensor::controlKey
  Event for when the Control key is pressed or released.
*/

/*!
  \var SoSFString SoX3DKeySensor::keyPress
  Event with the character of a key which is pressed.
*/

/*!
  \var SoSFString SoX3DKeySensor::keyRelease
  Event with the character of a key which is released.
*/

/*!
  \var SoSFBool SoX3DKeySensor::shiftKey
  Event for when the Shift key is pressed or released.
*/

#include <Inventor/X3Dnodes/SoX3DKeySensor.h>

#include <set>

#include <Inventor/events/SoKeyboardEvent.h>

#include "x3d/SoX3DMacrosP.h"

class SoX3DKeySensorP {
public:
  std::set<int> pressed;
};

#define PRIVATE(obj) ((obj)->pimpl)

static int
get_action_key(const SoKeyboardEvent::Key key)
{
  if (key >= SoKeyboardEvent::F1 && key <= SoKeyboardEvent::F12) return key - SoKeyboardEvent::F1 + 1;
  switch (key) {
  case SoKeyboardEvent::HOME: return 13;
  case SoKeyboardEvent::END: return 14;
  case SoKeyboardEvent::PAGE_UP: return 15;
  case SoKeyboardEvent::PAGE_DOWN: return 16;
  case SoKeyboardEvent::UP_ARROW: return 17;
  case SoKeyboardEvent::DOWN_ARROW: return 18;
  case SoKeyboardEvent::LEFT_ARROW: return 19;
  case SoKeyboardEvent::RIGHT_ARROW: return 20;
  default: return 0;
  }
}

SO_NODE_SOURCE(SoX3DKeySensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DKeySensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DKeySensor);
}

/*!
  Constructor.
*/
SoX3DKeySensor::SoX3DKeySensor(void)
{
  PRIVATE(this) = new SoX3DKeySensorP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DKeySensor);
  SO_X3D_ADD_FIELDS_KeySensor();
}

/*!
  Destructor.
*/
SoX3DKeySensor::~SoX3DKeySensor()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DKeySensor::processKey(const SoKeyboardEvent * event)
{
  const SoKeyboardEvent::Key key = event->getKey();
  const SbBool down = event->getState() == SoButtonEvent::DOWN;
  if (!down && event->getState() != SoButtonEvent::UP) return;
  // A key which is held down can be pressed many times.
  if (down) PRIVATE(this)->pressed.insert(key);
  else PRIVATE(this)->pressed.erase(key);
  const SbBool active = !PRIVATE(this)->pressed.empty();
  if (this->isActive.getValue() != active) this->isActive = active;

  switch (key) {
  case SoKeyboardEvent::LEFT_SHIFT:
  case SoKeyboardEvent::RIGHT_SHIFT:
    if (this->shiftKey.getValue() != down) this->shiftKey = down;
    return;
  case SoKeyboardEvent::LEFT_CONTROL:
  case SoKeyboardEvent::RIGHT_CONTROL:
    if (this->controlKey.getValue() != down) this->controlKey = down;
    return;
  case SoKeyboardEvent::LEFT_ALT:
  case SoKeyboardEvent::RIGHT_ALT:
    if (this->altKey.getValue() != down) this->altKey = down;
    return;
  default:
    break;
  }
  const int action = get_action_key(key);
  const SbString character = action ? SbString("") : getCharacter(event);
  if (action) (down ? this->actionKeyPress : this->actionKeyRelease) = action;
  else if (character.getLength() > 0) (down ? this->keyPress : this->keyRelease) = character;
}

// Doc in parent
void
SoX3DKeySensor::reset()
{
  PRIVATE(this)->pressed.clear();
  inherited::reset();
}

#undef PRIVATE

#endif // HAVE_X3D
