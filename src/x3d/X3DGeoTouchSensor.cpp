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
