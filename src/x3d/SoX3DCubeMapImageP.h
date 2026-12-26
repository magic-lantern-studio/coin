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
