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
  \class SoX3DAnchor SoX3DAnchor.h Inventor/X3Dnodes/SoX3DAnchor.h
  \brief The SoX3DAnchor class is the X3D Anchor node.

  \ingroup coin_X3Dnodes

  A group with a link, which is followed when the user clicks on the geometry in it.
  See ISO/IEC 19775-1, 9.4.1, and SoX3DPointingDeviceSensorNode for how it is
  combined with sensors.

  If the first URL is "#" and the name of a viewpoint, that is bound. Other URLs are
  for the application, which must set a function with setFetchURLCallBack().
*/

/*!
  \var SoSFString SoX3DAnchor::description
  A text for the user.
*/

/*!
  \var SoMFString SoX3DAnchor::parameter
  Information for the application, such as "target=name".
*/

/*!
  \var SoMFString SoX3DAnchor::url
  Where to go, with the preferred one first.
*/

#include <Inventor/X3Dnodes/SoX3DAnchor.h>

#include "x3d/SoX3DMacrosP.h"

static SoX3DAnchor::FetchURLCB * fetch_callback = NULL;
static void * fetch_closure = NULL;

SO_NODE_SOURCE(SoX3DAnchor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DAnchor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DAnchor);
}

/*!
  Constructor.
*/
SoX3DAnchor::SoX3DAnchor(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DAnchor);
  SO_X3D_ADD_FIELDS_Anchor();
}

/*!
  Destructor.
*/
SoX3DAnchor::~SoX3DAnchor()
{
}

/*!
  Sets a function which is called when the user follows a link which is not to a
  viewpoint in the same file. It gets the first URL. The function can use
  \a parameter and the rest of \a url from the node.
*/
void
SoX3DAnchor::setFetchURLCallBack(FetchURLCB * callback, void * closure)
{
  fetch_callback = callback;
  fetch_closure = closure;
}

// Returns an empty string if there is none.
SbString
SoX3DAnchor::getFirstURL(void) const
{
  for (int i = 0; i < this->url.getNum(); i++) {
    if (this->url[i].getLength() > 0) return this->url[i];
  }
  return "";
}

void
SoX3DAnchor::fetchURL(const SbString & location)
{
  if (fetch_callback) fetch_callback(location, fetch_closure, this);
}

#endif // HAVE_X3D
