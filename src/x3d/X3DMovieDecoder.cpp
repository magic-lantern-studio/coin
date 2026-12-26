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
