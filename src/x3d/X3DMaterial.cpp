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
  \class SoX3DMaterial SoX3DMaterial.h Inventor/X3Dnodes/SoX3DMaterial.h
  \brief The SoX3DMaterial class is the X3D Material node.

  \ingroup coin_X3Dnodes

  It specifies surface properties used in the lighting equations. All values
  are in the range [0, 1]. See ISO/IEC 19775-1, 12.4.4.
*/

/*!
  \var SoSFNode SoX3DMaterial::metadata
  Information about the node.
*/

/*!
  \var SoSFFloat SoX3DMaterial::ambientIntensity
  The ambient color is this value times \a diffuseColor. Default value is 0.2.
*/

/*!
  \var SoSFColor SoX3DMaterial::diffuseColor
  Color reflected depending on the angle to the light. Default value is
  (0.8, 0.8, 0.8).
*/

/*!
  \var SoSFColor SoX3DMaterial::emissiveColor
  Color emitted by the surface. Default value is (0, 0, 0).
*/

/*!
  \var SoSFFloat SoX3DMaterial::shininess
  Higher values give smaller, sharper highlights. Default value is 0.2.
*/

/*!
  \var SoSFColor SoX3DMaterial::specularColor
  Color of the highlights. Default value is (0, 0, 0).
*/

/*!
  \var SoSFFloat SoX3DMaterial::transparency
  0, the default value, is opaque and 1 is fully transparent.
*/

#include <Inventor/X3Dnodes/SoX3DMaterial.h>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DMaterialStateP.h"

class SoX3DMaterialP {
public:
  SoX3DMaterialState state;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DMaterial);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DMaterial::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DMaterial);
}

/*!
  Constructor.
*/
SoX3DMaterial::SoX3DMaterial(void)
{
  PRIVATE(this) = new SoX3DMaterialP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DMaterial);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_Material();
}

/*!
  Destructor.
*/
SoX3DMaterial::~SoX3DMaterial()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DMaterial::doAction(SoAction * action)
{
  const SoX3DMaterialState::Fields fields = {
    this->ambientIntensity, this->diffuseColor, this->emissiveColor, this->shininess, this->specularColor, this->transparency
  };
  PRIVATE(this)->state.set(action->getState(), this, fields);
}

// Doc in parent
void
SoX3DMaterial::callback(SoCallbackAction * action)
{
  SoX3DMaterial::doAction(action);
}

// Doc in parent
void
SoX3DMaterial::GLRender(SoGLRenderAction * action)
{
  SoX3DMaterial::doAction(action);
}

#undef PRIVATE

#endif // HAVE_X3D
