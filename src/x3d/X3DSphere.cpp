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
