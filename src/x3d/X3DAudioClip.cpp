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
  \class SoX3DAudioClip SoX3DAudioClip.h Inventor/X3Dnodes/SoX3DAudioClip.h
  \brief The SoX3DAudioClip class is the X3D AudioClip node.

  \ingroup coin_X3Dnodes

  A sound from a file. See ISO/IEC 19775-1, 16.4.1.

  It is heard if it is the source of an SoX3DSound in the scene. Coin reads WAV files
  which are not compressed. An application can read others, see setReadCallBack().
*/

/*!
  \var SoMFString SoX3DAudioClip::url
  The sound file. If there are several, the first which can be read is used.
*/

#include <Inventor/X3Dnodes/SoX3DAudioClip.h>

#include <Inventor/X3Dnodes/SoX3DAudioData.h>

#include "x3d/SoX3DMacrosP.h"

static SoX3DAudioClip::ReadCB * read_callback = NULL;
static void * read_closure = NULL;

SO_NODE_SOURCE(SoX3DAudioClip);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DAudioClip::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DAudioClip);
}

/*!
  Constructor.
*/
SoX3DAudioClip::SoX3DAudioClip(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DAudioClip);
  SO_X3D_ADD_FIELDS_AudioClip();
  this->setMediaFields(&this->url, &this->pitch);
}

/*!
  Destructor.
*/
SoX3DAudioClip::~SoX3DAudioClip()
{
}

/*!
  Sets a function which reads the files Coin can not. It must return \c FALSE if it
  can not either.
*/
void
SoX3DAudioClip::setReadCallBack(ReadCB * callback, void * closure)
{
  read_callback = callback;
  read_closure = closure;
}

// Doc in parent
SbBool
SoX3DAudioClip::readMedia(const SbString & filename, SoX3DAudioData & audio, double & duration)
{
  if (!audio.readFile(filename) &&
      (!read_callback || !read_callback(filename, audio, read_closure))) return FALSE;
  duration = audio.getDuration();
  return TRUE;
}

#endif // HAVE_X3D
