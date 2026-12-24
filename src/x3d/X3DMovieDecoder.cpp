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
  \class SoX3DMovieDecoder SoX3DMovieDecoder.h Inventor/X3Dnodes/SoX3DMovieDecoder.h
  \brief The SoX3DMovieDecoder class is the interface for movies which an application decodes.

  \ingroup coin_X3Dnodes

  Coin does not read movies. An application which does so makes a subclass, and
  gives it to SoX3DMovieTexture::setDecoderCallBack().
*/

#include <Inventor/X3Dnodes/SoX3DMovieDecoder.h>

#include "coindefs.h"

/*!
  Constructor.
*/
SoX3DMovieDecoder::SoX3DMovieDecoder(void)
{
}

/*!
  Destructor. SoX3DMovieTexture deletes its decoder.
*/
SoX3DMovieDecoder::~SoX3DMovieDecoder()
{
}

/*!
  \fn double SoX3DMovieDecoder::getDuration(void)
  Implemented in subclasses to return the length of the movie in seconds. It must
  be greater than 0.
*/

/*!
  \fn SbBool SoX3DMovieDecoder::getFrame(const double time, SbImage & image)
  Implemented in subclasses to set \a image to the one at a \a time in seconds,
  from 0 to getDuration(). Returns \c FALSE if it is the same as for the previous
  call. Times can be in any order.
*/

/*!
  Implemented in subclasses to get all of the sound. Returns \c FALSE if there is
  none, which is the default.
*/
SbBool
SoX3DMovieDecoder::getAudio(SoX3DAudioData & COIN_UNUSED_ARG(audio))
{
  return FALSE;
}

#endif // HAVE_X3D
