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
  \class SoX3DLinePickSensor SoX3DLinePickSensor.h Inventor/X3Dnodes/SoX3DLinePickSensor.h
  \brief The SoX3DLinePickSensor class is the X3D LinePickSensor node.

  \ingroup coin_X3Dnodes

  The geometry is a LineSet or IndexedLineSet, and it finds where its lines meet surfaces. The
  nearest place is that with the smallest distance to the start of its own line. If a line is on
  a flat surface, these are the places where it crosses the edges of that, or the start of the
  line if there are none. All fields with results have one value for each place.

  With an \a intersectionType of "BOUNDS", they are the places where lines enter and leave
  the bounding boxes, and there are no texture coordinates. See ISO/IEC 19775-1, 38.4.1.
*/

/*!
  \var SoMFVec3f SoX3DLinePickSensor::pickedNormal
  Event with the normal vectors at these places, in the coordinate system of the sensor.
*/

/*!
  \var SoMFVec3f SoX3DLinePickSensor::pickedPoint
  Event with the places, in the coordinate system of the sensor.
*/

/*!
  \var SoMFVec3f SoX3DLinePickSensor::pickedTextureCoordinate
  Event with their texture coordinates, which are those of the first texture. The third number
  is 0 for textures with two dimensions.
*/

#include <Inventor/X3Dnodes/SoX3DLinePickSensor.h>

#include <Inventor/X3Dnodes/SoX3DIndexedLineSet.h>
#include <Inventor/X3Dnodes/SoX3DLineSet.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DPickQueryP.h"

SO_NODE_SOURCE(SoX3DLinePickSensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DLinePickSensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DLinePickSensor);
}

/*!
  Constructor.
*/
SoX3DLinePickSensor::SoX3DLinePickSensor(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DLinePickSensor);
  SO_X3D_ADD_FIELDS_LinePickSensor();
}

/*!
  Destructor.
*/
SoX3DLinePickSensor::~SoX3DLinePickSensor()
{
}

// Doc in parent
SbBool
SoX3DLinePickSensor::pick(SoX3DPickQuery & query) const
{
  SoNode * geometry = this->pickingGeometry.getValue();
  if (!geometry->isOfType(SoX3DLineSet::getClassTypeId()) && !geometry->isOfType(SoX3DIndexedLineSet::getClassTypeId())) return FALSE;
  query.picker.pickLines(query.objects, geometry, query.matrix, query.bounds, query.hits);
  return TRUE;
}

// Doc in parent
void
SoX3DLinePickSensor::sendPicked(const SoX3DPickQuery & query)
{
  inherited::sendPicked(query);
  query.send(this->pickedNormal, &SoX3DPicker::Hit::normal);
  query.send(this->pickedPoint, &SoX3DPicker::Hit::point);
  query.send(this->pickedTextureCoordinate, &SoX3DPicker::Hit::texcoord);
}

// Doc in parent
void
SoX3DLinePickSensor::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  this->pickedNormal.setNum(0);
  this->pickedPoint.setNum(0);
  this->pickedTextureCoordinate.setNum(0);
}

#endif // HAVE_X3D
