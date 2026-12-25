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
  \class SoX3DCamera SoX3DCamera.h Inventor/X3Dnodes/SoX3DCamera.h
  \brief The SoX3DCamera class is the camera for X3D viewpoints.

  \ingroup coin_X3Dnodes

  This is the camera SoX3DScene::getCamera() returns. It usually works as its base class. For
  an SoX3DOrthoViewpoint it has a parallel projection, which SoOrthographicCamera only has
  for views with the position in their center. As the same node is used for both, it does
  not have to be replaced in the scene graph when another viewpoint is bound.

  Moving the camera towards the scene does not make that larger in an orthographic view.
  Use scaleHeight() for this.
*/

/*!
  \var SoSFBool SoX3DCamera::orthographic
  Whether the projection is parallel. The \a extent field is used instead of the
  \a heightAngle field then.
*/

/*!
  \var SoSFVec4f SoX3DCamera::extent
  The smallest and largest x and y coordinates which must be visible, relative to the
  position: min x, min y, max x, max y.
*/

#include <Inventor/X3Dnodes/SoX3DCamera.h>

#include <Inventor/SbSphere.h>
#include <Inventor/SbViewVolume.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DCamera);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DCamera::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DCamera);
}

/*!
  Constructor.
*/
SoX3DCamera::SoX3DCamera(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DCamera);
  SO_NODE_ADD_FIELD(orthographic, (FALSE));
  SO_NODE_ADD_FIELD(extent, (SbVec4f(-1.0f, -1.0f, 1.0f, 1.0f)));
}

/*!
  Destructor.
*/
SoX3DCamera::~SoX3DCamera()
{
}

// Doc in parent
void
SoX3DCamera::scaleHeight(float scalefactor)
{
  if (!this->orthographic.getValue()) {
    inherited::scaleHeight(scalefactor);
    return;
  }
  const SbVec4f e = this->extent.getValue();
  const float x = (e[0] + e[2]) * 0.5f, y = (e[1] + e[3]) * 0.5f;
  const float width = (e[2] - e[0]) * 0.5f * scalefactor, height = (e[3] - e[1]) * 0.5f * scalefactor;
  this->extent.setValue(SbVec4f(x - width, y - height, x + width, y + height));
}

// Doc in parent
SbViewVolume
SoX3DCamera::getViewVolume(float useaspectratio) const
{
  if (!this->orthographic.getValue()) return inherited::getViewVolume(useaspectratio);

  const float aspect = useaspectratio > 0.0f ? useaspectratio : this->aspectRatio.getValue();
  const SbVec4f e = this->extent.getValue();
  const float x = (e[0] + e[2]) * 0.5f, y = (e[1] + e[3]) * 0.5f;
  float width = (e[2] - e[0]) * 0.5f, height = (e[3] - e[1]) * 0.5f;
  if (!(width > 0.0f) || !(height > 0.0f)) width = height = 1.0f;
  // All of the extent is visible, and more in one direction.
  if (width < height * aspect) width = height * aspect;
  else height = width / aspect;
  if (useaspectratio > 0.0f && aspect < 1.0f && this->viewportMapping.getValue() == ADJUST_CAMERA) {
    // SoCamera makes it larger again.
    width *= aspect;
    height *= aspect;
  }

  SbViewVolume volume;
  volume.ortho(x - width, x + width, y - height, y + height, this->nearDistance.getValue(), this->farDistance.getValue());
  volume.rotateCamera(this->orientation.getValue());
  volume.translateCamera(this->position.getValue());
  return volume;
}

// Doc in parent
void
SoX3DCamera::viewBoundingBox(const SbBox3f & box, float aspect, float slack)
{
  inherited::viewBoundingBox(box, aspect, slack);
  if (!this->orthographic.getValue() || box.isEmpty()) return;
  SbSphere sphere;
  sphere.circumscribe(box);
  const float radius = sphere.getRadius() > 0.0f ? sphere.getRadius() : 1.0f;
  this->extent.setValue(SbVec4f(-radius, -radius, radius, radius));
}

#endif // HAVE_X3D
