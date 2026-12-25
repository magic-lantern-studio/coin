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
  \class SoX3DPointPickSensor SoX3DPointPickSensor.h Inventor/X3Dnodes/SoX3DPointPickSensor.h
  \brief The SoX3DPointPickSensor class is the X3D PointPickSensor node.

  \ingroup coin_X3Dnodes

  The geometry is a PointSet, and it finds which of its points are inside of other shapes, or
  on them. These should have closed surfaces. All fields with results have one value for each
  point and shape. The points have no order, so \a sortOrder is only for whether one or all of them
  are sent. See ISO/IEC 19775-1, 38.4.3.
*/

/*!
  \var SoMFVec3f SoX3DPointPickSensor::pickedPoint
  Event with the points, in the coordinate system of the sensor.
*/

#include <Inventor/X3Dnodes/SoX3DPointPickSensor.h>

#include <Inventor/X3Dnodes/SoX3DPointSet.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DPickQueryP.h"

SO_NODE_SOURCE(SoX3DPointPickSensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DPointPickSensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DPointPickSensor);
}

/*!
  Constructor.
*/
SoX3DPointPickSensor::SoX3DPointPickSensor(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DPointPickSensor);
  SO_X3D_ADD_FIELDS_PointPickSensor();
}

/*!
  Destructor.
*/
SoX3DPointPickSensor::~SoX3DPointPickSensor()
{
}

// Doc in parent
SbBool
SoX3DPointPickSensor::pick(SoX3DPickQuery & query) const
{
  SoNode * geometry = this->pickingGeometry.getValue();
  if (!geometry->isOfType(SoX3DPointSet::getClassTypeId())) return FALSE;
  query.picker.pickPoints(query.objects, geometry, query.matrix, query.bounds, query.hits);
  return TRUE;
}

// Doc in parent
void
SoX3DPointPickSensor::sendPicked(const SoX3DPickQuery & query)
{
  inherited::sendPicked(query);
  query.send(this->pickedPoint, &SoX3DPicker::Hit::point);
}

// Doc in parent
void
SoX3DPointPickSensor::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  this->pickedPoint.setNum(0);
}

#endif // HAVE_X3D
