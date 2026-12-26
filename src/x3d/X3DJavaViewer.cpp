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

#include "x3d/SoX3DJavaP.h"

#ifdef HAVE_X3D_JAVA

#include <algorithm>
#include <cmath>
#include <cstring>

#include <Inventor/SbTime.h>
#include <Inventor/SbViewportRegion.h>
#include <Inventor/SoOffscreenRenderer.h>
#include <Inventor/X3Dnodes/SoX3DAnchor.h>
#include <Inventor/X3Dnodes/SoX3DNavigationInfo.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/events/SoKeyboardEvent.h>
#include <Inventor/events/SoLocation2Event.h>
#include <Inventor/events/SoMouseButtonEvent.h>
#include <Inventor/nodes/SoDirectionalLight.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/nodes/SoSeparator.h>

#include "coindefs.h"

// The one which sends an event to its scene, for links.
static SoX3DJavaViewer * current_viewer = NULL;

static void
link_followed(const SbString & COIN_UNUSED_ARG(url), void * COIN_UNUSED_ARG(closure), SoX3DAnchor * anchor)
{
  SoX3DBrowser * browser = current_viewer ? current_viewer->getBrowser() : NULL;
  const SoX3DScene * scene = browser ? browser->getCurrentScene() : NULL;
  if (scene) (void) browser->loadURL(anchor->url, anchor->parameter, scene->getExecutionContext());
}

// Fields also notify if they get the value which they have already, and then the scene
// would be drawn all the time.
template <class Field, class Value> static void
set_value(Field & field, const Value & value)
{
  if (field.getValue() != value) field.setValue(value);
}

void
SoX3DJavaViewer::init(void)
{
  SoX3DAnchor::setFetchURLCallBack(link_followed, NULL);
}

SoX3DJavaViewer::SoX3DJavaViewer(void)
  : root(new SoSeparator), headlight(new SoDirectionalLight), size(1, 1), position(0, 0), updates(0), changed(TRUE), turning(FALSE),
    failed(FALSE)
{
  this->root->ref();
  this->root->addChild(new SoPerspectiveCamera); // replaced by the one of the scene
  this->root->addChild(this->headlight);
  this->root->addChild(this->browser.getSceneGraph());
  this->browser.addBrowserListener(browserChanged, this);
  SoX3DScene * scene = SoX3DBrowser::createScene("Immersive");
  this->browser.replaceWorld(scene);
  // This does not draw, but knows when the scene has changed.
  this->manager.setRenderCallback([](void * closure, SoSceneManager *) {
    static_cast<SoX3DJavaViewer *>(closure)->changed = TRUE;
  }, this);
  this->manager.setSceneGraph(this->root);
  this->manager.activate();
}

SoX3DJavaViewer::~SoX3DJavaViewer()
{
  if (current_viewer == this) current_viewer = NULL;
  this->manager.deactivate();
  this->manager.setSceneGraph(NULL);
  this->browser.replaceWorld(NULL);
  this->browser.removeBrowserListener(browserChanged, this);
  this->root->unref();
}

// Each scene has its own camera.
void
SoX3DJavaViewer::browserChanged(SoX3DBrowser * COIN_UNUSED_ARG(browser), SoX3DBrowser::Event event, void * closure)
{
  SoX3DJavaViewer * thisp = static_cast<SoX3DJavaViewer *>(closure);
  if (event != SoX3DBrowser::INITIALIZED) return;
  if (SoPerspectiveCamera * camera = thisp->getCamera()) thisp->root->replaceChild(0, camera);
  thisp->turning = FALSE;
  thisp->changed = TRUE;
}

SoPerspectiveCamera *
SoX3DJavaViewer::getCamera(void) const
{
  SoX3DScene * scene = this->browser.getCurrentScene();
  return scene ? scene->getCamera() : NULL;
}

SbBox3f
SoX3DJavaViewer::getBox(void) const
{
  const SbViewportRegion region(this->size);
  SoGetBoundingBoxAction action(region);
  action.apply(this->browser.getSceneGraph());
  return action.getBoundingBox();
}

