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
  \class SoX3DStringSensor SoX3DStringSensor.h Inventor/X3Dnodes/SoX3DStringSensor.h
  \brief The SoX3DStringSensor class is the X3D StringSensor node.

  \ingroup coin_X3Dnodes

  Collects the characters the user types to a string. See ISO/IEC 19775-1, 21.4.2.
*/

/*!
  \var SoSFBool SoX3DStringSensor::deletionAllowed
  Whether the last character can be removed with the backspace key. Default value
  is \c TRUE.
*/

/*!
  \var SoSFString SoX3DStringSensor::enteredText
  Event with the text so far.
*/

/*!
  \var SoSFString SoX3DStringSensor::finalText
  Event with the text, when the return key is pressed.
*/

#include <Inventor/X3Dnodes/SoX3DStringSensor.h>

#include <string>

#include <Inventor/events/SoKeyboardEvent.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DStringSensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DStringSensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DStringSensor);
}

/*!
  Constructor.
*/
SoX3DStringSensor::SoX3DStringSensor(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DStringSensor);
  SO_X3D_ADD_FIELDS_StringSensor();
}

/*!
  Destructor.
*/
SoX3DStringSensor::~SoX3DStringSensor()
{
}

// Doc in parent
void
SoX3DStringSensor::processKey(const SoKeyboardEvent * event)
{
  if (event->getState() != SoButtonEvent::DOWN) return;
  const SoKeyboardEvent::Key key = event->getKey();
  std::string text = this->enteredText.getValue().getString();
  if (key == SoKeyboardEvent::RETURN || key == SoKeyboardEvent::PAD_ENTER) {
    this->finalText = text.c_str();
    this->clearText();
    if (this->isActive.getValue()) this->isActive = FALSE;
    return;
  }
  if (key == SoKeyboardEvent::BACKSPACE) {
    if (!this->deletionAllowed.getValue() || text.empty()) return;
    // A character in UTF-8 can be more than one byte.
    size_t length = text.length() - 1;
    while (length > 0 && (static_cast<unsigned char>(text[length]) & 0xc0) == 0x80) length--;
    text.erase(length);
  }
  else {
    if (event->wasCtrlDown()) return;
    const SbString character = getCharacter(event);
    if (character.getLength() == 0) return;
    text += character.getString();
  }
  if (!this->isActive.getValue()) this->isActive = TRUE;
  this->enteredText = text.c_str();
}

// Doc in parent
void
SoX3DStringSensor::reset()
{
  this->clearText();
  inherited::reset();
}

// This is not an event.
void
SoX3DStringSensor::clearText(void)
{
  const SbBool old = this->enteredText.enableNotify(FALSE);
  this->enteredText = "";
  this->enteredText.enableNotify(old);
}

#endif // HAVE_X3D
