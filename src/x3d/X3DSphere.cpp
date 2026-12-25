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
  \class SoX3DSphere SoX3DSphere.h Inventor/X3Dnodes/SoX3DSphere.h
  \brief The SoX3DSphere class is the X3D Sphere node, a sphere.

  \ingroup coin_X3Dnodes

  The sphere is centered at the origin. See ISO/IEC 19775-1, 13.3.7.
*/

/*!
  \var SoSFFloat SoX3DSphere::radius
  The radius of the sphere. Default value is 1.
*/

/*!
  \var SoSFBool SoX3DSphere::solid
  If \c TRUE, which is the default, only the outside is drawn.
*/

#include <Inventor/X3Dnodes/SoX3DSphere.h>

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

static const int NUM_SLICES = 30;
static const int NUM_STACKS = 30;

SO_NODE_SOURCE(SoX3DSphere);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSphere::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSphere);
}

/*!
  Constructor.
*/
SoX3DSphere::SoX3DSphere(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSphere);
  SO_X3D_ADD_FIELDS_Sphere();
}

/*!
  Destructor.
*/
SoX3DSphere::~SoX3DSphere()
{
}

// Doc in parent
void
SoX3DSphere::GLRender(SoGLRenderAction * action)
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

    const float complexity = this->getComplexityValue(action);
    sogl_render_sphere(this->radius.getValue(), int(NUM_SLICES * complexity),
                       int(NUM_STACKS * complexity), &mb, flags, state);
  }
  state->pop();
}

// Doc in parent
void
SoX3DSphere::rayPick(SoRayPickAction * action)
{
  if (!this->shouldRayPick(action)) return;
  sopick_pick_sphere(this->radius.getValue(), action);
}

// Doc in parent
void
SoX3DSphere::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  if (!this->shouldPrimitiveCount(action)) return;
  action->addNumTriangles(int(this->getComplexityValue(action) * 2.0f * NUM_SLICES * (NUM_STACKS - 1)));
}

// Doc in parent
void
SoX3DSphere::generatePrimitives(SoAction * action)
{
  const float complexity = this->getComplexityValue(action);
  sogen_generate_sphere(this->radius.getValue(), int(NUM_SLICES * complexity),
                        int(NUM_STACKS * complexity), this, action);
}

// Doc in parent
void
SoX3DSphere::computeBBox(SoAction * COIN_UNUSED_ARG(action), SbBox3f & box, SbVec3f & center)
{
  // Negative sizes are invalid, but should not give an inverted box.
  const float r = std::fabs(this->radius.getValue());
  box.setBounds(-r, -r, -r, r, r, r);
  center.setValue(0.0f, 0.0f, 0.0f);
}

#endif // HAVE_X3D