// Sets what the scene leaves to the application.
void
SoX3DJavaViewer::prepareFrame(void)
{
  SoPerspectiveCamera * camera = this->getCamera();
  if (!camera) return;
  const SbBox3f box = this->getBox();
  if (!box.isEmpty()) {
    const float distance = (box.getCenter() - camera->position.getValue()).length();
    const float radius = (box.getMax() - box.getMin()).length() * 0.5f;
    const float farthest = std::max((distance + radius) * 1.01f, 1e-6f);
    set_value(camera->farDistance, farthest);
    set_value(camera->nearDistance, std::max((distance - radius) * 0.99f, farthest * 0.001f));
  }
  const SoX3DNavigationInfo * info = this->browser.getCurrentScene()->getBoundNavigationInfo();
  set_value(this->headlight->on, SbBool(!info || info->headlight.getValue()));
  SbVec3f direction;
  camera->orientation.getValue().multVec(SbVec3f(0.0f, 0.0f, -1.0f), direction);
  set_value(this->headlight->direction, direction);
}

SbBool
SoX3DJavaViewer::draw(const SbVec2s & newsize, int32_t * pixels)
{
  if (this->failed) return FALSE;
  if (newsize != this->size || !this->renderer) {
    this->size = newsize;
    const SbViewportRegion region(newsize);
    this->manager.setWindowSize(newsize);
    this->manager.setSize(newsize);
    this->manager.setViewportRegion(region);
    if (this->renderer) this->renderer->setViewportRegion(region);
    else {
      this->renderer.reset(new SoOffscreenRenderer(region));
      this->renderer->setComponents(SoOffscreenRenderer::RGB);
      this->renderer->getGLRenderAction()->setTransparencyType(SoGLRenderAction::SORTED_OBJECT_BLEND);
    }
  }
  this->prepareFrame();
  this->changed = FALSE;
  if (!this->renderer->render(this->root)) {
    this->failed = TRUE;
    SoDebugError::postWarning("SoX3DBrowser", "The scene can not be drawn, as there is no OpenGL.");
    return FALSE;
  }
  const unsigned char * bytes = this->renderer->getBuffer();
  const int width = newsize[0], height = newsize[1];
  for (int y = height - 1; y >= 0; y--) {
    const unsigned char * row = bytes + size_t(y) * width * 3;
    for (int x = 0; x < width; x++, row += 3) *pixels++ = (row[0] << 16) | (row[1] << 8) | row[2];
  }
  return TRUE;
}

void
SoX3DJavaViewer::setUpdate(const SbBool begin)
{
  if (begin) {
    this->updates++;
    this->browser.beginUpdate();
  }
  else if (this->updates > 0) {
    this->updates--;
    this->browser.endUpdate();
  }
}

SbBool
SoX3DJavaViewer::sendEvent(SoEvent & event, const int modifiers)
{
  event.setTime(SbTime::getTimeOfDay());
  event.setPosition(this->position);
  event.setShiftDown((modifiers & 1) != 0);
  event.setCtrlDown((modifiers & 2) != 0);
  event.setAltDown((modifiers & 4) != 0);
  SoX3DJavaViewer * previous = current_viewer;
  current_viewer = this;
  const SbBool handled = this->manager.processEvent(&event);
  current_viewer = previous;
  return handled;
}

void
SoX3DJavaViewer::turn(const SbVec2s & from, const SbVec2s & to)
{
  SoPerspectiveCamera * camera = this->getCamera();
  if (!camera) return;
  const SbBox3f box = this->getBox();
  const SbVec3f center = box.isEmpty() ? SbVec3f(0.0f, 0.0f, 0.0f) : box.getCenter();
  const SbRotation old = camera->orientation.getValue();
  const SbRotation orientation = SbRotation(SbVec3f(1.0f, 0.0f, 0.0f), (to[1] - from[1]) * 0.01f) *
    SbRotation(SbVec3f(0.0f, 1.0f, 0.0f), (from[0] - to[0]) * 0.01f) * old;
  // The center stays at the same place.
  SbVec3f offset;
  old.inverse().multVec(camera->position.getValue() - center, offset);
  orientation.multVec(offset, offset);
  camera->orientation = orientation;
  camera->position = center + offset;
}

