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
  \class SoX3DNavigationInfo SoX3DNavigationInfo.h Inventor/X3Dnodes/SoX3DNavigationInfo.h
  \brief The SoX3DNavigationInfo class is the X3D NavigationInfo node.

  \ingroup coin_X3Dnodes

  It tells how the user can move in the scene. Coin has no user interface for it,
  so this is for the viewer of the application. See ISO/IEC 19775-1, 23.4.4.
*/

/*!
  \var SoMFFloat SoX3DNavigationInfo::avatarSize
  Distance to objects for collision, height above the ground, and the height of
  what can be stepped over.
*/

/*!
  \var SoSFBool SoX3DNavigationInfo::headlight
  Whether there is a light at the camera.
*/

/*!
  \var SoSFFloat SoX3DNavigationInfo::speed
  How fast the user moves, in units per second.
*/

/*!
  \var SoSFBool SoX3DNavigationInfo::transitionComplete
  Event which is sent when the camera has moved to a new viewpoint.
*/

/*!
  \var SoSFTime SoX3DNavigationInfo::transitionTime
  How long it takes to move to a new viewpoint.
*/

/*!
  \var SoMFString SoX3DNavigationInfo::transitionType
  How to move to a new viewpoint: "TELEPORT", "LINEAR" or "ANIMATE".
*/

/*!
  \var SoMFString SoX3DNavigationInfo::type
  How the user can move: "ANY", "WALK", "EXAMINE", "FLY", "LOOKAT", "NONE" or
  "EXPLORE".
*/

/*!
  \var SoSFFloat SoX3DNavigationInfo::visibilityLimit
  The distance to the far plane of the camera, or 0 if there is no limit.
*/

#include <Inventor/X3Dnodes/SoX3DNavigationInfo.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DNavigationInfo);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNavigationInfo::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DNavigationInfo);
}

/*!
  Constructor.
*/
SoX3DNavigationInfo::SoX3DNavigationInfo(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNavigationInfo);
  SO_X3D_ADD_FIELDS_NavigationInfo();
}

/*!
  Destructor.
*/
SoX3DNavigationInfo::~SoX3DNavigationInfo()
{
}

#endif // HAVE_X3D
