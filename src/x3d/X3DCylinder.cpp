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
  \class SoX3DCylinder SoX3DCylinder.h Inventor/X3Dnodes/SoX3DCylinder.h
  \brief The SoX3DCylinder class is the X3D Cylinder node, a cylinder.

  \ingroup coin_X3Dnodes

  The cylinder is centered at the origin, with the Y axis as its axis. See
  ISO/IEC 19775-1, 13.3.3.
*/

/*!
  \var SoSFBool SoX3DCylinder::bottom
  Whether the bottom exists. Default value is \c TRUE.
*/

/*!
  \var SoSFFloat SoX3DCylinder::height
  The size along the Y axis. Default value is 2.
*/

/*!
  \var SoSFFloat SoX3DCylinder::radius
  The radius of the cylinder. Default value is 1.
*/

/*!
  \var SoSFBool SoX3DCylinder::side
  Whether the side exists. Default value is \c TRUE.
*/

/*!
  \var SoSFBool SoX3DCylinder::top
  Whether the top exists. Default value is \c TRUE.
*/

/*!
  \var SoSFBool SoX3DCylinder::solid
  If \c TRUE, which is the default, only the outside is drawn.
*/

#include <Inventor/X3Dnodes/SoX3DCylinder.h>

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

static const int NUM_SIDES = 40;

SO_NODE_SOURCE(SoX3DCylinder);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DCylinder::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DCylinder);
}

/*!
  Constructor.
*/
SoX3DCylinder::SoX3DCylinder(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DCylinder);
  SO_X3D_ADD_FIELDS_Cylinder();
}

/*!
  Destructor.
*/
SoX3DCylinder::~SoX3DCylinder()
{
}

// Doc in parent
void
SoX3DCylinder::GLRender(SoGLRenderAction * action)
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
    if (this->side.getValue()) flags |= SOGL_RENDER_SIDE;
    if (this->top.getValue()) flags |= SOGL_RENDER_TOP;
    if (this->bottom.getValue()) flags |= SOGL_RENDER_BOTTOM;
    if (SoGLMultiTextureEnabledElement::get(state)) flags |= SOGL_NEED_TEXCOORDS;
    if (!mb.isColorOnly() ||
        SoMultiTextureCoordinateElement::getType(state) ==
        SoMultiTextureCoordinateElement::FUNCTION) {
      flags |= SOGL_NEED_NORMALS;
    }

    const float complexity = this->getComplexityValue(action);
    sogl_render_cylinder(this->radius.getValue(), this->height.getValue(),
                         int(NUM_SIDES * complexity), &mb, flags, state);
  }
  state->pop();
}

// Doc in parent
void
SoX3DCylinder::rayPick(SoRayPickAction * action)
{
  if (!this->shouldRayPick(action)) return;
  unsigned int flags = 0;
  if (this->side.getValue()) flags |= SOPICK_SIDES;
  if (this->top.getValue()) flags |= SOPICK_TOP;
  if (this->bottom.getValue()) flags |= SOPICK_BOTTOM;
  sopick_pick_cylinder(this->radius.getValue(), this->height.getValue(), flags, this, action);
}

// Doc in parent
void
SoX3DCylinder::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  if (!this->shouldPrimitiveCount(action)) return;
  const int sides = int(this->getComplexityValue(action) * NUM_SIDES);
  if (this->bottom.getValue()) action->addNumTriangles(sides - 2);
  if (this->top.getValue()) action->addNumTriangles(sides - 2);
  if (this->side.getValue()) action->addNumTriangles(sides * 2);
}

// Doc in parent
void
SoX3DCylinder::generatePrimitives(SoAction * action)
{
  unsigned int flags = 0;
  if (this->side.getValue()) flags |= SOGEN_GENERATE_SIDE;
  if (this->top.getValue()) flags |= SOGEN_GENERATE_TOP;
  if (this->bottom.getValue()) flags |= SOGEN_GENERATE_BOTTOM;
  const float complexity = this->getComplexityValue(action);
  sogen_generate_cylinder(this->radius.getValue(), this->height.getValue(),
                          int(NUM_SIDES * complexity), flags, this, action);
}

// Doc in parent
void
SoX3DCylinder::computeBBox(SoAction * COIN_UNUSED_ARG(action), SbBox3f & box, SbVec3f & center)
{
  // Negative sizes are invalid, but should not give an inverted box.
  const float r = std::fabs(this->radius.getValue());
  const float h = std::fabs(this->height.getValue()) * 0.5f;
  const SbBool sides = this->side.getValue();
  const float miny = sides || this->bottom.getValue() ? -h : this->top.getValue() ? h : 1.0f;
  const float maxy = sides || this->top.getValue() ? h : this->bottom.getValue() ? -h : 0.0f;
  if (miny > maxy) return; // no parts
  box.setBounds(-r, miny, -r, r, maxy, r);
  center.setValue(0.0f, (miny + maxy) * 0.5f, 0.0f);
}

#endif // HAVE_X3D
