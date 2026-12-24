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
