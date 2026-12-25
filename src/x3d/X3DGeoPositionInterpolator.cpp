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
  \class SoX3DGeoPositionInterpolator SoX3DGeoPositionInterpolator.h Inventor/X3Dnodes/SoX3DGeoPositionInterpolator.h
  \brief The SoX3DGeoPositionInterpolator class is the X3D GeoPositionInterpolator node.

  \ingroup coin_X3Dnodes

  It interpolates linearly between geographic coordinates. See ISO/IEC 19775-1, 25.3.7.

  This is done with the values themselves, so the way with latitudes and longitudes is not the shortest one. See
  SoX3DGeoCoordinate for the coordinates.
*/

/*!
  \var SoSFNode SoX3DGeoPositionInterpolator::geoOrigin
  An SoX3DGeoOrigin node, or \c NULL. Deprecated, see SoX3DGeoOrigin.
*/

/*!
  \var SoMFString SoX3DGeoPositionInterpolator::geoSystem
  The spatial reference frame of the geographic coordinates. See SoX3DGeoCoordinate.
*/

/*!
  \var SoSFVec3d SoX3DGeoPositionInterpolator::geovalue_changed
  Event sent with the geographic coordinates.
*/

/*!
  \var SoMFVec3d SoX3DGeoPositionInterpolator::keyValue
  The geographic coordinates for each key.
*/

/*!
  \var SoSFVec3f SoX3DGeoPositionInterpolator::value_changed
  Event sent with the position in X3D coordinates. Without \a geoOrigin, those are too large for single
  precision, and the error is up to half a meter.
*/

#include <Inventor/X3Dnodes/SoX3DGeoPositionInterpolator.h>

#include "x3d/SoX3DGeoP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DGeoPositionInterpolator);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGeoPositionInterpolator::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DGeoPositionInterpolator);
}

/*!
  Constructor.
*/
SoX3DGeoPositionInterpolator::SoX3DGeoPositionInterpolator(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGeoPositionInterpolator);
  SO_X3D_ADD_FIELDS_GeoPositionInterpolator();
}

/*!
  Destructor.
*/
SoX3DGeoPositionInterpolator::~SoX3DGeoPositionInterpolator()
{
}

// Doc in parent
void
SoX3DGeoPositionInterpolator::interpolate(const float fraction)
{
  float weight;
  const int i = this->findInterval(fraction, this->keyValue.getNum(), weight);
  if (i < 0) return;

  const SbVec3d * values = this->keyValue.getValues(0);
  const SbVec3d value = weight == 0.0f ? values[i] : values[i] + (values[i + 1] - values[i]) * double(weight);
  this->geovalue_changed = value;
  this->value_changed = SbVec3f(SoX3DGeo(this->geoSystem, this->geoOrigin).toLocal(value));
}

#endif // HAVE_X3D
