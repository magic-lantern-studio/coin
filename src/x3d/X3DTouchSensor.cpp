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
