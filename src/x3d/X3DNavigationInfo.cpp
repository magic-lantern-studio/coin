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
