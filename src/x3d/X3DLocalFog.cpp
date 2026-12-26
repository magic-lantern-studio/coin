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
  \class SoX3DLocalFog SoX3DLocalFog.h Inventor/X3Dnodes/SoX3DLocalFog.h
  \brief The SoX3DLocalFog class is the X3D LocalFog node.

  \ingroup coin_X3Dnodes

  Fog for the group it is in, instead of the one of the bound SoX3DFog node or of a group
  above. If a group has several, it is not defined which one is used. See ISO/IEC
  19775-1, 24.2.2 and 24.4.4.
*/

/*!
  \var SoSFNode SoX3DLocalFog::metadata
  Information about the node.
*/

/*!
  \var SoSFColor SoX3DLocalFog::color
  The color of the fog.
*/

/*!
  \var SoSFBool SoX3DLocalFog::enabled
  Whether the node is used.
*/

/*!
  \var SoSFString SoX3DLocalFog::fogType
  "LINEAR" or "EXPONENTIAL".
*/

/*!
  \var SoSFFloat SoX3DLocalFog::visibilityRange
  The distance where nothing else than the fog is visible. The node is not used if this
  is 0.
*/

#include <Inventor/X3Dnodes/SoX3DLocalFog.h>

#include <cmath>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoModelMatrixElement.h>

#include "x3d/SoX3DFogStateP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DLocalFog);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DLocalFog::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DLocalFog);
}

/*!
  Constructor.
*/
SoX3DLocalFog::SoX3DLocalFog(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DLocalFog);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_LocalFog();
}

/*!
  Destructor.
*/
SoX3DLocalFog::~SoX3DLocalFog()
{
}

// Doc in parent
void
SoX3DLocalFog::doAction(SoAction * action)
{
  SoState * state = action->getState();
  if (!this->enabled.getValue() || !state->isElementEnabled(SoEnvironmentElement::getClassStackIndex())) return;
  const float scale = std::cbrt(std::fabs(SoModelMatrixElement::get(state).det3()));
  so_x3d_set_fog(state, this, this->color, this->fogType, this->visibilityRange.getValue() * scale);
}

// Doc in parent
void
SoX3DLocalFog::callback(SoCallbackAction * action)
{
  SoX3DLocalFog::doAction(action);
}

// Doc in parent
void
SoX3DLocalFog::GLRender(SoGLRenderAction * action)
{
  SoX3DLocalFog::doAction(action);
}

#endif // HAVE_X3D