void
SoX3DJavaViewer::zoom(const float factor)
{
  SoPerspectiveCamera * camera = this->getCamera();
  const SbBox3f box = this->getBox();
  if (!camera || box.isEmpty()) return;
  const SbVec3f center = box.getCenter();
  camera->position = center + (camera->position.getValue() - center) * factor;
}

void
SoX3DJavaViewer::sendMouse(const MouseType type, const int button, const int x, const int y, const int modifiers, const double wheel)
{
  const SbVec2s last = this->position;
  this->position.setValue(short(x), short(this->size[1] - 1 - y));
  if (type == WHEEL) return this->zoom(std::pow(1.1f, float(wheel)));
  if (type == MOVED) {
    if (this->turning) return this->turn(last, this->position);
    SoLocation2Event event;
    (void) this->sendEvent(event, modifiers);
    return;
  }
  // The second button of Java is the one in the middle, as here.
  SoMouseButtonEvent event;
  event.setButton(button == 1 ? SoMouseButtonEvent::BUTTON1 : button == 2 ? SoMouseButtonEvent::BUTTON2 : SoMouseButtonEvent::BUTTON3);
  event.setState(type == PRESSED ? SoButtonEvent::DOWN : SoButtonEvent::UP);
  const SbBool handled = this->sendEvent(event, modifiers);
  this->turning = type == PRESSED && button == 1 && !handled;
}

static SoKeyboardEvent::Key
get_key(const int code)
{
  static const struct { int code; SoKeyboardEvent::Key key; } others[] = {
    { 8, SoKeyboardEvent::BACKSPACE }, { 9, SoKeyboardEvent::TAB }, { 10, SoKeyboardEvent::RETURN },
    { 16, SoKeyboardEvent::LEFT_SHIFT }, { 17, SoKeyboardEvent::LEFT_CONTROL }, { 18, SoKeyboardEvent::LEFT_ALT },
    { 27, SoKeyboardEvent::ESCAPE }, { 33, SoKeyboardEvent::PAGE_UP }, { 34, SoKeyboardEvent::PAGE_DOWN },
    { 35, SoKeyboardEvent::END }, { 36, SoKeyboardEvent::HOME }, { 37, SoKeyboardEvent::LEFT_ARROW },
    { 38, SoKeyboardEvent::UP_ARROW }, { 39, SoKeyboardEvent::RIGHT_ARROW }, { 40, SoKeyboardEvent::DOWN_ARROW },
    { 127, SoKeyboardEvent::KEY_DELETE }, { 155, SoKeyboardEvent::INSERT }, { 192, SoKeyboardEvent::GRAVE },
    { 222, SoKeyboardEvent::APOSTROPHE }
  };
  if (code >= 'A' && code <= 'Z') return static_cast<SoKeyboardEvent::Key>(code - 'A' + 'a');
  if (code >= 112 && code <= 123) return static_cast<SoKeyboardEvent::Key>(SoKeyboardEvent::F1 + (code - 112));
  for (size_t i = 0; i < sizeof(others) / sizeof(others[0]); i++) if (others[i].code == code) return others[i].key;
  // These have the value of the character in both.
  return code < 128 && code > 0 && strchr(" ,-./0123456789;=[\\]", code) ? static_cast<SoKeyboardEvent::Key>(code) : SoKeyboardEvent::ANY;
}

void
SoX3DJavaViewer::sendKey(const int code, const int character, const SbBool down, const int modifiers)
{
  SoKeyboardEvent event;
  event.setKey(get_key(code));
  // The keys of X3D have only one byte for this.
  event.setPrintableCharacter(character > 0 && character < 128 ? char(character) : '\0');
  event.setState(down ? SoButtonEvent::DOWN : SoButtonEvent::UP);
  if (this->sendEvent(event, modifiers) || !down) return;
  if (event.getKey() == SoKeyboardEvent::PAGE_UP) this->browser.previousViewpoint();
  else if (event.getKey() == SoKeyboardEvent::PAGE_DOWN) this->browser.nextViewpoint();
  else if (event.getKey() == SoKeyboardEvent::HOME) this->browser.firstViewpoint();
  else if (event.getKey() == SoKeyboardEvent::END) this->browser.lastViewpoint();
}

#endif // HAVE_X3D_JAVA
