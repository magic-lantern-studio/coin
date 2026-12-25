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
  \class SoX3DBox SoX3DBox.h Inventor/X3Dnodes/SoX3DBox.h
  \brief The SoX3DBox class is the X3D Box node, a rectangular box.

  \ingroup coin_X3Dnodes

  The box is centered at the origin of the local coordinate system and
  aligned with its axes. See ISO/IEC 19775-1, 13.3.1.
*/

/*!
  \var SoSFVec3f SoX3DBox::size
  The extent of the box along each axis. Default value is (2, 2, 2).
*/

/*!
  \var SoSFBool SoX3DBox::solid
  If \c TRUE, which is the default, only the outside of the box is drawn.
*/

#include <Inventor/X3Dnodes/SoX3DBox.h>

#include <cmath>

#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/bundles/SoMaterialBundle.h>
#include <Inventor/elements/SoGLMultiTextureEnabledElement.h>
#include <Inventor/elements/SoMultiTextureCoordinateElement.h>
#include <Inventor/misc/SoState.h>

#include "coindefs.h"
#include "misc/SoGenerate.h"
#include "misc/SoPick.h"
#include "rendering/SoGL.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DBox);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DBox::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DBox);
}

/*!
  Constructor.
*/
SoX3DBox::SoX3DBox(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DBox);
  SO_X3D_ADD_FIELDS_Box();
}

/*!
  Destructor.
*/
SoX3DBox::~SoX3DBox()
{
}

// Doc in parent
void
SoX3DBox::GLRender(SoGLRenderAction * action)
{
  if (!this->shouldGLRender(action)) return;

  SoState * state = action->getState();
  state->push();
  this->setupShapeHints(state, TRUE, this->solid.getValue());
  this->setupTextures3(action);
  {
    SoMaterialBundle mb(action);
    mb.sendFirst();

    unsigned int flags = 0;
    if (SoGLMultiTextureEnabledElement::get(state)) flags |= SOGL_NEED_TEXCOORDS;
    if (!mb.isColorOnly() ||
        SoMultiTextureCoordinateElement::getType(state) ==
        SoMultiTextureCoordinateElement::FUNCTION) {
      flags |= SOGL_NEED_NORMALS;
    }

    const SbVec3f s = this->size.getValue();
    sogl_render_cube(s[0], s[1], s[2], &mb, flags, state);
  }
  state->pop();
}

// Doc in parent
void
SoX3DBox::rayPick(SoRayPickAction * action)
{
  if (!this->shouldRayPick(action)) return;
  const SbVec3f s = this->size.getValue();
  sopick_pick_cube(s[0], s[1], s[2], 0, this, action);
}

// Doc in parent
void
SoX3DBox::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  if (!this->shouldPrimitiveCount(action)) return;
  action->addNumTriangles(12);
}

// Doc in parent
void
SoX3DBox::generatePrimitives(SoAction * action)
{
  const SbVec3f s = this->size.getValue();
  sogen_generate_cube(s[0], s[1], s[2], 0, this, action);
}

// Doc in parent
void
SoX3DBox::computeBBox(SoAction * COIN_UNUSED_ARG(action), SbBox3f & box, SbVec3f & center)
{
  // Negative sizes are invalid, but should not give an inverted box.
  const SbVec3f s = this->size.getValue();
  const SbVec3f half(std::fabs(s[0]) * 0.5f, std::fabs(s[1]) * 0.5f, std::fabs(s[2]) * 0.5f);
  box.setBounds(-half, half);
  center.setValue(0.0f, 0.0f, 0.0f);
}

#endif // HAVE_X3D
