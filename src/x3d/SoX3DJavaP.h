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

#ifndef COIN_SOX3DJAVAP_H
#define COIN_SOX3DJAVAP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif // HAVE_CONFIG_H

#ifdef HAVE_X3D_JAVA

#include <memory>

#include <Inventor/SbBox3f.h>
#include <Inventor/SbVec2s.h>
#include <Inventor/SoSceneManager.h>
#include <Inventor/X3Dnodes/SoX3DBrowser.h>

class SoDirectionalLight;
class SoEvent;
class SoOffscreenRenderer;
class SoPerspectiveCamera;
class SoSeparator;

// Runs scripts in Java, see src/x3d/java/README.md.
class SoX3DJava {
public:
  static void init(void);
};

// Draws a scene to an image, and gets the events of the component which shows it.
class SoX3DJavaViewer {
public:
  enum MouseType { MOVED, PRESSED, RELEASED, WHEEL };

  SoX3DJavaViewer(void);
  ~SoX3DJavaViewer();

  static void init(void);

  SoX3DBrowser * getBrowser(void) { return &this->browser; }
  SbBool isChanged(void) const { return this->changed && this->updates == 0; }
  // The rows start at the top. Returns FALSE if there is no OpenGL.
  SbBool draw(const SbVec2s & size, int32_t * pixels);
  void setUpdate(SbBool begin);
  // The position is from the top left corner. The modifiers are 1 for shift, 2 for ctrl, and 4 for alt.
  void sendMouse(MouseType type, int button, int x, int y, int modifiers, double wheel);
  // The code is one of java.awt.event.KeyEvent.
  void sendKey(int code, int character, SbBool down, int modifiers);

private:
  SoX3DJavaViewer(const SoX3DJavaViewer &); // not implemented
  SoX3DJavaViewer & operator=(const SoX3DJavaViewer &);

  static void browserChanged(SoX3DBrowser * browser, SoX3DBrowser::Event event, void * closure);
  SoPerspectiveCamera * getCamera(void) const;
  SbBox3f getBox(void) const;
  void prepareFrame(void);
  SbBool sendEvent(SoEvent & event, int modifiers);
  void turn(const SbVec2s & from, const SbVec2s & to);
  void zoom(float factor);

  SoX3DBrowser browser;
  SoSceneManager manager;
  std::unique_ptr<SoOffscreenRenderer> renderer;
  SoSeparator * root;
  SoDirectionalLight * headlight;
  SbVec2s size, position;
  int updates;
  SbBool changed, turning, failed;
};

#endif // HAVE_X3D_JAVA

#endif // !COIN_SOX3DJAVAP_H
