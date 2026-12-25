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

#include "x3d/SoX3DVolumeTexturesP.h"

#include <algorithm>
#include <vector>

#include <Inventor/C/glue/gl.h>
#include <Inventor/SbImage.h>
#include <Inventor/X3Dnodes/SoX3DTexture2DNode.h>
#include <Inventor/X3Dnodes/SoX3DTexture3DNode.h>
#include <Inventor/elements/SoGLCacheContextElement.h>
#include <Inventor/elements/SoGLDisplayList.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/misc/SoContextHandler.h>
#include <Inventor/misc/SoGLDriverDatabase.h>
#include <Inventor/system/gl.h>

#include "glue/glp.h"

SoX3DVolumeTextures::SoX3DVolumeTextures(void)
{
  SoContextHandler::addContextDestructionCallback(contextDestroyed, this);
}

SoX3DVolumeTextures::~SoX3DVolumeTextures()
{
  SoContextHandler::removeContextDestructionCallback(contextDestroyed, this);
  // Without a state, they are deleted when their context is used the next time.
  std::map<Key, Entry>::iterator it;
  for (it = this->entries.begin(); it != this->entries.end(); ++it) it->second.list->unref(NULL);
}

SbBool
SoX3DVolumeTextures::is3D(const SoNode * node)
{
  return node && node->isOfType(SoX3DTexture3DNode::getClassTypeId());
}

const SbImage *
SoX3DVolumeTextures::getImage(SoNode * node)
{
  const SbImage * image = NULL;
  if (is3D(node)) image = &static_cast<SoX3DTexture3DNode *>(node)->getImage();
  else if (node && node->isOfType(SoX3DTexture2DNode::getClassTypeId())) {
    image = &static_cast<SoX3DTexture2DNode *>(node)->getImage();
  }
  SbVec3s size;
  int numcomponents;
  return image && image->getValue(size, numcomponents) && size[0] > 0 && size[1] > 0 ? image : NULL;
}

void
SoX3DVolumeTextures::begin(SoState * state)
{
  const int context = SoGLCacheContextElement::get(state);
  this->lock();
  std::map<Key, Entry>::iterator it;
  for (it = this->entries.begin(); it != this->entries.end(); ++it) {
    if (it->first.context == context) it->second.used = FALSE;
  }
  this->unlock();
}

void
SoX3DVolumeTextures::end(SoState * state)
{
  const int context = SoGLCacheContextElement::get(state);
  this->lock();
  std::map<Key, Entry>::iterator it = this->entries.begin();
  while (it != this->entries.end()) {
    // The key can have a node which is deleted, so it is only compared.
    if (it->first.context != context || it->second.used) ++it;
    else {
      it->second.list->unref(state);
      this->entries.erase(it++);
    }
  }
  this->unlock();
}

// Without this, the textures would wait for a context which is never used again.
void
SoX3DVolumeTextures::contextDestroyed(uint32_t context, void * closure)
{
  SoX3DVolumeTextures * thisp = static_cast<SoX3DVolumeTextures *>(closure);
  thisp->lock();
  std::map<Key, Entry>::iterator it = thisp->entries.begin();
  while (it != thisp->entries.end()) {
    if (it->first.context != int(context)) ++it;
    else {
      // SoGLCacheContextElement deletes it, as its own callback is the last one.
      it->second.list->unref(NULL);
      thisp->entries.erase(it++);
    }
  }
  thisp->unlock();
}

