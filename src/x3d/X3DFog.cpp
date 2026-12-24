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
  \class SoX3DFog SoX3DFog.h Inventor/X3Dnodes/SoX3DFog.h
  \brief The SoX3DFog class is the X3D Fog node.

  \ingroup coin_X3Dnodes

  Fog which hides what is far away. Only the bound one is used, see SoX3DScene. See
  ISO/IEC 19775-1, 24.4.2.

  Exponential fog is that of SoEnvironment, and is not quite dense at the end of the
  range. The background has no fog.
*/

/*!
  \var SoSFColor SoX3DFog::color
  The color of the fog.
*/

/*!
  \var SoSFString SoX3DFog::fogType
  How the fog gets denser with the distance, "LINEAR" or "EXPONENTIAL".
*/

/*!
  \var SoSFFloat SoX3DFog::visibilityRange
  The distance where nothing is visible. If it is 0, there is no fog.
*/

#include <Inventor/X3Dnodes/SoX3DFog.h>

#include <Inventor/elements/SoEnvironmentElement.h>
#include <Inventor/misc/SoState.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DFog);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DFog::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DFog);
}

/*!
  Constructor.
*/
SoX3DFog::SoX3DFog(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DFog);
  SO_X3D_ADD_FIELDS_Fog();
}

/*!
  Destructor.
*/
SoX3DFog::~SoX3DFog()
{
}

/*!
  Sets the fog in the \a state. The \a scale is that from the coordinate system of
  this node to the one of the viewer. SoX3DScene does this for the bound node.
*/
void
SoX3DFog::apply(SoState * state, const float scale)
{
  const float visibility = this->visibilityRange.getValue() * scale;
  if (!(visibility > 0.0f)) return;
  float intensity, oldvisibility, start;
  SbColor ambient, oldcolor;
  SbVec3f attenuation;
  int32_t type;
  SoEnvironmentElement::get(state, intensity, ambient, attenuation, type, oldcolor, oldvisibility, start);
  type = this->fogType.getValue() == "EXPONENTIAL" ? SoEnvironmentElement::FOG : SoEnvironmentElement::HAZE;
  SoEnvironmentElement::set(state, this, intensity, ambient, attenuation, type, this->color.getValue(), visibility, 0.0f);
}

#endif // HAVE_X3D
