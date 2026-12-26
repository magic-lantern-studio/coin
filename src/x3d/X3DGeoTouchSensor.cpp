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
  \class SoX3DGeoTouchSensor SoX3DGeoTouchSensor.h Inventor/X3Dnodes/SoX3DGeoTouchSensor.h
  \brief The SoX3DGeoTouchSensor class is the X3D GeoTouchSensor node.

  \ingroup coin_X3Dnodes

  Detects when the user points at and clicks on geometry, and where that is on the earth. See ISO/IEC 19775-1,
  25.3.9, SoX3DTouchSensor, and SoX3DGeoCoordinate for the coordinates.
*/

/*!
  \var SoSFNode SoX3DGeoTouchSensor::geoOrigin
  An SoX3DGeoOrigin node, or \c NULL. Deprecated, see SoX3DGeoOrigin.
*/

/*!
  \var SoMFString SoX3DGeoTouchSensor::geoSystem
  The spatial reference frame of the geographic coordinates. See SoX3DGeoCoordinate.
*/

/*!
  \var SoSFVec3d SoX3DGeoTouchSensor::hitGeoCoord_changed
  Event with the geographic coordinates of the point where the pointer is.
*/

/*!
  \var SoSFVec3f SoX3DGeoTouchSensor::hitNormal_changed
  Event with the normal where the pointer is.
*/

/*!
  \var SoSFVec3f SoX3DGeoTouchSensor::hitPoint_changed
  Event with the point in X3D coordinates. Without \a geoOrigin, those are too large for single precision,
  and the error is up to half a meter.
*/

/*!
  \var SoSFVec2f SoX3DGeoTouchSensor::hitTexCoord_changed
  Event with the texture coordinates where the pointer is.
*/

/*!
  \var SoSFTime SoX3DGeoTouchSensor::touchTime
  Event for when the button is pressed and released over the geometry.
*/

#include <Inventor/X3Dnodes/SoX3DGeoTouchSensor.h>

#include <Inventor/SbMatrix.h>
#include <Inventor/SoPickedPoint.h>

#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DGeoP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DGeoTouchSensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGeoTouchSensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DGeoTouchSensor);
}

/*!
  Constructor.
*/
SoX3DGeoTouchSensor::SoX3DGeoTouchSensor(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGeoTouchSensor);
  SO_X3D_ADD_FIELDS_X3DTouchSensorNode();
  SO_X3D_ADD_FIELDS_GeoTouchSensor();
}

/*!
  Destructor.
*/
SoX3DGeoTouchSensor::~SoX3DGeoTouchSensor()
{
}

// Doc in parent
void
SoX3DGeoTouchSensor::deactivate()
{
  inherited::deactivate();
  if (this->isOver.getValue() && this->enabled.getValue()) this->touchTime = SoX3DEvents::getTime();
}

// Doc in parent
void
SoX3DGeoTouchSensor::point(const SoPickedPoint * picked, const SbMatrix & localtoworld)
{
  SbVec3f point, normal;
  SbVec3d local;
  const SbVec3f & world = picked->getPoint();
  SoX3DGeo::toDouble(localtoworld).inverse().multVecMatrix(SbVec3d(world[0], world[1], world[2]), local);
  point.setValue(local);
  localtoworld.transpose().multDirMatrix(picked->getNormal(), normal);
  (void) normal.normalize();
  const SbVec4f texcoord = picked->getTextureCoords();
  const float w = texcoord[3] == 0.0f ? 1.0f : texcoord[3];
  this->hitGeoCoord_changed = SoX3DGeo(this->geoSystem, this->geoOrigin).fromLocal(local);
  this->hitPoint_changed = point;
  this->hitNormal_changed = normal;
  this->hitTexCoord_changed.setValue(texcoord[0] / w, texcoord[1] / w);
}

#endif // HAVE_X3D