namespace {

// Makes an image smaller. Each new value is the average of those it replaces.
std::vector<unsigned char>
shrink(const unsigned char * from, const int size[3], const int target[3], const int num)
{
  std::vector<unsigned char> to(size_t(target[0]) * target[1] * target[2] * num);
  size_t next = 0;
  int low[3], high[3], at[3];
  for (at[2] = 0; at[2] < target[2]; at[2]++) {
    for (at[1] = 0; at[1] < target[1]; at[1]++) {
      for (at[0] = 0; at[0] < target[0]; at[0]++) {
        for (int i = 0; i < 3; i++) {
          low[i] = int(int64_t(at[i]) * size[i] / target[i]);
          high[i] = std::max(low[i] + 1, int(int64_t(at[i] + 1) * size[i] / target[i]));
        }
        const unsigned int count = (high[0] - low[0]) * (high[1] - low[1]) * (high[2] - low[2]);
        for (int c = 0; c < num; c++) {
          unsigned int sum = count / 2;
          for (int z = low[2]; z < high[2]; z++) {
            for (int y = low[1]; y < high[1]; y++) {
              const unsigned char * row = from + ((size_t(z) * size[1] + y) * size[0] + low[0]) * num + c;
              for (int x = low[0]; x < high[0]; x++, row += num) sum += *row;
            }
          }
          to[next++] = static_cast<unsigned char>(sum / count);
        }
      }
    }
  }
  return to;
}

void
upload(const cc_glglue * glue, const SbImage & image, const SbBool is3d)
{
  SbVec3s dimensions;
  int num;
  const unsigned char * bytes = image.getValue(dimensions, num);
  const int size[3] = { dimensions[0], dimensions[1], is3d ? std::max(int(dimensions[2]), 1) : 1 };
  int target[3] = { size[0], size[1], size[2] };

  const GLenum format = coin_glglue_get_texture_format(glue, num);
  const GLint internal = coin_glglue_get_internal_texture_format(glue, num, FALSE);
  if (!SoGLDriverDatabase::isSupported(glue, SO_GL_NON_POWER_OF_TWO_TEXTURES)) {
    for (int i = 0; i < 3; i++) {
      int power = 1;
      while (power * 2 <= target[i]) power *= 2;
      target[i] = power;
    }
  }
  while (!coin_glglue_is_texture_size_legal(glue, target[0], target[1], is3d ? target[2] : 0, internal, format, GL_UNSIGNED_BYTE, FALSE)) {
    int * largest = std::max_element(target, target + 3);
    if (*largest <= 1) break;
    *largest /= 2;
  }
  std::vector<unsigned char> smaller;
  if (!std::equal(size, size + 3, target)) {
    SoDebugError::postWarning("SoX3DVolumeTextures", "OpenGL can not have a texture with a size of %d x %d x %d here. %d x %d x %d is used.",
                              size[0], size[1], size[2], target[0], target[1], target[2]);
    smaller = shrink(bytes, size, target, num);
    bytes = &smaller[0];
  }
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  if (is3d) {
    cc_glglue_glTexImage3D(glue, GL_TEXTURE_3D, 0, internal, target[0], target[1], target[2], 0, format, GL_UNSIGNED_BYTE, bytes);
  }
  else glTexImage2D(GL_TEXTURE_2D, 0, internal, target[0], target[1], 0, format, GL_UNSIGNED_BYTE, bytes);
}

} // namespace

void
SoX3DVolumeTextures::bind(SoState * state, SoNode * node, const SbBool nearest)
{
  const Key key = { node, SoGLCacheContextElement::get(state), nearest };
  this->lock();
  Entry & entry = this->entries[key];
  entry.used = TRUE;
  if (entry.list && entry.nodeid == node->getNodeId()) {
    entry.list->call(state);
    this->unlock();
    return;
  }
  if (entry.list) entry.list->unref(state);
  const SbBool is3d = is3D(node);
  const GLenum target = is3d ? GL_TEXTURE_3D : GL_TEXTURE_2D;
  entry.nodeid = node->getNodeId();
  entry.list = new SoGLDisplayList(state, SoGLDisplayList::TEXTURE_OBJECT);
  entry.list->ref();
  entry.list->setTextureTarget(int(target));
  entry.list->open(state);
  const GLint filter = nearest ? GL_NEAREST : GL_LINEAR;
  glTexParameteri(target, GL_TEXTURE_MIN_FILTER, filter);
  glTexParameteri(target, GL_TEXTURE_MAG_FILTER, filter);
  glTexParameteri(target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  if (is3d) glTexParameteri(target, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
  upload(cc_glglue_instance(key.context), *getImage(node), is3d);
  entry.list->close(state);
  entry.list->call(state);
  this->unlock();
}

#endif // HAVE_X3D
