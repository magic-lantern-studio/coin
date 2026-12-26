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

// Converts Open Inventor, VRML97 and X3D files to X3D.
//
// Usage: x3dconvert INPUT OUTPUT
//
// The end of the name of the output file sets the encoding: .x3dv, .x3d or .x3db.

#include <iostream>
#include <string>

#include <Inventor/SoDB.h>
#include <Inventor/SoInput.h>
#include <Inventor/SoInteraction.h>
#include <Inventor/SoOutput.h>
#include <Inventor/X3Dnodes/SoToX3DAction.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/X3Dnodes/SoX3DWriteAction.h>
#include <Inventor/nodes/SoSeparator.h>

static bool
endsWith(const std::string & text, const std::string & end)
{
  return text.length() >= end.length() && text.compare(text.length() - end.length(), end.length(), end) == 0;
}

int
main(int argc, char ** argv)
{
  SoDB::init();
  SoInteraction::init();
  if (argc != 3) {
    std::cerr << "Usage: " << argv[0] << " INPUT OUTPUT" << std::endl;
    return 2;
  }
  const std::string output = argv[2];
  SoX3DWriteAction::Encoding encoding;
  if (endsWith(output, ".x3dv")) encoding = SoX3DWriteAction::CLASSIC;
  else if (endsWith(output, ".x3d")) encoding = SoX3DWriteAction::XML;
  else if (endsWith(output, ".x3db")) encoding = SoX3DWriteAction::BINARY;
  else {
    std::cerr << "The name of the output must end with .x3dv, .x3d or .x3db" << std::endl;
    return 2;
  }

  SoInput in;
  if (!in.openFile(argv[1])) return 1;
  SoSeparator * root = SoDB::readAll(&in); // reads all formats which Coin knows
  if (!root) return 1;
  root->ref();

  // An X3D file is already an X3D scene. It is written with its prototypes and other statements.
  SoToX3DAction convert;
  SoX3DScene * scene;
  if (root->isOfType(SoX3DScene::getClassTypeId())) scene = static_cast<SoX3DScene *>(root);
  else {
    convert.apply(root);
    scene = convert.getX3DSceneGraph(); // belongs to the action
  }

  SoOutput out;
  if (!scene || !out.openFile(output.c_str())) {
    std::cerr << "Can not write " << output << std::endl;
    root->unref();
    return 1;
  }
  SoX3DWriteAction action(&out);
  action.setEncoding(encoding);
  action.apply(scene);
  out.closeFile();
  root->unref();
  return 0;
}
