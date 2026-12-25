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
  \class SoX3DPrimitivePickSensor SoX3DPrimitivePickSensor.h Inventor/X3Dnodes/SoX3DPrimitivePickSensor.h
  \brief The SoX3DPrimitivePickSensor class is the X3D PrimitivePickSensor node.

  \ingroup coin_X3Dnodes

  The geometry is a Box, Cone, Cylinder or Sphere, which is always closed and solid here. It finds
  the shapes which touch it or are in it, and closed shapes which it is in. The nearest shape
  is that with the smallest distance to the center, or for a Cone to its top. See ISO/IEC
  19775-1, 38.4.4.
*/

#include <Inventor/X3Dnodes/SoX3DPrimitivePickSensor.h>

#include <memory>

#include <Inventor/X3Dnodes/SoX3DBox.h>
#include <Inventor/X3Dnodes/SoX3DCone.h>
#include <Inventor/X3Dnodes/SoX3DCylinder.h>
#include <Inventor/X3Dnodes/SoX3DSphere.h>

#include "x3d/SoX3DConvexP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DPickQueryP.h"

SO_NODE_SOURCE(SoX3DPrimitivePickSensor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DPrimitivePickSensor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DPrimitivePickSensor);
}

/*!
  Constructor.
*/
SoX3DPrimitivePickSensor::SoX3DPrimitivePickSensor(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DPrimitivePickSensor);
  SO_X3D_ADD_FIELDS_PrimitivePickSensor();
}

/*!
  Destructor.
*/
SoX3DPrimitivePickSensor::~SoX3DPrimitivePickSensor()
{
}

// Doc in parent
SbBool
SoX3DPrimitivePickSensor::pick(SoX3DPickQuery & query) const
{
  const SoNode * geometry = this->pickingGeometry.getValue();
  SbVec3f size, center(0.0f, 0.0f, 0.0f);
  std::unique_ptr<SoX3DConvex> convex;
  SbVec3d corners[8];
  if (geometry->isOfType(SoX3DBox::getClassTypeId())) {
    size = static_cast<const SoX3DBox *>(geometry)->size.getValue();
    for (int i = 0; i < 8; i++) corners[i].setValue((i & 1 ? 0.5 : -0.5) * size[0], (i & 2 ? 0.5 : -0.5) * size[1], (i & 4 ? 0.5 : -0.5) * size[2]);
    convex.reset(new SoX3DConvexPoints(corners, 8));
  }
  else if (geometry->isOfType(SoX3DSphere::getClassTypeId())) {
    const float radius = static_cast<const SoX3DSphere *>(geometry)->radius.getValue();
    size.setValue(radius * 2.0f, radius * 2.0f, radius * 2.0f);
    convex.reset(new SoX3DConvexSphere(radius));
  }
  else if (geometry->isOfType(SoX3DCylinder::getClassTypeId())) {
    const SoX3DCylinder * cylinder = static_cast<const SoX3DCylinder *>(geometry);
    const float radius = cylinder->radius.getValue(), height = cylinder->height.getValue();
    size.setValue(radius * 2.0f, height, radius * 2.0f);
    convex.reset(new SoX3DConvexCylinder(radius, height));
  }
  else if (geometry->isOfType(SoX3DCone::getClassTypeId())) {
    const SoX3DCone * cone = static_cast<const SoX3DCone *>(geometry);
    const float radius = cone->bottomRadius.getValue(), height = cone->height.getValue();
    size.setValue(radius * 2.0f, height, radius * 2.0f);
    center.setValue(0.0f, height / 2.0f, 0.0f);
    convex.reset(new SoX3DConvexCone(radius, height));
  }
  else return FALSE;
  if (!(size[0] >= 0.0f && size[1] >= 0.0f && size[2] >= 0.0f)) return TRUE;
  query.picker.pickConvex(query.objects, *convex, SbBox3f(-size / 2.0f, size / 2.0f), center, query.matrix, query.bounds, query.hits);
  return TRUE;
}

#endif // HAVE_X3D
