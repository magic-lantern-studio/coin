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
