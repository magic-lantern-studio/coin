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
