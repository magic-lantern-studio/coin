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
  \class SoX3DVolumePickSensor SoX3DVolumePickSensor.h Inventor/X3Dnodes/SoX3DVolumePickSensor.h
  \brief The SoX3DVolumePickSensor class is the X3D VolumePickSensor node.

  \ingroup coin_X3Dnodes

  The volume is the convex hull of the geometry, which can be of any type. It finds the shapes with
  a vertex in the volume. The nearest shape is that with the smallest distance between the centers of
  the bounding boxes. See ISO/IEC 19775-1, 38.4.5.
*/

#include <Inventor/X3Dnodes/SoX3DVolumePickSensor.h>

#include <Inventor/X3Dnodes/SoX3DGeometryNode.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DPickQueryP.h"

SO_NODE_SOURCE(SoX3DVolumePickSensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DVolumePickSensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DVolumePickSensor);
}

/*!
  Constructor.
*/
SoX3DVolumePickSensor::SoX3DVolumePickSensor(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DVolumePickSensor);
  SO_X3D_ADD_FIELDS_VolumePickSensor();
}

/*!
  Destructor.
*/
SoX3DVolumePickSensor::~SoX3DVolumePickSensor()
{
}

// Doc in parent
SbBool
SoX3DVolumePickSensor::pick(SoX3DPickQuery & query) const
{
  SoNode * geometry = this->pickingGeometry.getValue();
  if (!geometry->isOfType(SoX3DGeometryNode::getClassTypeId())) return FALSE;
  query.picker.pickVolume(query.objects, geometry, query.matrix, query.bounds, query.hits);
  return TRUE;
}

#endif // HAVE_X3D
