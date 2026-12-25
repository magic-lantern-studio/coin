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

#include "x3d/SoX3DCubeMapImageP.h"

#include <algorithm>

#include <Inventor/C/glue/gl.h>
#include <Inventor/X3Dnodes/SoX3DEnvironmentTextureNode.h>
#include <Inventor/elements/SoGLCacheContextElement.h>
#include <Inventor/elements/SoGLDisplayList.h>
#include <Inventor/misc/SoContextHandler.h>
#include <Inventor/system/gl.h>

#include "glue/glp.h"
#include "x3d/SoX3DPixelsP.h"

// This is part of OpenGL 1.4.
#ifndef GL_GENERATE_MIPMAP
#define GL_GENERATE_MIPMAP 0x8191
#endif // !GL_GENERATE_MIPMAP

SoX3DCubeMapImage::SoX3DCubeMapImage(const SbImage * images, const uint32_t flagsarg)
  : size(0), numcomponents(0), flags(flagsarg)
{
  for (int i = 0; i < 6; i++) {
    SbVec2s imagesize;
    int components;
    (void) images[i].getValue(imagesize, components);
    this->size = imagesize[0];
    this->numcomponents = SoX3DPixels::combine(this->numcomponents, components);
  }
  const size_t numpixels = size_t(this->size) * size_t(this->size);
  SbBool transparent = FALSE;
  for (int i = 0; i < 6; i++) {
    SbVec2s imagesize;
    int components;
    const unsigned char * bytes = images[i].getValue(imagesize, components);
    std::vector<unsigned char> & to = this->pixels[i];
    to.resize(numpixels * size_t(this->numcomponents));
    SoX3DPixels::convert(bytes, components, &to[0], this->numcomponents, numpixels);
    if (this->numcomponents % 2 == 0) {
      for (size_t j = size_t(this->numcomponents) - 1; j < to.size() && !transparent; j += size_t(this->numcomponents)) {
        transparent = to[j] < 255;
      }
    }
    if (i == 0) this->first.setValue(imagesize, this->numcomponents, &to[0]);
    // OpenGL has the images for the four sides upside down and mirrored, as seen from the
    // inside with the Y axis up.
    if (i != SoX3DEnvironmentTextureNode::TOP && i != SoX3DEnvironmentTextureNode::BOTTOM) {
      const size_t num = size_t(this->numcomponents);
      for (size_t a = 0, b = numpixels - 1; a < b; a++, b--) {
        std::swap_ranges(to.begin() + long(a * num), to.begin() + long((a + 1) * num), to.begin() + long(b * num));
      }
    }
  }
  this->setFlags(flagsarg | FORCE_ALPHA_TEST_FALSE | (transparent ? FORCE_TRANSPARENCY_TRUE : FORCE_TRANSPARENCY_FALSE));
  // This is where the number of components is taken from. It is not used for drawing.
  this->setData(&this->first, CLAMP_TO_EDGE, CLAMP_TO_EDGE);
  SoContextHandler::addContextDestructionCallback(contextDestroyed, this);
}

SoX3DCubeMapImage::~SoX3DCubeMapImage()
{
  SoContextHandler::removeContextDestructionCallback(contextDestroyed, this);
}

void
SoX3DCubeMapImage::unref(SoState * state)
{
#ifdef COIN_THREADSAFE
  this->mutex.lock();
#endif // COIN_THREADSAFE
  std::map<int, SoGLDisplayList *>::iterator it;
  for (it = this->lists.begin(); it != this->lists.end(); ++it) it->second->unref(state);
  this->lists.clear();
#ifdef COIN_THREADSAFE
  this->mutex.unlock();
#endif // COIN_THREADSAFE
  SoGLImage::unref(state);
}

void
SoX3DCubeMapImage::contextDestroyed(uint32_t context, void * closure)
{
  SoX3DCubeMapImage * thisp = static_cast<SoX3DCubeMapImage *>(closure);
#ifdef COIN_THREADSAFE
  thisp->mutex.lock();
#endif // COIN_THREADSAFE
  const std::map<int, SoGLDisplayList *>::iterator it = thisp->lists.find(int(context));
  if (it != thisp->lists.end()) {
    it->second->unref(NULL);
    thisp->lists.erase(it);
  }
#ifdef COIN_THREADSAFE
  thisp->mutex.unlock();
#endif // COIN_THREADSAFE
}

SoGLDisplayList *
SoX3DCubeMapImage::getGLDisplayList(SoState * state)
{
#ifdef COIN_THREADSAFE
  this->mutex.lock();
#endif // COIN_THREADSAFE
  SoGLDisplayList *& list = this->lists[SoGLCacheContextElement::get(state)];
  if (!list) list = this->create(state);
  SoGLDisplayList * result = list;
#ifdef COIN_THREADSAFE
  this->mutex.unlock();
#endif // COIN_THREADSAFE
  return result;
}

SoGLDisplayList *
SoX3DCubeMapImage::create(SoState * state) const
{
  static const GLenum targets[6] = { // in the order of the sides
    GL_TEXTURE_CUBE_MAP_NEGATIVE_Z, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_X,
    GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y
  };
  static const GLenum formats[4] = { GL_LUMINANCE, GL_LUMINANCE_ALPHA, GL_RGB, GL_RGBA };
  const cc_glglue * glue = cc_glglue_instance(SoGLCacheContextElement::get(state));

  // The flags have these names for a texture with mipmaps, see SoX3DTextureSettings.
  const SbBool standard = (this->flags & USE_QUALITY_VALUE) != 0;
  const SbBool mipmaps = standard || !(this->flags & NO_MIPMAP);
  const SbBool within = standard || (this->flags & LINEAR_MIPMAP_FILTER) != 0;
  const SbBool between = standard || (this->flags & LINEAR_MIN_FILTER) != 0;
  const GLint minfilter = !mipmaps ? (between ? GL_LINEAR : GL_NEAREST) :
    within ? (between ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR_MIPMAP_NEAREST) :
    (between ? GL_NEAREST_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_NEAREST);

  SoGLDisplayList * list = new SoGLDisplayList(state, SoGLDisplayList::TEXTURE_OBJECT);
  list->ref();
  list->setTextureTarget(int(GL_TEXTURE_CUBE_MAP));
  list->open(state);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, standard || (this->flags & LINEAR_MAG_FILTER) ? GL_LINEAR : GL_NEAREST);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, minfilter);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
  const SbBool generate = glue->glGenerateMipmap != NULL;
  if (mipmaps && !generate) glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_GENERATE_MIPMAP, GL_TRUE);
  glPushClientAttrib(GL_CLIENT_PIXEL_STORE_BIT);
  glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
  glPixelStorei(GL_UNPACK_SKIP_ROWS, 0);
  glPixelStorei(GL_UNPACK_SKIP_PIXELS, 0);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  for (int i = 0; i < 6; i++) {
    glTexImage2D(targets[i], 0, this->numcomponents, this->size, this->size, 0,
                 formats[this->numcomponents - 1], GL_UNSIGNED_BYTE, &this->pixels[i][0]);
  }
  glPopClientAttrib();
  if (mipmaps && generate) cc_glglue_glGenerateMipmap(glue, GL_TEXTURE_CUBE_MAP);
  list->close(state);
  return list;
}


#endif // HAVE_X3D
