/**************************************************************************\
 * Copyright (c) Kongsberg Oil & Gas Technologies AS
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *
 * Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the following disclaimer.
 *
 * Redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the distribution.
 *
 * Neither the name of the copyright holder nor the names of its
 * contributors may be used to endorse or promote products derived from
 * this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
\**************************************************************************/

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
#include <Inventor/nodes/SoPerspectiveCamera.h>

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
  SbVec3f eye, center, translation, scale;
  SbRotation rotation, scaleorientation;
  matrix.multVecMatrix(this->position.getValue(), eye);
  matrix.multVecMatrix(this->centerOfRotation.getValue(), center);
  matrix.getTransform(translation, rotation, scale, scaleorientation);

  camera->position = eye;
  camera->orientation = this->orientation.getValue() * rotation;
  const float distance = (center - eye).length();
  camera->focalDistance = distance > 0.0f ? distance : 1.0f;
  if (camera->isOfType(SoPerspectiveCamera::getClassTypeId())) {
    // With the default viewportMapping, the camera uses this for the smaller
    // one of the angles.
    static_cast<SoPerspectiveCamera *>(camera)->heightAngle =
      SbClamp(this->fieldOfView.getValue(), 0.001f, float(M_PI) - 0.001f);
  }
}

#endif // HAVE_X3D
