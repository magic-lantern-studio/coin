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
