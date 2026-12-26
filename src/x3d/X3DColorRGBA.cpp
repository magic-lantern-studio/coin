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
  \class SoX3DColorRGBA SoX3DColorRGBA.h Inventor/X3Dnodes/SoX3DColorRGBA.h
  \brief The SoX3DColorRGBA class is the X3D ColorRGBA node.

  \ingroup coin_X3Dnodes

  A set of RGB colors with alpha, for the \a color field of geometry nodes. They
  replace the diffuse color and transparency of the material. See ISO/IEC
  19775-1, 11.4.3.
*/

/*!
  \var SoSFNode SoX3DColorRGBA::metadata
  Information about the node.
*/

/*!
  \var SoMFColorRGBA SoX3DColorRGBA::color
  The colors. An alpha value of 1 is opaque.
*/

#include <Inventor/X3Dnodes/SoX3DColorRGBA.h>

#include <vector>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoLazyElement.h>
#include <Inventor/elements/SoOverrideElement.h>

#include "x3d/SoX3DMacrosP.h"

// SoLazyElement keeps a pointer to the packed colors, so they must live as
// long as the node.
class SoX3DColorRGBAP {
public:
  SoX3DColorRGBAP(void) : nodeid(0), transparent(FALSE) { }
  std::vector<uint32_t> packed;
  SbUniqueId nodeid;
  SbBool transparent;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DColorRGBA);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DColorRGBA::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DColorRGBA);
}

/*!
  Constructor.
*/
SoX3DColorRGBA::SoX3DColorRGBA(void)
{
  PRIVATE(this) = new SoX3DColorRGBAP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DColorRGBA);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_ColorRGBA();
}

/*!
  Destructor.
*/
SoX3DColorRGBA::~SoX3DColorRGBA()
{
  delete PRIVATE(this);
}

// Doc in parent
void
SoX3DColorRGBA::doAction(SoAction * action)
{
  SoState * state = action->getState();
  if (!state->isElementEnabled(SoLazyElement::getClassStackIndex())) return;

  const int num = this->color.getNum();
  if (num == 0 || SoOverrideElement::getDiffuseColorOverride(state)) return;

  SoBase::staticDataLock();
  if (PRIVATE(this)->nodeid != this->getNodeId()) {
    PRIVATE(this)->packed.resize(num);
    PRIVATE(this)->transparent = FALSE;
    const SbColor4f * colors = this->color.getValues(0);
    for (int i = 0; i < num; i++) {
      PRIVATE(this)->packed[i] = colors[i].getPackedValue();
      if ((PRIVATE(this)->packed[i] & 0xff) != 0xff) PRIVATE(this)->transparent = TRUE;
    }
    PRIVATE(this)->nodeid = this->getNodeId();
  }
  SoBase::staticDataUnlock();

  SoLazyElement::setPacked(state, this, num, &PRIVATE(this)->packed[0],
                           PRIVATE(this)->transparent);
  if (this->isOverride()) SoOverrideElement::setDiffuseColorOverride(state, this, TRUE);
}

// Doc in parent
void
SoX3DColorRGBA::GLRender(SoGLRenderAction * action)
{
  SoX3DColorRGBA::doAction(action);
}

// Doc in parent
void
SoX3DColorRGBA::callback(SoCallbackAction * action)
{
  SoX3DColorRGBA::doAction(action);
}

#undef PRIVATE

#endif // HAVE_X3D
