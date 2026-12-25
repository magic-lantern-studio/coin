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
  \class SoX3DGeoCoordinate SoX3DGeoCoordinate.h Inventor/X3Dnodes/SoX3DGeoCoordinate.h
  \brief The SoX3DGeoCoordinate class is the X3D GeoCoordinate node.

  \ingroup coin_X3Dnodes

  Coordinates on the earth, for shapes which use an SoX3DCoordinate node. See ISO/IEC 19775-1, 25.3.1.

  They are converted to geocentric coordinates in meters: the origin is the center of the earth, z is to the
  north pole, and x is to the place with latitude and longitude 0. The shapes get them as single precision,
  relative to a place in the middle of them, which SoX3DShape adds as a translation. So nothing is lost
  if they are close to each other. Shaders, and texture coordinates which are made from the
  coordinates, use these relative values.

  The first string of \a geoSystem is "GD" for latitude, longitude and height, "UTM" for northing,
  easting and height, or "GC" for geocentric coordinates. The others are options, see 25.2.3. These differ
  from the standard:
  - Heights above the geoid ("WGS84") are used as heights above the ellipsoid, as Coin has no model of the
    geoid.
  - Angles are always in degrees, and lengths in meters. Units of a file are not used for them.
*/

/*!
  \var SoSFNode SoX3DGeoCoordinate::metadata
  Information about the node.
*/

/*!
  \var SoSFNode SoX3DGeoCoordinate::geoOrigin
  An SoX3DGeoOrigin node, or \c NULL. Deprecated, see SoX3DGeoOrigin.
*/

/*!
  \var SoMFString SoX3DGeoCoordinate::geoSystem
  The spatial reference frame of the coordinates.
*/

/*!
  \var SoMFVec3d SoX3DGeoCoordinate::point
  The coordinates.
*/

#include <Inventor/X3Dnodes/SoX3DGeoCoordinate.h>

#include <cmath>
#include <vector>

#include <Inventor/SbBox3d.h>
#include <Inventor/SbVec3f.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoPickAction.h>
#include <Inventor/elements/SoCoordinateElement.h>

#include "x3d/SoX3DGeoP.h"
#include "x3d/SoX3DMacrosP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DGeoCoordinateP {
public:
  SoX3DGeoCoordinateP(void) : offset(0.0, 0.0, 0.0), valid(FALSE) { }
  void update(const SoX3DGeoCoordinate * node);

  std::vector<SbVec3f> points;
  SbVec3d offset;
  SbBool valid;
#ifdef COIN_THREADSAFE
  SbMutex mutex;
#endif // COIN_THREADSAFE
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DGeoCoordinate);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGeoCoordinate::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DGeoCoordinate);
}

/*!
  Constructor.
*/
SoX3DGeoCoordinate::SoX3DGeoCoordinate(void)
{
  PRIVATE(this) = new SoX3DGeoCoordinateP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGeoCoordinate);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_GeoCoordinate();
}

/*!
  Destructor.
*/
SoX3DGeoCoordinate::~SoX3DGeoCoordinate()
{
  delete PRIVATE(this);
}

void
SoX3DGeoCoordinateP::update(const SoX3DGeoCoordinate * node)
{
#ifdef COIN_THREADSAFE
  this->mutex.lock();
#endif // COIN_THREADSAFE
  if (!this->valid) {
    this->valid = TRUE;
    const SoX3DGeo geo(node->geoSystem, node->geoOrigin);
    std::vector<SbVec3d> precise(size_t(node->point.getNum()));
    const SbVec3d * values = node->point.getValues(0);
    SbBox3d box;
    for (size_t i = 0; i < precise.size(); i++) {
      precise[i] = geo.toLocal(values[i]);
      box.extendBy(precise[i]);
    }
    this->offset.setValue(0.0, 0.0, 0.0);
    if (!precise.empty()) {
      const SbVec3d center = box.getCenter();
      // Single precision has all of these integers.
      if (center.length() > 10000.0) this->offset.setValue(float(std::rint(center[0])), float(std::rint(center[1])), float(std::rint(center[2])));
    }
    this->points.resize(precise.size());
    for (size_t i = 0; i < precise.size(); i++) this->points[i].setValue(precise[i] - this->offset);
  }
#ifdef COIN_THREADSAFE
  this->mutex.unlock();
#endif // COIN_THREADSAFE
}

/*!
  Returns the points in the coordinate system of the shape, relative to getOffset().
*/
const SbVec3f *
SoX3DGeoCoordinate::getPoints(void)
{
  PRIVATE(this)->update(this);
  return PRIVATE(this)->points.empty() ? NULL : &PRIVATE(this)->points[0];
}

/*!
  Returns what must be added to what getPoints() returns.
*/
const SbVec3d &
SoX3DGeoCoordinate::getOffset(void)
{
  PRIVATE(this)->update(this);
  return PRIVATE(this)->offset;
}

// Doc in parent
void
SoX3DGeoCoordinate::doAction(SoAction * action)
{
  SoCoordinateElement::set3(action->getState(), this,
                            this->point.getNum(), this->getPoints());
}

// Doc in parent
void
SoX3DGeoCoordinate::GLRender(SoGLRenderAction * action)
{
  SoX3DGeoCoordinate::doAction(action);
}

// Doc in parent
void
SoX3DGeoCoordinate::callback(SoCallbackAction * action)
{
  SoX3DGeoCoordinate::doAction(action);
}

// Doc in parent
void
SoX3DGeoCoordinate::getBoundingBox(SoGetBoundingBoxAction * action)
{
  SoX3DGeoCoordinate::doAction(action);
}

// Doc in parent
void
SoX3DGeoCoordinate::pick(SoPickAction * action)
{
  SoX3DGeoCoordinate::doAction(action);
}

// Doc in parent
void
SoX3DGeoCoordinate::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoX3DGeoCoordinate::doAction(action);
}

// Doc in parent
void
SoX3DGeoCoordinate::notify(SoNotList * list)
{
  PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
