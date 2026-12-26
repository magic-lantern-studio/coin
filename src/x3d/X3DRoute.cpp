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
