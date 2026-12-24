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
  \class SoX3DLineProperties SoX3DLineProperties.h Inventor/X3Dnodes/SoX3DLineProperties.h
  \brief The SoX3DLineProperties class is the X3D LineProperties node.

  \ingroup coin_X3Dnodes

  How lines are drawn. See ISO/IEC 19775-1, 12.4.3.
*/

/*!
  \var SoSFNode SoX3DLineProperties::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DLineProperties::applied
  Whether the values here are used. Lines are solid, with a width of one pixel, if
  they are not. Default value is \c TRUE.
*/

/*!
  \var SoSFInt32 SoX3DLineProperties::linetype
  The pattern: 1 is solid, 2 dashed, 3 dotted, 4 dash-dot and 5 dash-dot-dot. Others
  are solid.
*/

/*!
  \var SoSFFloat SoX3DLineProperties::linewidthScaleFactor
  The width, in pixels. It is at least one.
*/

#include <Inventor/X3Dnodes/SoX3DLineProperties.h>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoLinePatternElement.h>
#include <Inventor/elements/SoLineWidthElement.h>
#include <Inventor/elements/SoOverrideElement.h>
#include <Inventor/misc/SoState.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DLineProperties);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DLineProperties::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DLineProperties);
}

/*!
  Constructor.
*/
SoX3DLineProperties::SoX3DLineProperties(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DLineProperties);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_LineProperties();
}

/*!
  Destructor.
*/
SoX3DLineProperties::~SoX3DLineProperties()
{
}

// Doc in parent
void
SoX3DLineProperties::doAction(SoAction * action)
{
  if (!this->applied.getValue()) return;
  SoState * state = action->getState();
  if (state->isElementEnabled(SoLineWidthElement::getClassStackIndex()) &&
      !SoOverrideElement::getLineWidthOverride(state)) {
    SoLineWidthElement::set(state, this, SbMax(this->linewidthScaleFactor.getValue(), 1.0f));
  }
  if (state->isElementEnabled(SoLinePatternElement::getClassStackIndex()) &&
      !SoOverrideElement::getLinePatternOverride(state)) {
    static const int patterns[] = { SoLinePatternElement::CONTINUOUS, 0x0fff, 0x3333, 0x18ff, 0x333f };
    const int type = this->linetype.getValue();
    SoLinePatternElement::set(state, this, patterns[type >= 1 && type <= 5 ? type - 1 : 0]);
  }
}

// Doc in parent
void
SoX3DLineProperties::GLRender(SoGLRenderAction * action)
{
  SoX3DLineProperties::doAction(action);
}

// Doc in parent
void
SoX3DLineProperties::callback(SoCallbackAction * action)
{
  SoX3DLineProperties::doAction(action);
}

#endif // HAVE_X3D
