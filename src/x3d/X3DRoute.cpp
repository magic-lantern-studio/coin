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
  \class SoX3DRoute SoX3DRoute.h Inventor/X3Dnodes/SoX3DRoute.h
  \brief The SoX3DRoute class is a route of an SoX3DExecutionContext.

  \ingroup coin_X3Dnodes


*/

#include <Inventor/X3Dnodes/SoX3DRoute.h>

#include "x3d/SoX3DRouteP.h"

#define PRIVATE(obj) ((obj)->pimpl)

/*!
  Constructor. The object is not valid.
*/
SoX3DRoute::SoX3DRoute(void)
{
  PRIVATE(this) = new SoX3DRouteP;
}

/*!
  Copy constructor.
*/
SoX3DRoute::SoX3DRoute(const SoX3DRoute & other)
{
  PRIVATE(this) = new SoX3DRouteP(*PRIVATE(&other));
}

/*!
  Destructor.
*/
SoX3DRoute::~SoX3DRoute()
{
  delete PRIVATE(this);
}

/*!
  Assignment operator.
*/
SoX3DRoute &
SoX3DRoute::operator=(const SoX3DRoute & other)
{
  *PRIVATE(this) = *PRIVATE(&other);
  return *this;
}

/*!
  Returns whether this is a route whose nodes still exist.
*/
SbBool
SoX3DRoute::isValid(void) const
{
  return PRIVATE(this)->route && PRIVATE(this)->route->isValid();
}

/*!
  Returns the node which sends the events, or \c NULL if this is not valid.
*/
SoNode *
SoX3DRoute::getSourceNode(void) const
{
  return this->isValid() ? PRIVATE(this)->route->source.get() : NULL;
}

/*!
  Returns the name of the field which sends the events.
*/
SbString
SoX3DRoute::getSourceField(void) const
{
  return PRIVATE(this)->route ? PRIVATE(this)->route->fields[0].c_str() : "";
}

/*!
  Returns the node which gets the events, or \c NULL if this is not valid.
*/
SoNode *
SoX3DRoute::getDestinationNode(void) const
{
  return this->isValid() ? PRIVATE(this)->route->destination.get() : NULL;
}

/*!
  Returns the name of the field which gets the events.
*/
SbString
SoX3DRoute::getDestinationField(void) const
{
  return PRIVATE(this)->route ? PRIVATE(this)->route->fields[1].c_str() : "";
}

#undef PRIVATE

#endif // HAVE_X3D
