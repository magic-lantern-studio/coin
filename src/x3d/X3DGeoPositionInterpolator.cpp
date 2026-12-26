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
