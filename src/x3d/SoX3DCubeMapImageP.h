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

#ifndef COIN_SOX3DCUBEMAPIMAGEP_H
#define COIN_SOX3DCUBEMAPIMAGEP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <map>
#include <vector>

#include <Inventor/SbImage.h>
#include <Inventor/misc/SoGLImage.h>

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

// A cube map for OpenGL. SoGLCubeMapImage has no mipmaps and only one kind of filter.
class SoX3DCubeMapImage : public SoGLImage {
public:
  // The images have the order of SoX3DEnvironmentTextureNode::Side, and the same size.
  // They are copied. The flags are those of SoGLImage.
  SoX3DCubeMapImage(const SbImage * images, const uint32_t flags);
  SoGLDisplayList * getGLDisplayList(SoState * state) override;
  void unref(SoState * state = NULL) override;

protected:
  virtual ~SoX3DCubeMapImage();

private:
  static void contextDestroyed(uint32_t context, void * closure);
  SoGLDisplayList * create(SoState * state) const;

  SbImage first; // for SoGLImage
  int size, numcomponents;
  std::vector<unsigned char> pixels[6]; // as OpenGL has them
  uint32_t flags;
  std::map<int, SoGLDisplayList *> lists; // for each context
#ifdef COIN_THREADSAFE
  SbMutex mutex;
#endif // COIN_THREADSAFE
};

#endif // !COIN_SOX3DCUBEMAPIMAGEP_H
