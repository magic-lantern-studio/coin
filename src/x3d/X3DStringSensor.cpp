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
