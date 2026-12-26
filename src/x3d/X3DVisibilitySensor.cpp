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
  \class SoX3DVisibilitySensor SoX3DVisibilitySensor.h Inventor/X3Dnodes/SoX3DVisibilitySensor.h
  \brief The SoX3DVisibilitySensor class is the X3D VisibilitySensor node.

  \ingroup coin_X3Dnodes

  Sends events when a box comes into or goes out of view. Something in front of it
  makes no difference. See ISO/IEC 19775-1, 22.4.2, and SoX3DEnvironmentalSensorNode
  for when that is.
*/

/*!
  \var SoSFVec3f SoX3DVisibilitySensor::center
  The center of the box.
*/

#include <Inventor/X3Dnodes/SoX3DVisibilitySensor.h>

#include <Inventor/SbMatrix.h>
#include <Inventor/SbVec4f.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DViewP.h"

// Whether some of the box can be in view. The distances to the near and far planes
// are not used, as those often depend on what else there is in the scene.
static SbBool
is_visible(const SbMatrix & boxtoclip, const SbMatrix & boxtoeye, const SbVec3f & center, const SbVec3f & size)
{
  int outside[5] = { 0, 0, 0, 0, 0 };
  for (int i = 0; i < 8; i++) {
    const SbVec3f corner(center[0] + ((i & 1) ? 0.5f : -0.5f) * size[0], center[1] + ((i & 2) ? 0.5f : -0.5f) * size[1],
                         center[2] + ((i & 4) ? 0.5f : -0.5f) * size[2]);
    SbVec4f p;
    boxtoclip.multVecMatrix(SbVec4f(corner[0], corner[1], corner[2], 1.0f), p);
    SbVec3f eye;
    boxtoeye.multVecMatrix(corner, eye);
    if (p[0] < -p[3]) outside[0]++;
    if (p[0] > p[3]) outside[1]++;
    if (p[1] < -p[3]) outside[2]++;
    if (p[1] > p[3]) outside[3]++;
    if (eye[2] >= 0.0f) outside[4]++; // behind the viewer
  }
  for (int i = 0; i < 5; i++) {
    if (outside[i] == 8) return FALSE;
  }
  return TRUE;
}

SO_NODE_SOURCE(SoX3DVisibilitySensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DVisibilitySensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DVisibilitySensor);
}

/*!
  Constructor.
*/
SoX3DVisibilitySensor::SoX3DVisibilitySensor(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DVisibilitySensor);
  SO_X3D_ADD_FIELDS_VisibilitySensor();
}

/*!
  Destructor.
*/
SoX3DVisibilitySensor::~SoX3DVisibilitySensor()
{
}

// Doc in parent
void
SoX3DVisibilitySensor::update(const SoX3DView & view, const SbMatrix * instances, const int numinstances)
{
  SbBool visible = FALSE;
  const SbMatrix scenetoeye = view.cameratoscene.inverse();
  for (int i = 0; i < numinstances && !visible && this->enabled.getValue(); i++) {
    visible = is_visible(instances[i] * view.scenetoclip, instances[i] * scenetoeye, this->center.getValue(), this->size.getValue());
  }
  this->setActive(visible, view.time);
}

#endif // HAVE_X3D
