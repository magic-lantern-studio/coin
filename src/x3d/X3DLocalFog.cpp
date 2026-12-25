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
  \class SoX3DLocalFog SoX3DLocalFog.h Inventor/X3Dnodes/SoX3DLocalFog.h
  \brief The SoX3DLocalFog class is the X3D LocalFog node.

  \ingroup coin_X3Dnodes

  Fog for the group it is in, instead of the one of the bound SoX3DFog node or of a group
  above. If a group has several, it is not defined which one is used. See ISO/IEC
  19775-1, 24.2.2 and 24.4.4.
*/

/*!
  \var SoSFNode SoX3DLocalFog::metadata
  Information about the node.
*/

/*!
  \var SoSFColor SoX3DLocalFog::color
  The color of the fog.
*/

/*!
  \var SoSFBool SoX3DLocalFog::enabled
  Whether the node is used.
*/

/*!
  \var SoSFString SoX3DLocalFog::fogType
  "LINEAR" or "EXPONENTIAL".
*/

/*!
  \var SoSFFloat SoX3DLocalFog::visibilityRange
  The distance where nothing else than the fog is visible. The node is not used if this
  is 0.
*/

#include <Inventor/X3Dnodes/SoX3DLocalFog.h>

#include <cmath>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoModelMatrixElement.h>

#include "x3d/SoX3DFogStateP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DLocalFog);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DLocalFog::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DLocalFog);
}

/*!
  Constructor.
*/
SoX3DLocalFog::SoX3DLocalFog(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DLocalFog);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_LocalFog();
}

/*!
  Destructor.
*/
SoX3DLocalFog::~SoX3DLocalFog()
{
}

// Doc in parent
void
SoX3DLocalFog::doAction(SoAction * action)
{
  SoState * state = action->getState();
  if (!this->enabled.getValue() || !state->isElementEnabled(SoEnvironmentElement::getClassStackIndex())) return;
  const float scale = std::cbrt(std::fabs(SoModelMatrixElement::get(state).det3()));
  so_x3d_set_fog(state, this, this->color, this->fogType, this->visibilityRange.getValue() * scale);
}

// Doc in parent
void
SoX3DLocalFog::callback(SoCallbackAction * action)
{
  SoX3DLocalFog::doAction(action);
}

// Doc in parent
void
SoX3DLocalFog::GLRender(SoGLRenderAction * action)
{
  SoX3DLocalFog::doAction(action);
}

#endif // HAVE_X3D
