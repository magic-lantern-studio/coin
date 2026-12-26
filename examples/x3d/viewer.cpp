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

// A small viewer for X3D files, which uses GLUT.
//
// Usage: x3dviewer FILE
//
// Mouse: drag to turn around the scene, wheel to go nearer or away. What is on a sensor
//        or link of the scene goes to the scene instead.
// Keys:  Page Up, Page Down, Home, End for the viewpoints, r to go back to the
//        viewpoint, and Escape to quit. Other keys go to the scene.

#include <cmath>
#include <cstdlib>
#include <iostream>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else // !__APPLE__
#include <GL/glut.h>
#endif // !__APPLE__

#include <Inventor/SbTime.h>
#include <Inventor/SoDB.h>
#include <Inventor/SoInteraction.h>
#include <Inventor/SoSceneManager.h>
#include <Inventor/X3Dnodes/SoX3DAnchor.h>
#include <Inventor/X3Dnodes/SoX3DBrowser.h>
#include <Inventor/X3Dnodes/SoX3DNavigationInfo.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/X3Dnodes/SoX3DViewpointNode.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/events/SoKeyboardEvent.h>
#include <Inventor/events/SoLocation2Event.h>
#include <Inventor/events/SoMouseButtonEvent.h>
#include <Inventor/nodes/SoDirectionalLight.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/nodes/SoSeparator.h>

static SoX3DBrowser * browser;
static SoSceneManager * manager;
static SoSeparator * root;
static SoDirectionalLight * headlight;
static SbVec2s windowsize(800, 600);
static SbVec2s last;           // where the mouse was
static SbBool turning = FALSE; // whether dragging turns the camera

static SoPerspectiveCamera *
getCamera(void)
{
  SoX3DScene * scene = browser->getCurrentScene();
  return scene ? scene->getCamera() : NULL;
}

// A script can replace the scene, and each scene has its own camera.
static void
browserChanged(SoX3DBrowser *, SoX3DBrowser::Event event, void *)
{
  if (event == SoX3DBrowser::INITIALIZED) {
    SoPerspectiveCamera * camera = getCamera();
    if (camera) root->replaceChild(0, camera);
  }
  else if (event == SoX3DBrowser::URL_ERROR) std::cerr << "A file can not be read" << std::endl;
}

// Links to viewpoints work without this. Other scenes replace the current one.
static void
linkFollowed(const SbString & url, void *, SoX3DAnchor * anchor)
{
  std::cout << "Link to " << url.getString() << std::endl;
  const SoX3DScene * scene = browser->getCurrentScene();
  browser->loadURL(anchor->url, anchor->parameter, scene->getExecutionContext());
}

static SbBox3f
getBox(void)
{
  SoGetBoundingBoxAction action(manager->getViewportRegion());
  action.apply(browser->getSceneGraph());
  return action.getBoundingBox();
}

// Sets what the scene leaves to the application, before each frame.
static void
prepareFrame(void)
{
  SoX3DScene * scene = browser->getCurrentScene();
  SoPerspectiveCamera * camera = getCamera();
  if (!camera) return;
  const SbBox3f box = getBox();
  if (!box.isEmpty()) {
    const float distance = (box.getCenter() - camera->position.getValue()).length();
    const float radius = (box.getMax() - box.getMin()).length() * 0.5f;
    const float farthest = (distance + radius) * 1.01f;
    camera->farDistance = farthest;
    camera->nearDistance = SbMax((distance - radius) * 0.99f, farthest * 0.001f);
  }
  const SoX3DNavigationInfo * info = scene->getBoundNavigationInfo();
  headlight->on = !info || info->headlight.getValue();
  SbVec3f direction;
  camera->orientation.getValue().multVec(SbVec3f(0.0f, 0.0f, -1.0f), direction);
  headlight->direction = direction;
}

static void
sceneChanged(void *, SoSceneManager *)
{
  glutPostRedisplay();
}

