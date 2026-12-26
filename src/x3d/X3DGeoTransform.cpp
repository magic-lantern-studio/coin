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
  \class SoX3DGeoTransform SoX3DGeoTransform.h Inventor/X3Dnodes/SoX3DGeoTransform.h
  \brief The SoX3DGeoTransform class is the X3D GeoTransform node.

  \ingroup coin_X3Dnodes

  A group which moves, turns and scales geographic objects. See ISO/IEC 19775-1, 25.3.10.

  This is as with SoX3DTransform, but in a coordinate system at \a geoCenter, with x to the east, y up and z to
  the south. The children do not use that one: they have geographic coordinates, and are not changed by this node
  if the other fields have the default values.

  See SoX3DGeoCoordinate for the coordinates.
*/

/*!
  \var SoSFVec3d SoX3DGeoTransform::geoCenter
  The place which the objects are turned and scaled around.
*/

/*!
  \var SoSFNode SoX3DGeoTransform::geoOrigin
  An SoX3DGeoOrigin node, or \c NULL. Deprecated, see SoX3DGeoOrigin.
*/

/*!
  \var SoMFString SoX3DGeoTransform::geoSystem
  The spatial reference frame of the geographic coordinates. See SoX3DGeoCoordinate.
*/

/*!
  \var SoSFRotation SoX3DGeoTransform::rotation
  The rotation.
*/

/*!
  \var SoSFVec3f SoX3DGeoTransform::scale
  The scale factors.
*/

/*!
  \var SoSFRotation SoX3DGeoTransform::scaleOrientation
  The rotation of the axes for \a scale.
*/

/*!
  \var SoSFVec3f SoX3DGeoTransform::translation
  The movement to the east, up and to the south, in meters. It is done last.
*/

#include <Inventor/X3Dnodes/SoX3DGeoTransform.h>

#include <Inventor/SbDPMatrix.h>
#include <Inventor/SbMatrix.h>
#include <Inventor/actions/SoGetMatrixAction.h>

#include "coindefs.h"
#include "x3d/SoX3DGeoP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DGeoTransform);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGeoTransform::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DGeoTransform);
}

/*!
  Constructor.
*/
SoX3DGeoTransform::SoX3DGeoTransform(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGeoTransform);
  SO_X3D_ADD_FIELDS_GeoTransform();
}

/*!
  Destructor.
*/
SoX3DGeoTransform::~SoX3DGeoTransform()
{
}

SbDPMatrix
SoX3DGeoTransform::getPlacement(void) const
{
  SbMatrix matrix;
  matrix.setTransform(this->translation.getValue(), this->rotation.getValue(), this->scale.getValue(),
                      this->scaleOrientation.getValue());
  if (matrix == SbMatrix::identity()) return SbDPMatrix::identity();
  const SbDPMatrix placement = SoX3DGeo(this->geoSystem, this->geoOrigin).getPlacement(this->geoCenter.getValue());
  return placement.inverse() * SoX3DGeo::toDouble(matrix) * placement;
}

// Doc in parent
SbMatrix
SoX3DGeoTransform::makeMatrix(SoState * COIN_UNUSED_ARG(state)) const
{
  return SoX3DGeo::toFloat(this->getPlacement());
}

// Doc in parent
void
SoX3DGeoTransform::applyMatrix(SoState * state)
{
  SoX3DGeo::apply(state, this, this->getPlacement());
}

// Doc in parent
void
SoX3DGeoTransform::getBoundingBox(SoGetBoundingBoxAction * action)
{
  // The children have large coordinates, which this matrix can make small.
  const SbDPMatrix matrix = this->getPlacement();
  SoX3DGeo::extendBox(action, [&]() { this->inherited::getBoundingBox(action); }, SbVec3d(matrix[3][0], matrix[3][1], matrix[3][2]).length());
}

// Doc in parent
void
SoX3DGeoTransform::getMatrix(SoGetMatrixAction * action)
{
  SoX3DGeo::apply(action, this->getPlacement());
  SoX3DGroupingNode::getMatrix(action);
}

#endif // HAVE_X3D
