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
