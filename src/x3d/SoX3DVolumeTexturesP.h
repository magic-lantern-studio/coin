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
