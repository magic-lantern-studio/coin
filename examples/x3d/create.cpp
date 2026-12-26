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

// Makes an X3D scene in C++, and writes it in the three encodings of X3D.
//
// Usage: x3dcreate [directory]

#include <iostream>
#include <string>

#include <Inventor/SoDB.h>
#include <Inventor/SoInteraction.h>
#include <Inventor/SoOutput.h>
#include <Inventor/X3Dnodes/SoX3DExecutionContext.h>
#include <Inventor/X3Dnodes/SoX3DNodes.h>
#include <Inventor/X3Dnodes/SoX3DWriteAction.h>

static SoX3DShape *
makeShape(SoNode * geometry, const SbColor & color)
{
  SoX3DMaterial * material = new SoX3DMaterial;
  material->diffuseColor = color;
  SoX3DAppearance * appearance = new SoX3DAppearance;
  appearance->material = material;
  SoX3DShape * shape = new SoX3DShape;
  shape->appearance = appearance;
  shape->geometry = geometry;
  return shape;
}

static bool
write(SoX3DScene * scene, const std::string & filename, const SoX3DWriteAction::Encoding encoding)
{
  SoOutput out;
  if (!out.openFile(filename.c_str())) {
    std::cerr << "Can not write " << filename << std::endl;
    return false;
  }
  SoX3DWriteAction action(&out);
  action.setEncoding(encoding);
  action.apply(scene);
  out.closeFile();
  std::cout << "Wrote " << filename << std::endl;
  return true;
}

int
main(int argc, char ** argv)
{
  SoDB::init();
  SoInteraction::init();
  const std::string directory = argc > 1 ? argv[1] : ".";

  SoX3DScene * scene = new SoX3DScene;
  scene->ref();
  scene->setVersion("3.3");
  scene->setProfile("Immersive");
  scene->addMeta("title", "Made with Coin");

  SoX3DViewpoint * viewpoint = new SoX3DViewpoint;
  viewpoint->description = "Front";
  viewpoint->position.setValue(0.0f, 1.0f, 8.0f);
  scene->addChild(viewpoint);

  // A box which turns, with a ball beside it.
  SoX3DTransform * turning = new SoX3DTransform;
  turning->addChild(makeShape(new SoX3DBox, SbColor(0.8f, 0.2f, 0.1f)));
  scene->addChild(turning);

  SoX3DTransform * beside = new SoX3DTransform;
  beside->translation.setValue(3.0f, 0.0f, 0.0f);
  beside->addChild(makeShape(new SoX3DSphere, SbColor(0.1f, 0.4f, 0.8f)));
  scene->addChild(beside);

  SoX3DTimeSensor * timer = new SoX3DTimeSensor;
  timer->cycleInterval = SbTime(4.0);
  timer->loop = TRUE;
  scene->addChild(timer);

  const float keys[] = { 0.0f, 0.5f, 1.0f };
  const SbVec3f axis(0.0f, 1.0f, 0.0f);
  const SbRotation rotations[] = { SbRotation(axis, 0.0f), SbRotation(axis, 3.14159f), SbRotation(axis, 6.28318f) };
  SoX3DOrientationInterpolator * interpolator = new SoX3DOrientationInterpolator;
  interpolator->key.setValues(0, 3, keys);
  interpolator->keyValue.setValues(0, 3, rotations);
  scene->addChild(interpolator);

  // Names are written as DEF, and are needed by routes in a file.
  scene->setNamedNode("TURNING", turning);
  scene->setNamedNode("TIMER", timer);
  scene->setNamedNode("TURN", interpolator);

  const SoX3DExecutionContext context = scene->getExecutionContext();
  SbString problem;
  if (!context.addRoute(timer, "fraction_changed", interpolator, "set_fraction", &problem).isValid() ||
      !context.addRoute(interpolator, "value_changed", turning, "set_rotation", &problem).isValid()) {
    std::cerr << "No route: " << problem.getString() << std::endl;
    return 1;
  }

  const bool ok =
    write(scene, directory + "/created.x3dv", SoX3DWriteAction::CLASSIC) &&
    write(scene, directory + "/created.x3d", SoX3DWriteAction::XML) &&
    write(scene, directory + "/created.x3db", SoX3DWriteAction::BINARY);
  scene->unref();
  return ok ? 0 : 1;
}
