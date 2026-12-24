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
  \class SoX3DDirectionalLight SoX3DDirectionalLight.h Inventor/X3Dnodes/SoX3DDirectionalLight.h
  \brief The SoX3DDirectionalLight class is the X3D DirectionalLight node.

  \ingroup coin_X3Dnodes

  A light with parallel rays, which derives from SoDirectionalLight. See ISO/IEC
  19775-1, 17.4.1.

  In a group which is an SoX3DGroupingNode, the light is for all of the children,
  also those before it. In other groups it is only for the nodes after it, like
  other lights in Coin.
*/

/*!
  \var SoSFNode SoX3DDirectionalLight::metadata
  Information about the node.
*/

/*!
  \var SoSFFloat SoX3DDirectionalLight::ambientIntensity
  How much the light adds to the ambient light, from 0 to 1.
*/

/*!
  \var SoSFBool SoX3DDirectionalLight::global
  Whether the light is for all of the scene, and not only for the group it is
  in. This needs an SoX3DScene.
*/

#include <Inventor/X3Dnodes/SoX3DDirectionalLight.h>

#include <Inventor/SbColor4f.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoGLLightIdElement.h>
#include <Inventor/elements/SoLightElement.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoViewingMatrixElement.h>
#include <Inventor/lists/SoNodeList.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/system/gl.h>

#include "x3d/SoX3DMacrosP.h"

// Grouping nodes and the scene add the lights before the other children are
// traversed. They must not be added again when they are reached.
static SbBool
is_added(SoState * state, const SoNode * light)
{
  const SoNodeList & lights = SoLightElement::getLights(state);
  if (lights.find(light) < 0) return FALSE;
  const SbMatrix matrix = SoModelMatrixElement::get(state) * SoViewingMatrixElement::get(state);
  for (int i = 0; i < lights.getLength(); i++) {
    if (lights[i] == light && SoLightElement::getMatrix(state, i).equals(matrix, 1e-4f)) return TRUE;
  }
  return FALSE;
}

SO_NODE_SOURCE(SoX3DDirectionalLight);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DDirectionalLight::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DDirectionalLight);
}

/*!
  Constructor.
*/
SoX3DDirectionalLight::SoX3DDirectionalLight(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DDirectionalLight);
  SO_X3DNODE_ADD_EXPOSED_FIELD(ambientIntensity, (0.0f));
  SO_X3DNODE_ADD_EXPOSED_FIELD(global, (FALSE));
  SO_X3D_ADD_FIELDS_X3DNode();

  // These are the same in SoDirectionalLight.
  this->on.setFieldType(SoField::EXPOSED_FIELD);
  this->intensity.setFieldType(SoField::EXPOSED_FIELD);
  this->color.setFieldType(SoField::EXPOSED_FIELD);
  this->direction.setFieldType(SoField::EXPOSED_FIELD);
}

/*!
  Destructor.
*/
SoX3DDirectionalLight::~SoX3DDirectionalLight()
{
}

// Doc in parent
void
SoX3DDirectionalLight::GLRender(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  if (!this->on.getValue() || is_added(state, this)) return;

  inherited::GLRender(action);
  const int index = SoGLLightIdElement::get(state);
  if (index < 0) return; // too many lights
  SbColor4f ambient;
  ambient.setValue(this->color.getValue().getValue());
  ambient *= this->ambientIntensity.getValue();
  ambient[3] = 1.0f;
  glLightfv(GLenum(GL_LIGHT0 + index), GL_AMBIENT, ambient.getValue());
}

// Doc in parent
void
SoX3DDirectionalLight::callback(SoCallbackAction * action)
{
  if (this->on.getValue() && !is_added(action->getState(), this)) inherited::callback(action);
}

#endif // HAVE_X3D
