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

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif // HAVE_CONFIG_H

#ifdef HAVE_X3D

/*!
  \class SoX3DOrthoViewpoint SoX3DOrthoViewpoint.h Inventor/X3Dnodes/SoX3DOrthoViewpoint.h
  \brief The SoX3DOrthoViewpoint class is the X3D OrthoViewpoint node.

  \ingroup coin_X3Dnodes

  A viewpoint with a parallel projection. It needs an SoX3DCamera, which is what
  SoX3DScene::getCamera() returns. See ISO/IEC 19775-1, 23.4.5.
*/

/*!
  \var SoSFVec3f SoX3DOrthoViewpoint::centerOfRotation
  The point the viewer looks at, or moves around.
*/

/*!
  \var SoMFFloat SoX3DOrthoViewpoint::fieldOfView
  What must be visible, relative to the position: min x, min y, max x, max y.
*/

/*!
  \var SoSFVec3f SoX3DOrthoViewpoint::position
  The position of the viewer.
*/

#include <Inventor/X3Dnodes/SoX3DOrthoViewpoint.h>

#include <cmath>

#include <Inventor/SbMatrix.h>
#include <Inventor/X3Dnodes/SoX3DCamera.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DOrthoViewpoint);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DOrthoViewpoint::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DOrthoViewpoint);
}

/*!
  Constructor.
*/
SoX3DOrthoViewpoint::SoX3DOrthoViewpoint(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DOrthoViewpoint);
  SO_X3D_ADD_FIELDS_OrthoViewpoint();
}

/*!
  Destructor.
*/
SoX3DOrthoViewpoint::~SoX3DOrthoViewpoint()
{
}

// Doc in parent
void
SoX3DOrthoViewpoint::setupCamera(SoCamera * camera, const SbMatrix & matrix) const
{
  this->placeCamera(camera, matrix, this->position.getValue(), this->centerOfRotation.getValue());
  if (!camera->isOfType(SoX3DCamera::getClassTypeId())) return;

  SbVec3f translation, scale;
  SbRotation rotation, scaleorientation;
  matrix.getTransform(translation, rotation, scale, scaleorientation);
  SbVec4f extent(-1.0f, -1.0f, 1.0f, 1.0f);
  if (this->fieldOfView.getNum() >= 4) {
    const float * v = this->fieldOfView.getValues(0);
    if (v[0] < v[2] && v[1] < v[3]) extent.setValue(v);
  }
  SoX3DCamera * target = static_cast<SoX3DCamera *>(camera);
  target->orthographic = TRUE;
  target->extent = extent * std::fabs(scale[0]);
}

#endif // HAVE_X3D
