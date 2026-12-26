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
  \class SoX3DGeoOrigin SoX3DGeoOrigin.h Inventor/X3Dnodes/SoX3DGeoOrigin.h
  \brief The SoX3DGeoOrigin class is the X3D GeoOrigin node.

  \ingroup coin_X3Dnodes

  A place on the earth which is the origin of the coordinate system of the nodes that use this node. So
  their coordinates are small, and single precision is enough for them. See ISO/IEC 19775-1, 25.3.6.

  The standard does not allow it in files for version 3.3, as a browser can do the same without it. It is
  still used, with a warning, as there are many such files. See SoX3DScene::getGeoOrigin() for what is
  done without it.
*/

/*!
  \var SoSFNode SoX3DGeoOrigin::metadata
  Information about the node.
*/

/*!
  \var SoSFVec3d SoX3DGeoOrigin::geoCoords
  The place, in the system \a geoSystem.
*/

/*!
  \var SoMFString SoX3DGeoOrigin::geoSystem
  The spatial reference frame of the geographic coordinates. See SoX3DGeoCoordinate.
*/

/*!
  \var SoSFBool SoX3DGeoOrigin::rotateYUp
  Whether y is up at the origin, x is to the east and z to the south. Otherwise the axes are the geocentric ones.
*/

#include <Inventor/X3Dnodes/SoX3DGeoOrigin.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DGeoOrigin);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGeoOrigin::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DGeoOrigin);
}

/*!
  Constructor.
*/
SoX3DGeoOrigin::SoX3DGeoOrigin(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGeoOrigin);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_GeoOrigin();
}

/*!
  Destructor.
*/
SoX3DGeoOrigin::~SoX3DGeoOrigin()
{
}

#endif // HAVE_X3D
