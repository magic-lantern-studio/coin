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
  \class SoX3DCollision SoX3DCollision.h Inventor/X3Dnodes/SoX3DCollision.h
  \brief The SoX3DCollision class is the X3D Collision node.

  \ingroup coin_X3Dnodes

  A group which sends an event when the user runs into its children. See ISO/IEC
  19775-1, 23.4.2.

  The SoX3DScene it is in finds out about this when it is rendered with another view.
  It looks for geometry other than lines and points on the way of the viewer, up to
  the first value of SoX3DNavigationInfo::avatarSize further on. The viewer is not
  stopped, as moving it is up to the application.
*/

/*!
  \var SoSFTime SoX3DCollision::collideTime
  Event with the time when the user has run into the children.
*/

/*!
  \var SoSFBool SoX3DCollision::enabled
  Whether the user can run into the children, also those in other SoX3DCollision
  nodes. Default value is \c TRUE.
*/

/*!
  \var SoSFBool SoX3DCollision::isActive
  Event when the user has run into the children, and when that is over.
*/

/*!
  \var SoSFNode SoX3DCollision::proxy
  What is used in place of the children for this, if any. It is not visible.
*/

#include <Inventor/X3Dnodes/SoX3DCollision.h>

#include <Inventor/SbTime.h>
#include <Inventor/misc/SoState.h>

#include "x3d/SoX3DCollisionActionP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DCollision);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DCollision::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DCollision);
}

/*!
  Constructor.
*/
SoX3DCollision::SoX3DCollision(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DCollision);
  SO_X3D_ADD_FIELDS_X3DSensorNode();
  SO_X3D_ADD_FIELDS_Collision();
}

/*!
  Destructor.
*/
SoX3DCollision::~SoX3DCollision()
{
}

// Doc in parent
void
SoX3DCollision::rayPick(SoRayPickAction * action)
{
  if (dynamic_cast<SoX3DCollisionAction *>(action)) {
    if (!this->enabled.getValue()) return;
    if (SoNode * node = this->proxy.getValue()) {
      SoState * state = action->getState();
      state->push();
      node->rayPick(action);
      state->pop();
      return;
    }
  }
  inherited::rayPick(action);
}

void
SoX3DCollision::setColliding(const SbBool colliding, const SbTime & now)
{
  if (this->isActive.getValue() == colliding) return;
  this->isActive = colliding;
  if (colliding) this->collideTime = now;
}

#endif // HAVE_X3D
