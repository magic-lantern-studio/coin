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
  \class SoX3DGeoViewpoint SoX3DGeoViewpoint.h Inventor/X3Dnodes/SoX3DGeoViewpoint.h
  \brief The SoX3DGeoViewpoint class is the X3D GeoViewpoint node.

  \ingroup coin_X3Dnodes

  A position on or above the earth to see the scene from. See ISO/IEC 19775-1, 25.3.11, SoX3DViewpoint
  and SoX3DGeoCoordinate.

  With the default \a orientation the view is to the north, with up as the vertical direction there. Without
  \a geoOrigin, SoX3DScene moves the origin of the scene near to this position while it is bound, see
  SoX3DScene::getGeoOrigin().

  Coin has no navigation, so \a speedFactor is only used by getSpeed() and
  SoX3DScene::getNavigationSpeed().
*/

/*!
  \var SoSFVec3d SoX3DGeoViewpoint::centerOfRotation
  What the camera moves around when the user examines the scene.
*/

/*!
  \var SoSFFloat SoX3DGeoViewpoint::fieldOfView
  The smaller one of the horizontal and vertical view angles, in radians.
*/

/*!
  \var SoSFNode SoX3DGeoViewpoint::geoOrigin
  An SoX3DGeoOrigin node, or \c NULL. Deprecated, see SoX3DGeoOrigin.
*/

/*!
  \var SoMFString SoX3DGeoViewpoint::geoSystem
  The spatial reference frame of the geographic coordinates. See SoX3DGeoCoordinate.
*/

/*!
  \var SoSFVec3d SoX3DGeoViewpoint::position
  The position.
*/

/*!
  \var SoSFFloat SoX3DGeoViewpoint::speedFactor
  A factor for the speed of the viewer.
*/

#include <Inventor/X3Dnodes/SoX3DGeoViewpoint.h>

#include <cmath>

#include <Inventor/SbMatrix.h>
#include <Inventor/X3Dnodes/SoX3DCamera.h>

#include "x3d/SoX3DGeoP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DGeoViewpoint);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGeoViewpoint::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DGeoViewpoint);
}

/*!
  Constructor.
*/
SoX3DGeoViewpoint::SoX3DGeoViewpoint(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGeoViewpoint);
  SO_X3D_ADD_FIELDS_GeoViewpoint();
}

/*!
  Destructor.
*/
SoX3DGeoViewpoint::~SoX3DGeoViewpoint()
{
}

// Doc in parent
void
SoX3DGeoViewpoint::setupCamera(SoCamera * camera, const SbMatrix & matrix) const
{
  const SoX3DGeo geo(this->geoSystem, this->geoOrigin);
  const SbDPMatrix placement = geo.getPlacement(this->position.getValue());
  SbVec3d center;
  placement.inverse().multVecMatrix(geo.toLocal(this->centerOfRotation.getValue()), center);
  this->placeCamera(camera, SoX3DGeo::toFloat(placement * SoX3DGeo::toDouble(matrix)), SbVec3f(0.0f, 0.0f, 0.0f), SbVec3f(center));
  if (camera->isOfType(SoX3DCamera::getClassTypeId())) static_cast<SoX3DCamera *>(camera)->orthographic = FALSE;
  if (camera->isOfType(SoPerspectiveCamera::getClassTypeId())) {
    static_cast<SoPerspectiveCamera *>(camera)->heightAngle =
      SbClamp(this->fieldOfView.getValue(), 0.001f, float(M_PI) - 0.001f);
  }
}

/*!
  Returns the position after a transformation with \a matrix.
*/
SbVec3d
SoX3DGeoViewpoint::getEye(const SbMatrix & matrix) const
{
  SbVec3d eye;
  SoX3DGeo::toDouble(matrix).multVecMatrix(SoX3DGeo(this->geoSystem, this->geoOrigin).toLocal(this->position.getValue()), eye);
  return eye;
}

/*!
  Returns the center of rotation after a transformation with \a matrix.
*/
SbVec3f
SoX3DGeoViewpoint::getCenter(const SbMatrix & matrix) const
{
  SbVec3d center;
  SoX3DGeo::toDouble(matrix).multVecMatrix(SoX3DGeo(this->geoSystem, this->geoOrigin).toLocal(this->centerOfRotation.getValue()), center);
  return SbVec3f(center);
}

/*!
  Returns the speed in meters per second for a \a viewer: a tenth of the height above the ellipsoid, times
  \a speedFactor. The \a matrix is the one of the coordinate system of this node.
*/
float
SoX3DGeoViewpoint::getSpeed(const SbVec3f & viewer, const SbMatrix & matrix) const
{
  SbVec3d local;
  SoX3DGeo::toDouble(matrix).inverse().multVecMatrix(SbVec3d(viewer[0], viewer[1], viewer[2]), local);
  const double elevation = SoX3DGeo(this->geoSystem, this->geoOrigin).getElevation(local);
  return float(std::fabs(elevation) / 10.0) * this->speedFactor.getValue();
}

#endif // HAVE_X3D
