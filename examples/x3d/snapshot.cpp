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

// Draws an X3D file to an image file, without a window.
//
// Usage: x3dsnapshot FILE IMAGE [SECONDS]
//
// The scene runs for some seconds first, which is useful for animations. The format is
// from the end of the name of the image, such as .png. This needs the simage library.
// Without it, the file is always an SGI image, whose name should end with .rgb.

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>

#include <Inventor/SbTime.h>
#include <Inventor/SoDB.h>
#include <Inventor/SoInput.h>
#include <Inventor/SoInteraction.h>
#include <Inventor/SoOffscreenRenderer.h>
#include <Inventor/X3Dnodes/SoX3DDB.h>
#include <Inventor/X3Dnodes/SoX3DNavigationInfo.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/fields/SoSFTime.h>
#include <Inventor/nodes/SoDirectionalLight.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/sensors/SoSensorManager.h>

// The camera of a scene does not know how far away things are.
static void
setClipping(SoPerspectiveCamera * camera, SoNode * scene, const SbViewportRegion & region)
{
  SoGetBoundingBoxAction action(region);
  action.apply(scene);
  const SbBox3f box = action.getBoundingBox();
  if (box.isEmpty()) return;
  const float distance = (box.getCenter() - camera->position.getValue()).length();
  const float radius = (box.getMax() - box.getMin()).length() * 0.5f;
  camera->farDistance = (distance + radius) * 1.01f;
  camera->nearDistance = SbMax((distance - radius) * 0.99f, camera->farDistance.getValue() * 0.001f);
}

int
main(int argc, char ** argv)
{
  SoDB::init();
  SoInteraction::init();
  if (argc != 3 && argc != 4) {
    std::cerr << "Usage: " << argv[0] << " FILE IMAGE [SECONDS]" << std::endl;
    return 2;
  }
  SoInput in;
  if (!in.openFile(argv[1])) return 1;
  SoX3DScene * scene = SoX3DDB::readAll(&in);
  if (!scene) return 1;

  SoSeparator * root = new SoSeparator;
  root->ref();
  SoPerspectiveCamera * camera = scene->getCamera();
  root->addChild(camera);
  SoDirectionalLight * headlight = new SoDirectionalLight;
  root->addChild(headlight);
  root->addChild(scene);

  // Use our own time, so that this does not have to wait.
  SoSFTime * realtime = static_cast<SoSFTime *>(SoDB::getGlobalField("realTime"));
  SoDB::enableRealTimeSensor(FALSE);
  const SbTime start = SbTime::getTimeOfDay();
  const double seconds = argc == 4 ? atof(argv[3]) : 0.0;
  const int numsteps = int(std::ceil(seconds * 30.0));
  SoOffscreenRenderer renderer(SbViewportRegion(640, 480));
  renderer.getGLRenderAction()->setTransparencyType(SoGLRenderAction::SORTED_OBJECT_BLEND);
  for (int i = 0; i <= numsteps; i++) {
    realtime->setValue(start + SbTime(i / 30.0));
    SoDB::getSensorManager()->processTimerQueue();
    SoDB::getSensorManager()->processDelayQueue(TRUE);
  }

  (void) scene->getCamera(); // has the values of the bound viewpoint now
  setClipping(camera, scene, renderer.getViewportRegion());
  SbVec3f direction;
  camera->orientation.getValue().multVec(SbVec3f(0.0f, 0.0f, -1.0f), direction);
  headlight->direction = direction;
  const SoX3DNavigationInfo * info = scene->getBoundNavigationInfo();
  headlight->on = !info || info->headlight.getValue();

  bool ok = renderer.render(root) != FALSE;
  if (!ok) std::cerr << "Can not draw. Is there an OpenGL driver?" << std::endl;
  else {
    const std::string image = argv[2];
    const size_t dot = image.rfind('.');
    const std::string type = dot == std::string::npos ? "" : image.substr(dot + 1);
    ok = (renderer.isWriteSupported(type.c_str()) ? renderer.writeToFile(image.c_str(), type.c_str()) :
          renderer.writeToRGB(image.c_str())) != FALSE;
    if (!ok) std::cerr << "Can not write " << image << std::endl;
  }
  root->unref();
  return ok ? 0 : 1;
}
