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

// Does what the tests need of SoOffscreenRenderer, with a window which is not
// visible. On Windows, SoOffscreenRenderer first needs a context for a bitmap in
// memory, which the software renderer of Mesa does not have.

#ifndef COIN_X3D_TEST_WINDOWRENDERER_H
#define COIN_X3D_TEST_WINDOWRENDERER_H

#ifdef _WIN32

#include <iostream>
#include <vector>

#include <Inventor/SbColor.h>
#include <Inventor/SbViewportRegion.h>
#include <Inventor/SoOffscreenRenderer.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoGLCacheContextElement.h>
#include <Inventor/misc/SoContextHandler.h>
#include <Inventor/system/gl.h>

class WindowRenderer {
public:
  enum Components { RGB = SoOffscreenRenderer::RGB };

  WindowRenderer(const SbViewportRegion & regionarg)
    : region(regionarg), action(regionarg), background(0.0f, 0.0f, 0.0f), window(NULL), dc(NULL), context(NULL), id(0) { }

  ~WindowRenderer() {
    if (this->context) {
      const Current current(this->dc, this->context);
      SoContextHandler::destructingContext(this->id);
    }
    if (this->context) wglDeleteContext(this->context);
    if (this->dc) ReleaseDC(this->window, this->dc);
    if (this->window) DestroyWindow(this->window);
  }

  void setComponents(const Components) { }
  void setBackgroundColor(const SbColor & color) { this->background = color; }
  SoGLRenderAction * getGLRenderAction(void) { return &this->action; }
  const SbViewportRegion & getViewportRegion(void) const { return this->region; }
  const unsigned char * getBuffer(void) const { return this->pixels.data(); }

  // The scene is a node or a path.
  template <class Scene> SbBool render(Scene * scene) {
    if (!this->context && !this->create()) return FALSE;
    const Current current(this->dc, this->context);
    if (!current.ok) return FALSE;
    const SbVec2s size = this->region.getViewportSizePixels();
    SbViewportRegion whole;
    whole.setViewportPixels(0, 0, size[0], size[1]);
    this->action.setViewportRegion(whole);
    this->action.setCacheContext(this->id);
    glEnable(GL_DEPTH_TEST);
    glClearColor(this->background[0], this->background[1], this->background[2], 0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    this->action.apply(scene);

    this->pixels.resize(size_t(size[0]) * size_t(size[1]) * 3);
    glPushClientAttrib(GL_CLIENT_PIXEL_STORE_BIT);
    glPixelStorei(GL_PACK_ROW_LENGTH, 0);
    glPixelStorei(GL_PACK_SKIP_ROWS, 0);
    glPixelStorei(GL_PACK_SKIP_PIXELS, 0);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, size[0], size[1], GL_RGB, GL_UNSIGNED_BYTE, this->pixels.data());
    glPopClientAttrib();
    return TRUE;
  }

private:
  WindowRenderer(const WindowRenderer &);
  WindowRenderer & operator=(const WindowRenderer &);

  // Makes a context the current one, and at the end the one from before.
  struct Current {
    Current(HDC dc, HGLRC context)
      : olddc(wglGetCurrentDC()), oldcontext(wglGetCurrentContext()), ok(wglMakeCurrent(dc, context) != FALSE) { }
    ~Current() { wglMakeCurrent(this->olddc, this->oldcontext); }
    HDC olddc;
    HGLRC oldcontext;
    bool ok;
  };

  bool create(void) {
    const SbVec2s size = this->region.getViewportSizePixels();
    const char * const name = "CoinX3DTest";
    WNDCLASSA windowclass = WNDCLASSA();
    windowclass.style = CS_OWNDC;
    windowclass.lpfnWndProc = DefWindowProcA;
    windowclass.hInstance = GetModuleHandleA(NULL);
    windowclass.lpszClassName = name;
    RegisterClassA(&windowclass); // it can be there already
    if (!this->window) {
      this->window = CreateWindowExA(0, name, name, WS_POPUP | WS_CLIPCHILDREN | WS_CLIPSIBLINGS, 0, 0, size[0], size[1],
                                     NULL, NULL, windowclass.hInstance, NULL);
    }
    if (!this->window) return this->failed("CreateWindowEx");
    if (!this->dc) this->dc = GetDC(this->window);
    if (!this->dc) return this->failed("GetDC");

    PIXELFORMATDESCRIPTOR format = PIXELFORMATDESCRIPTOR();
    format.nSize = sizeof(format);
    format.nVersion = 1;
    format.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    format.iPixelType = PFD_TYPE_RGBA;
    format.cColorBits = 24;
    format.cAlphaBits = 8;
    format.cDepthBits = 24;
    format.cStencilBits = 8;
    const int index = ChoosePixelFormat(this->dc, &format);
    if (index == 0) return this->failed("ChoosePixelFormat");
    if (!SetPixelFormat(this->dc, index, &format)) return this->failed("SetPixelFormat");
    this->context = wglCreateContext(this->dc);
    if (!this->context) return this->failed("wglCreateContext");
    this->id = SoGLCacheContextElement::getUniqueCacheContext();
    const Current current(this->dc, this->context);
    if (current.ok) std::cerr << "OpenGL " << glGetString(GL_VERSION) << ", " << glGetString(GL_RENDERER) << '\n';
    return true;
  }

  bool failed(const char * function) const {
    std::cerr << function << " failed with error " << GetLastError() << '\n';
    return false;
  }

  const SbViewportRegion region;
  SoGLRenderAction action;
  SbColor background;
  std::vector<unsigned char> pixels;
  HWND window;
  HDC dc;
  HGLRC context;
  uint32_t id;
};

#endif // _WIN32

#endif // !COIN_X3D_TEST_WINDOWRENDERER_H
