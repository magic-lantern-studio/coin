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
  \class SoX3DColor SoX3DColor.h Inventor/X3Dnodes/SoX3DColor.h
  \brief The SoX3DColor class is the X3D Color node.

  \ingroup coin_X3Dnodes

  A set of RGB colors, for the \a color field of geometry nodes. They replace the
  diffuse color of the material. See ISO/IEC 19775-1, 11.4.2.
*/

/*!
  \var SoSFNode SoX3DColor::metadata
  Information about the node.
*/

/*!
  \var SoMFColor SoX3DColor::color
  The colors.
*/

#include <Inventor/X3Dnodes/SoX3DColor.h>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoOverrideElement.h>

#include "x3d/SoX3DColorPackerP.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DColorP {
public:
  SoX3DColorPacker packer;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DColor);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DColor::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DColor);
}

/*!
  Constructor.
*/
SoX3DColor::SoX3DColor(void)
{
  PRIVATE(this) = new SoX3DColorP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DColor);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_Color();
}

/*!
  Destructor.
*/
SoX3DColor::~SoX3DColor()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DColor::doAction(SoAction * action)
{
  SoState * state = action->getState();
  if (!state->isElementEnabled(SoLazyElement::getClassStackIndex())) return;

  const int num = this->color.getNum();
  if (num == 0 || SoOverrideElement::getDiffuseColorOverride(state)) return;

  SoLazyElement::setDiffuse(state, this, num, this->color.getValues(0),
                            PRIVATE(this)->packer.get());
  if (this->isOverride()) SoOverrideElement::setDiffuseColorOverride(state, this, TRUE);
}

// Doc in parent
void
SoX3DColor::GLRender(SoGLRenderAction * action)
{
  SoX3DColor::doAction(action);
}

// Doc in parent
void
SoX3DColor::callback(SoCallbackAction * action)
{
  SoX3DColor::doAction(action);
}

#undef PRIVATE

#endif // HAVE_X3D
