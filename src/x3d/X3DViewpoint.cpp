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
  \class SoX3DViewpoint SoX3DViewpoint.h Inventor/X3Dnodes/SoX3DViewpoint.h
  \brief The SoX3DViewpoint class is the X3D Viewpoint node.

  \ingroup coin_X3Dnodes

  A position to see the scene from, with perspective. It is not a camera, but
  setupCamera() sets up a camera from it. See ISO/IEC 19775-1, 23.4.6.
*/

/*!
  \var SoSFVec3f SoX3DViewpoint::centerOfRotation
  What the camera moves around when the user examines the scene.
*/

/*!
  \var SoSFFloat SoX3DViewpoint::fieldOfView
  The smaller one of the horizontal and vertical view angles, in radians.
*/

/*!
  \var SoSFVec3f SoX3DViewpoint::position
  The position.
*/

#include <Inventor/X3Dnodes/SoX3DViewpoint.h>

#include <cmath>

#include <Inventor/SbMatrix.h>
#include <Inventor/X3Dnodes/SoX3DCamera.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DViewpoint);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DViewpoint::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DViewpoint);
}

/*!
  Constructor.
*/
SoX3DViewpoint::SoX3DViewpoint(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DViewpoint);
  SO_X3D_ADD_FIELDS_Viewpoint();
}

/*!
  Destructor.
*/
SoX3DViewpoint::~SoX3DViewpoint()
{
}

// Doc in parent
void
SoX3DViewpoint::setupCamera(SoCamera * camera, const SbMatrix & matrix) const
{
  this->placeCamera(camera, matrix, this->position.getValue(), this->centerOfRotation.getValue());
  if (camera->isOfType(SoX3DCamera::getClassTypeId())) static_cast<SoX3DCamera *>(camera)->orthographic = FALSE;
  if (camera->isOfType(SoPerspectiveCamera::getClassTypeId())) {
    // With the default viewportMapping, the camera uses this for the smaller
    // one of the angles.
    static_cast<SoPerspectiveCamera *>(camera)->heightAngle =
      SbClamp(this->fieldOfView.getValue(), 0.001f, float(M_PI) - 0.001f);
  }
}

#endif // HAVE_X3D
