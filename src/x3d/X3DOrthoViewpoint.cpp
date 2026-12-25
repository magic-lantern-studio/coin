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
