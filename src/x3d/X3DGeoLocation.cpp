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
  \class SoX3DGeoLocation SoX3DGeoLocation.h Inventor/X3Dnodes/SoX3DGeoLocation.h
  \brief The SoX3DGeoLocation class is the X3D GeoLocation node.

  \ingroup coin_X3Dnodes

  A group which is placed on the earth. See ISO/IEC 19775-1, 25.3.3.

  The coordinate system of the children has its origin there, with x to the east, y up and z to the south, in
  meters. The place is an absolute one, so this node should not be in a group which moves it.

  See SoX3DGeoCoordinate for the coordinates.
*/

/*!
  \var SoSFVec3d SoX3DGeoLocation::geoCoords
  The place.
*/

/*!
  \var SoSFNode SoX3DGeoLocation::geoOrigin
  An SoX3DGeoOrigin node, or \c NULL. Deprecated, see SoX3DGeoOrigin.
*/

/*!
  \var SoMFString SoX3DGeoLocation::geoSystem
  The spatial reference frame of the geographic coordinates. See SoX3DGeoCoordinate.
*/

#include <Inventor/X3Dnodes/SoX3DGeoLocation.h>

#include <Inventor/SbDPMatrix.h>
#include <Inventor/SbMatrix.h>
#include <Inventor/actions/SoGetMatrixAction.h>

#include "coindefs.h"
#include "x3d/SoX3DGeoP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DGeoLocation);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGeoLocation::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DGeoLocation);
}

/*!
  Constructor.
*/
SoX3DGeoLocation::SoX3DGeoLocation(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGeoLocation);
  SO_X3D_ADD_FIELDS_GeoLocation();
}

/*!
  Destructor.
*/
SoX3DGeoLocation::~SoX3DGeoLocation()
{
}

SbDPMatrix
SoX3DGeoLocation::getPlacement(void) const
{
  return SoX3DGeo(this->geoSystem, this->geoOrigin).getPlacement(this->geoCoords.getValue());
}

// Doc in parent
SbMatrix
SoX3DGeoLocation::makeMatrix(SoState * COIN_UNUSED_ARG(state)) const
{
  return SoX3DGeo::toFloat(this->getPlacement());
}

// Doc in parent
void
SoX3DGeoLocation::applyMatrix(SoState * state)
{
  SoX3DGeo::apply(state, this, this->getPlacement());
}

// Doc in parent
void
SoX3DGeoLocation::getBoundingBox(SoGetBoundingBoxAction * action)
{
  SoX3DGeo::extendBox(action, [&]() { this->inherited::getBoundingBox(action); });
}

// Doc in parent
void
SoX3DGeoLocation::getMatrix(SoGetMatrixAction * action)
{
  SoX3DGeo::apply(action, this->getPlacement());
  SoX3DGroupingNode::getMatrix(action);
}

#endif // HAVE_X3D
