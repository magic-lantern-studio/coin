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
  \class SoX3DIntegerTrigger SoX3DIntegerTrigger.h Inventor/X3Dnodes/SoX3DIntegerTrigger.h
  \brief The SoX3DIntegerTrigger class is the X3D IntegerTrigger node.

  \ingroup coin_X3Dnodes

  Sends an integer when it gets an event, such as for the choice of an
  SoX3DSwitch. See ISO/IEC 19775-1, 30.4.6.
*/

/*!
  \var SoSFNode SoX3DIntegerTrigger::metadata
  Information about the node.
*/

/*!
  \var SoSFInt32 SoX3DIntegerTrigger::integerKey
  The value to send.
*/

/*!
  \var SoSFBool SoX3DIntegerTrigger::set_boolean
  Event which causes \a triggerValue. The value is not used.
*/

/*!
  \var SoSFInt32 SoX3DIntegerTrigger::triggerValue
  Event with the value of \a integerKey.
*/

#include <Inventor/X3Dnodes/SoX3DIntegerTrigger.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DIntegerTrigger);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DIntegerTrigger::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DIntegerTrigger);
}

/*!
  Constructor.
*/
SoX3DIntegerTrigger::SoX3DIntegerTrigger(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DIntegerTrigger);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_IntegerTrigger();
  this->input = new SoX3DEventInput(&this->set_boolean, SoX3DIntegerTrigger::inputCB, this);
}

/*!
  Destructor.
*/
SoX3DIntegerTrigger::~SoX3DIntegerTrigger()
{
  delete this->input;
}

// Doc in parent
void
SoX3DIntegerTrigger::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  this->input->detach();
  inherited::copyContents(from, copyconnections);
  this->input->attach();
}

void
SoX3DIntegerTrigger::inputCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DIntegerTrigger * thisp = static_cast<SoX3DIntegerTrigger *>(closure);
  if (SoX3DEvents::canSend(&thisp->triggerValue)) thisp->triggerValue = thisp->integerKey.getValue();
}

#endif // HAVE_X3D
