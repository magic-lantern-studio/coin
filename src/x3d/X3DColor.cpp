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
