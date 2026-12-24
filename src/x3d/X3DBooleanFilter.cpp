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
  \class SoX3DBooleanFilter SoX3DBooleanFilter.h Inventor/X3Dnodes/SoX3DBooleanFilter.h
  \brief The SoX3DBooleanFilter class is the X3D BooleanFilter node.

  \ingroup coin_X3Dnodes

  Separates events with the values \c TRUE and \c FALSE. See ISO/IEC 19775-1, 30.4.1.
*/

/*!
  \var SoSFNode SoX3DBooleanFilter::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DBooleanFilter::inputFalse
  Event which is sent if \a set_boolean is \c FALSE. The value is \c FALSE.
*/

/*!
  \var SoSFBool SoX3DBooleanFilter::inputNegate
  Event with the opposite value of \a set_boolean.
*/

/*!
  \var SoSFBool SoX3DBooleanFilter::inputTrue
  Event which is sent if \a set_boolean is \c TRUE. The value is \c TRUE.
*/

/*!
  \var SoSFBool SoX3DBooleanFilter::set_boolean
  The event to filter.
*/

#include <Inventor/X3Dnodes/SoX3DBooleanFilter.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DBooleanFilter);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DBooleanFilter::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DBooleanFilter);
}

/*!
  Constructor.
*/
SoX3DBooleanFilter::SoX3DBooleanFilter(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DBooleanFilter);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_BooleanFilter();
  this->input = new SoX3DEventInput(&this->set_boolean, SoX3DBooleanFilter::inputCB, this);
}

/*!
  Destructor.
*/
SoX3DBooleanFilter::~SoX3DBooleanFilter()
{
  delete this->input;
}

// Doc in parent
void
SoX3DBooleanFilter::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  this->input->detach();
  inherited::copyContents(from, copyconnections);
  this->input->attach();
}

void
SoX3DBooleanFilter::inputCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DBooleanFilter * thisp = static_cast<SoX3DBooleanFilter *>(closure);
  const SbBool value = thisp->set_boolean.getValue();
  SoSFBool & output = value ? thisp->inputTrue : thisp->inputFalse;
  if (SoX3DEvents::canSend(&output)) output = value;
  if (SoX3DEvents::canSend(&thisp->inputNegate)) thisp->inputNegate = !value;
}

#endif // HAVE_X3D
