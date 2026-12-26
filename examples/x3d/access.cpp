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

// Uses the Scene Access Interface (SAI) of X3D in C++: finds nodes by name, changes and
// watches fields, and adds nodes and routes to a scene.
//
// Usage: x3daccess

#include <iostream>

#include <Inventor/SbTime.h>
#include <Inventor/SoDB.h>
#include <Inventor/SoInteraction.h>
#include <Inventor/X3Dnodes/SoX3DBrowser.h>
#include <Inventor/X3Dnodes/SoX3DExecutionContext.h>
#include <Inventor/X3Dnodes/SoX3DFieldRef.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/fields/SoSFColor.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFVec3f.h>
#include <Inventor/sensors/SoFieldSensor.h>

static const char text[] =
  "#X3D V3.3 utf8\n"
  "PROFILE Immersive\n"
  "PROTO Ball [ inputOutput SFColor color 1 0 0 ] {\n"
  "  Shape { appearance Appearance { material Material { diffuseColor IS color } } geometry Sphere { } }\n"
  "}\n"
  "DEF PLACE Transform { children DEF BALL Ball { } }\n"
  "DEF PATH PositionInterpolator { key [ 0 1 ] keyValue [ 0 0 0, 10 0 0 ] }\n";

static void
placeChanged(void * closure, SoSensor *)
{
  const SbVec3f & place = static_cast<SoSFVec3f *>(closure)->getValue();
  std::cout << "The ball is at " << place[0] << " " << place[1] << " " << place[2] << std::endl;
}

int
main(void)
{
  SoDB::init();
  SoInteraction::init();

  SoX3DBrowser browser;
  std::cout << SoX3DBrowser::getName().getString() << " " << SoX3DBrowser::getVersion().getString() << std::endl;
  SoX3DScene * scene = SoX3DBrowser::createX3DFromString(text);
  if (!scene) return 1;
  browser.replaceWorld(scene);

  const SoX3DExecutionContext context = scene->getExecutionContext();
  SoNode * place = context.getNamedNode("PLACE");
  SoNode * ball = context.getNamedNode("BALL");
  SoNode * path = context.getNamedNode("PATH");

  // The instance of the prototype has the fields which the prototype declares.
  std::cout << "BALL is a " << context.getNodeTypeName(ball).getString() << " with these fields:" << std::endl;
  for (int i = 0; i < context.getNumFields(ball); i++) {
    const SoX3DFieldRef field = context.getField(ball, i);
    std::cout << "  " << field.getType().getString() << " " << field.getName().getString() << std::endl;
  }
  SoSFColor green;
  green.setValue(0.0f, 1.0f, 0.0f);
  if (!context.getField(ball, "color").setValue(green)) return 1;

  // Watch a field.
  SoField * translation = context.getField(place, "translation").getField();
  SoFieldSensor sensor(placeChanged, translation);
  sensor.setPriority(0); // immediately
  sensor.attach(translation);

  // A route is made as in a file. The event which is sent then goes through it.
  SbString problem;
  if (!context.addRoute(path, "value_changed", place, "set_translation", &problem).isValid()) {
    std::cerr << problem.getString() << std::endl;
    return 1;
  }
  SoSFFloat fraction;
  fraction.setValue(0.25f);
  context.getField(path, "set_fraction").setValue(fraction);
  fraction.setValue(0.5f);
  context.getField(path, "set_fraction").setValue(fraction);

  // Events between these two have the same time.
  browser.beginUpdate();
  SoSFVec3f value;
  value.setValue(1.0f, 2.0f, 3.0f);
  context.getField(place, "translation").setValue(value);
  value.setValue(2.0f, 2.0f, 2.0f);
  context.getField(place, "scale").setValue(value);
  browser.endUpdate();

  // Another ball from the same prototype.
  SoNode * second = context.createProto("Ball");
  if (!second) return 1;
  scene->addChild(second);
  context.updateNamedNode("SECOND", second);
  std::cout << "The scene has " << context.getNumRootNodes() << " root nodes and " << context.getNumRoutes() <<
    " route" << std::endl;
  return 0;
}
