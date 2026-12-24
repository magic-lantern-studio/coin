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
  \class SoX3DBooleanSequencer SoX3DBooleanSequencer.h Inventor/X3Dnodes/SoX3DBooleanSequencer.h
  \brief The SoX3DBooleanSequencer class is the X3D BooleanSequencer node.

  \ingroup coin_X3Dnodes

  Sends booleans one at a time. See ISO/IEC 19775-1, 30.4.2.
*/

/*!
  \var SoMFBool SoX3DBooleanSequencer::keyValue
  The values.
*/

/*!
  \var SoSFBool SoX3DBooleanSequencer::value_changed
  Event with one of the values.
*/

#include <Inventor/X3Dnodes/SoX3DBooleanSequencer.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DBooleanSequencer);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DBooleanSequencer::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DBooleanSequencer);
}

/*!
  Constructor.
*/
SoX3DBooleanSequencer::SoX3DBooleanSequencer(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DBooleanSequencer);
  SO_X3D_ADD_FIELDS_BooleanSequencer();
}

/*!
  Destructor.
*/
SoX3DBooleanSequencer::~SoX3DBooleanSequencer()
{
}

// Doc in parent
int
SoX3DBooleanSequencer::getNumValues() const
{
  return this->keyValue.getNum();
}

// Doc in parent
void
SoX3DBooleanSequencer::sendValue(const int index)
{
  this->value_changed = this->keyValue[index];
}

#endif // HAVE_X3D
