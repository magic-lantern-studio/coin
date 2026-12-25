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

#ifndef COIN_SOX3DVOLUMETEXTURESP_H
#define COIN_SOX3DVOLUMETEXTURESP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <map>

#include <Inventor/SbBasic.h>
#include <Inventor/SbVec3s.h>
#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SbImage;
class SoGLDisplayList;
class SoNode;
class SoState;

// Textures for a shader. SoGLImage is not used, as it always changes the size of images
// with three dimensions to powers of two.
class SoX3DVolumeTextures {
public:
  SoX3DVolumeTextures(void);
  ~SoX3DVolumeTextures();

  // The image of a node for textures with two or three dimensions. NULL if it has none.
  static const SbImage * getImage(SoNode * node);
  static SbBool is3D(const SoNode * node);

  // Uses the texture in the current texture unit. Needs a node with an image.
  void bind(SoState * state, SoNode * node, const SbBool nearest);
  // Removes the textures which are not used any more in the context of the state.
  void begin(SoState * state);
  void end(SoState * state);

private:
  SoX3DVolumeTextures(const SoX3DVolumeTextures &); // not implemented
  SoX3DVolumeTextures & operator=(const SoX3DVolumeTextures &);

  struct Key {
    SoNode * node;
    int context;
    SbBool nearest;
    bool operator<(const Key & other) const {
      if (this->node != other.node) return this->node < other.node;
      if (this->context != other.context) return this->context < other.context;
      return this->nearest < other.nearest;
    }
  };
  struct Entry {
    Entry(void) : list(NULL), nodeid(0), used(FALSE) { }
    SoGLDisplayList * list;
    SbUniqueId nodeid;
    SbBool used;
  };
  std::map<Key, Entry> entries;

  static void contextDestroyed(uint32_t context, void * closure);
#ifdef COIN_THREADSAFE
  // A context can be destroyed while another one is used for drawing.
  SbMutex mutex;
  void lock(void) { this->mutex.lock(); }
  void unlock(void) { this->mutex.unlock(); }
#else // !COIN_THREADSAFE
  void lock(void) { }
  void unlock(void) { }
#endif // !COIN_THREADSAFE
};

#endif // !COIN_SOX3DVOLUMETEXTURESP_H
