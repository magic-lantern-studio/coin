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
