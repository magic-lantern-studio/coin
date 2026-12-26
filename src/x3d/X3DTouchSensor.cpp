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
  \class SoX3DTouchSensor SoX3DTouchSensor.h Inventor/X3Dnodes/SoX3DTouchSensor.h
  \brief The SoX3DTouchSensor class is the X3D TouchSensor node.

  \ingroup coin_X3Dnodes

  Detects when the user points at and clicks on geometry. See ISO/IEC 19775-1,
  20.4.4, and SoX3DPointingDeviceSensorNode for which geometry it is for.
*/

/*!
  \var SoSFVec3f SoX3DTouchSensor::hitNormal_changed
  Event with the normal where the pointer is.
*/

/*!
  \var SoSFVec3f SoX3DTouchSensor::hitPoint_changed
  Event with the point of the geometry where the pointer is.
*/

/*!
  \var SoSFVec2f SoX3DTouchSensor::hitTexCoord_changed
  Event with the texture coordinates where the pointer is.
*/

/*!
  \var SoSFTime SoX3DTouchSensor::touchTime
  Event for when the button is pressed and released over the geometry.
*/

#include <Inventor/X3Dnodes/SoX3DTouchSensor.h>

#include <Inventor/SbMatrix.h>
#include <Inventor/SoPickedPoint.h>

#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DTouchSensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTouchSensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTouchSensor);
}

/*!
  Constructor.
*/
SoX3DTouchSensor::SoX3DTouchSensor(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTouchSensor);
  SO_X3D_ADD_FIELDS_X3DTouchSensorNode();
  SO_X3D_ADD_FIELDS_TouchSensor();
}

/*!
  Destructor.
*/
SoX3DTouchSensor::~SoX3DTouchSensor()
{
}

// Doc in parent
void
SoX3DTouchSensor::deactivate()
{
  inherited::deactivate();
  if (this->isOver.getValue() && this->enabled.getValue()) this->touchTime = SoX3DEvents::getTime();
}

// Doc in parent
void
SoX3DTouchSensor::point(const SoPickedPoint * picked, const SbMatrix & localtoworld)
{
  SbVec3f point, normal;
  localtoworld.inverse().multVecMatrix(picked->getPoint(), point);
  localtoworld.transpose().multDirMatrix(picked->getNormal(), normal);
  (void) normal.normalize();
  const SbVec4f texcoord = picked->getTextureCoords();
  const float w = texcoord[3] == 0.0f ? 1.0f : texcoord[3];
  this->hitPoint_changed = point;
  this->hitNormal_changed = normal;
  this->hitTexCoord_changed.setValue(texcoord[0] / w, texcoord[1] / w);
}

#endif // HAVE_X3D
