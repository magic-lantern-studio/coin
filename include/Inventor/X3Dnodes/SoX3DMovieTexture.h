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

#ifndef COIN_SOX3DMOVIETEXTURE_H
#define COIN_SOX3DMOVIETEXTURE_H

#include <Inventor/X3Dnodes/SoX3DSoundSourceNode.h>
#include <Inventor/fields/SoMFString.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFNode.h>

class SbImage;
class SbString;
class SoX3DMovieDecoder;
class SoX3DMovieTextureP;

class COIN_DLL_API SoX3DMovieTexture : public SoX3DSoundSourceNode {
  typedef SoX3DSoundSourceNode inherited;
  SO_NODE_HEADER(SoX3DMovieTexture);

public:
  static void initClass(void);
  SoX3DMovieTexture(void);

  SoSFBool repeatS;
  SoSFBool repeatT;
  SoSFFloat speed;
  SoSFNode textureProperties;
  SoMFString url;

  typedef SoX3DMovieDecoder * DecoderCB(const SbString & filename, void * closure);
  static void setDecoderCallBack(DecoderCB * callback, void * closure);

  const SbImage & getImage(void);

  void doAction(SoAction * action) override;
  void GLRender(SoGLRenderAction * action) override;
  void callback(SoCallbackAction * action) override;
  void rayPick(SoRayPickAction * action) override;
  void notify(SoNotList * list) override;

protected:
  virtual ~SoX3DMovieTexture();

  SbBool readMedia(const SbString & filename, SoX3DAudioData & audio, double & duration) override;
  void mediaTimeChanged(const double time) override;

private:
  SoX3DMovieTextureP * pimpl;
};

#endif // !COIN_SOX3DMOVIETEXTURE_H
