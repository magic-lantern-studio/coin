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
  \class SoX3DMovieTexture SoX3DMovieTexture.h Inventor/X3Dnodes/SoX3DMovieTexture.h
  \brief The SoX3DMovieTexture class is the X3D MovieTexture node.

  \ingroup coin_X3Dnodes

  A texture with a movie. It can also be the source of an SoX3DSound. See ISO/IEC
  19775-1, 18.4.2.

  Coin does not read movies itself, see setDecoderCallBack(). There is no sound if the
  movie is played backwards.
*/

/*!
  \var SoSFBool SoX3DMovieTexture::repeatS
  Whether the image is repeated along S. Default value is \c TRUE.
*/

/*!
  \var SoSFBool SoX3DMovieTexture::repeatT
  Whether the image is repeated along T. Default value is \c TRUE.
*/

/*!
  \var SoSFFloat SoX3DMovieTexture::speed
  How much faster the movie is played. It is played backwards if this is negative.
  It can not be changed while the node is active.
*/

/*!
  \var SoSFNode SoX3DMovieTexture::textureProperties
  How the image is applied, as an SoX3DTextureProperties.
*/

/*!
  \var SoMFString SoX3DMovieTexture::url
  The movie file. If there are several, the first which can be read is used.
*/

#include <Inventor/X3Dnodes/SoX3DMovieTexture.h>

#include <Inventor/SbImage.h>
#include <Inventor/X3Dnodes/SoX3DAudioData.h>
#include <Inventor/X3Dnodes/SoX3DMovieDecoder.h>
#include <Inventor/X3Dnodes/SoX3DPixelTexture.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoRayPickAction.h>

#include "x3d/SoX3DMacrosP.h"

static SoX3DMovieTexture::DecoderCB * decoder_callback = NULL;
static void * decoder_closure = NULL;

// This does the work of a texture node for the current image. It is never in a
// scene, so it does not need a type of its own.
class SoX3DMovieFrame : public SoX3DPixelTexture {
public:
  const SbImage & getImage(void) override { return this->current; }
  SbImage current;
protected:
  virtual ~SoX3DMovieFrame() { }
};

class SoX3DMovieTextureP {
public:
  SoX3DMovieTextureP(void) : decoder(NULL), frame(new SoX3DMovieFrame) { this->frame->ref(); }
  ~SoX3DMovieTextureP() {
    this->frame->unref();
    delete this->decoder;
  }
  SoX3DMovieDecoder * decoder;
  SoX3DMovieFrame * frame;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DMovieTexture);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DMovieTexture::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DMovieTexture);
}

/*!
  Constructor.
*/
SoX3DMovieTexture::SoX3DMovieTexture(void)
{
  PRIVATE(this) = new SoX3DMovieTextureP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DMovieTexture);
  SO_X3D_ADD_FIELDS_MovieTexture();
  this->setMediaFields(&this->url, &this->speed);
}

/*!
  Destructor.
*/
SoX3DMovieTexture::~SoX3DMovieTexture()
{
  delete PRIVATE(this);
}

/*!
  Sets a function which returns a new decoder for a file, or \c NULL if it can not be
  read. The node deletes the decoder when it is not needed any more.
*/
void
SoX3DMovieTexture::setDecoderCallBack(DecoderCB * callback, void * closure)
{
  decoder_callback = callback;
  decoder_closure = closure;
}

/*!
  Returns the current image, which is empty if there is none.
*/
const SbImage &
SoX3DMovieTexture::getImage(void)
{
  return PRIVATE(this)->frame->getImage();
}

// Doc in parent
SbBool
SoX3DMovieTexture::readMedia(const SbString & filename, SoX3DAudioData & audio, double & duration)
{
  delete PRIVATE(this)->decoder;
  PRIVATE(this)->decoder = decoder_callback ? decoder_callback(filename, decoder_closure) : NULL;
  if (!PRIVATE(this)->decoder) return FALSE;
  duration = PRIVATE(this)->decoder->getDuration();
  (void) PRIVATE(this)->decoder->getAudio(audio);
  return TRUE;
}

// Doc in parent
void
SoX3DMovieTexture::mediaTimeChanged(const double time)
{
  SoX3DMovieTextureP * thisp = PRIVATE(this);
  if (!thisp->decoder || !thisp->decoder->getFrame(time, thisp->frame->current)) return;
  thisp->frame->touch();
  this->touch();
}

// Doc in parent
void
SoX3DMovieTexture::doAction(SoAction * action)
{
  PRIVATE(this)->frame->doAction(action);
}

// Doc in parent
void
SoX3DMovieTexture::GLRender(SoGLRenderAction * action)
{
  PRIVATE(this)->frame->GLRender(action);
}

// Doc in parent
void
SoX3DMovieTexture::callback(SoCallbackAction * action)
{
  PRIVATE(this)->frame->callback(action);
}

// Doc in parent
void
SoX3DMovieTexture::rayPick(SoRayPickAction * action)
{
  PRIVATE(this)->frame->rayPick(action);
}

// Doc in parent
void
SoX3DMovieTexture::notify(SoNotList * list)
{
  SoX3DMovieFrame * frame = PRIVATE(this)->frame;
  const SoField * field = list->getLastField();
  if (field == &this->repeatS) frame->repeatS = this->repeatS.getValue();
  else if (field == &this->repeatT) frame->repeatT = this->repeatT.getValue();
  else if (field == &this->textureProperties && frame->textureProperties.getValue() != this->textureProperties.getValue()) {
    frame->textureProperties = this->textureProperties.getValue();
  }
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
