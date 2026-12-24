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
  \class SoX3DBooleanToggle SoX3DBooleanToggle.h Inventor/X3Dnodes/SoX3DBooleanToggle.h
  \brief The SoX3DBooleanToggle class is the X3D BooleanToggle node.

  \ingroup coin_X3Dnodes

  Changes a value each time it gets an event. See ISO/IEC 19775-1, 30.4.3.
*/

/*!
  \var SoSFNode SoX3DBooleanToggle::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DBooleanToggle::set_boolean
  Event which changes \a toggle if it is \c TRUE.
*/

/*!
  \var SoSFBool SoX3DBooleanToggle::toggle
  The value.
*/

#include <Inventor/X3Dnodes/SoX3DBooleanToggle.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DBooleanToggle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DBooleanToggle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DBooleanToggle);
}

/*!
  Constructor.
*/
SoX3DBooleanToggle::SoX3DBooleanToggle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DBooleanToggle);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_BooleanToggle();
  this->input = new SoX3DEventInput(&this->set_boolean, SoX3DBooleanToggle::inputCB, this);
}

/*!
  Destructor.
*/
SoX3DBooleanToggle::~SoX3DBooleanToggle()
{
  delete this->input;
}

// Doc in parent
void
SoX3DBooleanToggle::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  this->input->detach();
  inherited::copyContents(from, copyconnections);
  this->input->attach();
}

void
SoX3DBooleanToggle::inputCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DBooleanToggle * thisp = static_cast<SoX3DBooleanToggle *>(closure);
  if (!thisp->set_boolean.getValue()) return;
  if (SoX3DEvents::canSend(&thisp->toggle)) thisp->toggle = !thisp->toggle.getValue();
}

#endif // HAVE_X3D