static void
display(void)
{
  prepareFrame();
  manager->render();
  glutSwapBuffers();
}

static void
reshape(int width, int height)
{
  windowsize.setValue(short(width), short(height));
  manager->setWindowSize(windowsize);
  manager->setSize(windowsize);
  manager->setViewportRegion(SbViewportRegion(windowsize));
  manager->scheduleRedraw();
}

// The time of the scene, and all else which Coin does later.
static void
timer(int)
{
  SoDB::getSensorManager()->processTimerQueue();
  SoDB::getSensorManager()->processDelayQueue(TRUE);
  glutTimerFunc(15, timer, 0);
}

static SbBool
sendEvent(SoEvent & event, int x, int y)
{
  const int modifiers = glutGetModifiers();
  event.setTime(SbTime::getTimeOfDay());
  event.setPosition(SbVec2s(short(x), short(windowsize[1] - 1 - y))); // Coin has y = 0 at the bottom
  event.setShiftDown((modifiers & GLUT_ACTIVE_SHIFT) != 0);
  event.setCtrlDown((modifiers & GLUT_ACTIVE_CTRL) != 0);
  event.setAltDown((modifiers & GLUT_ACTIVE_ALT) != 0);
  return manager->processEvent(&event);
}

static void
zoom(float factor)
{
  SoPerspectiveCamera * camera = getCamera();
  const SbBox3f box = getBox();
  if (!camera || box.isEmpty()) return;
  const SbVec3f center = box.getCenter();
  camera->position = center + (camera->position.getValue() - center) * factor;
}

static void
mouseButton(int button, int state, int x, int y)
{
  last.setValue(short(x), short(y));
  if (button == 3 || button == 4) { // the wheel, with X11 and FreeGLUT
    if (state == GLUT_DOWN) zoom(button == 3 ? 0.9f : 1.1f);
    return;
  }
  SoMouseButtonEvent event;
  event.setButton(button == GLUT_LEFT_BUTTON ? SoMouseButtonEvent::BUTTON1 :
                  button == GLUT_MIDDLE_BUTTON ? SoMouseButtonEvent::BUTTON2 : SoMouseButtonEvent::BUTTON3);
  event.setState(state == GLUT_DOWN ? SoButtonEvent::DOWN : SoButtonEvent::UP);
  const SbBool handled = sendEvent(event, x, y);
  turning = state == GLUT_DOWN && button == GLUT_LEFT_BUTTON && !handled;
}

static void
mouseMoved(int x, int y)
{
  SoPerspectiveCamera * camera = getCamera();
  if (turning && camera) {
    const SbBox3f box = getBox();
    const SbVec3f center = box.isEmpty() ? SbVec3f(0.0f, 0.0f, 0.0f) : box.getCenter();
    const SbRotation old = camera->orientation.getValue();
    const SbRotation turn = SbRotation(SbVec3f(1.0f, 0.0f, 0.0f), (last[1] - y) * 0.01f) *
      SbRotation(SbVec3f(0.0f, 1.0f, 0.0f), (last[0] - x) * 0.01f);
    const SbRotation orientation = turn * old;
    // The center stays at the same place in the window.
    SbVec3f offset;
    old.inverse().multVec(camera->position.getValue() - center, offset);
    orientation.multVec(offset, offset);
    camera->orientation = orientation;
    camera->position = center + offset;
  }
  else {
    SoLocation2Event event;
    (void) sendEvent(event, x, y);
  }
  last.setValue(short(x), short(y));
}

static void
sendKey(SoKeyboardEvent::Key key, char printable, SbBool down, int x, int y)
{
  SoKeyboardEvent event;
  event.setKey(key);
  event.setPrintableCharacter(printable);
  event.setState(down ? SoButtonEvent::DOWN : SoButtonEvent::UP);
  (void) sendEvent(event, x, y);
}

