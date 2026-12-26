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
