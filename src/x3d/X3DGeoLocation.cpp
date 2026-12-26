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