static void
sendCharacter(unsigned char character, SbBool down, int x, int y)
{
  // Most keys of SoKeyboardEvent have the value of the character without shift.
  const int key = character >= 'A' && character <= 'Z' ? character - 'A' + 'a' : character;
  sendKey(static_cast<SoKeyboardEvent::Key>(key), static_cast<char>(character), down, x, y);
}

static void
keyDown(unsigned char key, int x, int y)
{
  if (key == 27) {
    delete manager;
    root->unref();
    delete browser;
    exit(0);
  }
  if (key == 'r') {
    // Binding a viewpoint again removes what the viewer has changed. The camera must be
    // updated in between, or it would still have the same viewpoint.
    SoX3DScene * scene = browser->getCurrentScene();
    SoX3DViewpointNode * viewpoint = scene ? scene->getBoundViewpoint() : NULL;
    if (viewpoint) {
      viewpoint->set_bind = FALSE;
      (void) getCamera();
      viewpoint->set_bind = TRUE;
    }
    return;
  }
  sendCharacter(key, TRUE, x, y);
}

static void
keyUp(unsigned char key, int x, int y)
{
  sendCharacter(key, FALSE, x, y);
}

static void
specialKey(int key, int x, int y)
{
  switch (key) {
  case GLUT_KEY_PAGE_UP: browser->previousViewpoint(); break;
  case GLUT_KEY_PAGE_DOWN: browser->nextViewpoint(); break;
  case GLUT_KEY_HOME: browser->firstViewpoint(); break;
  case GLUT_KEY_END: browser->lastViewpoint(); break;
  case GLUT_KEY_UP: sendKey(SoKeyboardEvent::UP_ARROW, 0, TRUE, x, y); break;
  case GLUT_KEY_DOWN: sendKey(SoKeyboardEvent::DOWN_ARROW, 0, TRUE, x, y); break;
  case GLUT_KEY_LEFT: sendKey(SoKeyboardEvent::LEFT_ARROW, 0, TRUE, x, y); break;
  case GLUT_KEY_RIGHT: sendKey(SoKeyboardEvent::RIGHT_ARROW, 0, TRUE, x, y); break;
  default: break;
  }
}

int
main(int argc, char ** argv)
{
  glutInit(&argc, argv);
  if (argc != 2) {
    std::cerr << "Usage: " << argv[0] << " FILE" << std::endl;
    return 2;
  }
  SoDB::init();
  SoInteraction::init();

  browser = new SoX3DBrowser;
  root = new SoSeparator;
  root->ref();
  root->addChild(new SoPerspectiveCamera); // replaced by the one of the scene
  headlight = new SoDirectionalLight;
  root->addChild(headlight);
  root->addChild(browser->getSceneGraph());
  browser->addBrowserListener(browserChanged, NULL);
  SoX3DAnchor::setFetchURLCallBack(linkFollowed, NULL);

  SoMFString url;
  url.setValue(argv[1]);
  if (!browser->loadURL(url, SoMFString())) return 1;

  glutInitDisplayMode(GLUT_RGB | GLUT_DEPTH | GLUT_DOUBLE);
  glutInitWindowSize(windowsize[0], windowsize[1]);
  glutCreateWindow("Coin X3D viewer");
  glEnable(GL_DEPTH_TEST);

  manager = new SoSceneManager;
  manager->getGLRenderAction()->setTransparencyType(SoGLRenderAction::SORTED_OBJECT_BLEND);
  manager->setRenderCallback(sceneChanged, NULL);
  manager->setSceneGraph(root);
  manager->activate();

  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutMouseFunc(mouseButton);
  glutMotionFunc(mouseMoved);
  glutPassiveMotionFunc(mouseMoved);
  glutKeyboardFunc(keyDown);
  glutKeyboardUpFunc(keyUp);
  glutSpecialFunc(specialKey);
  glutTimerFunc(15, timer, 0);
  glutMainLoop();
  return 0;
}
