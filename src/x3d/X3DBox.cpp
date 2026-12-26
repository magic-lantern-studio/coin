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
