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
  \class SoX3DLayoutLayer SoX3DLayoutLayer.h Inventor/X3Dnodes/SoX3DLayoutLayer.h
  \brief The SoX3DLayoutLayer class is the X3D LayoutLayer node.

  \ingroup coin_X3Dnodes

  A layer for flat content, such as a display in front of a scene. See ISO/IEC 19775-1, 36.4.3.

  The origin is in the center of a region of the window, and the size of a unit is set by the
  \a layout field. Without one, the region is all of the window, which is one unit wide and high.
  The projection is parallel, along the z axis. It is not changed by viewpoints, also not by
  those in the layer, or by a viewer. What is outside of the region is hidden.

  The z axis has the smaller scale of the other two.
*/

/*!
  \var SoSFNode SoX3DLayoutLayer::layout
  The size and place of the region, as an SoX3DLayout. The region is as large as the one around
  it if this is \c NULL.
*/

#include <Inventor/X3Dnodes/SoX3DLayoutLayer.h>

#include <Inventor/X3Dnodes/SoX3DLayout.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/misc/SoState.h>

#include "x3d/SoX3DLayoutElementP.h"
#include "x3d/SoX3DLayoutRegionP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DLayoutLayer);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DLayoutLayer::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DLayoutLayer);
}

/*!
  Constructor.
*/
SoX3DLayoutLayer::SoX3DLayoutLayer(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DLayoutLayer);
  SO_X3D_ADD_FIELDS_LayoutLayer();
  this->attachEvents();
}

/*!
  Destructor.
*/
SoX3DLayoutLayer::~SoX3DLayoutLayer()
{
}

// Doc in parent
void
SoX3DLayoutLayer::applyLayout(SoState * state)
{
  inherited::applyLayout(state);
  const SbMatrix matrix = SoX3DLayoutRegion::apply(state, this->layout.getValue(), TRUE);
  if (state->isElementEnabled(SoModelMatrixElement::getClassStackIndex())) SoModelMatrixElement::mult(state, this, matrix);
}

// Doc in parent
void
SoX3DLayoutLayer::getMatrix(SoGetMatrixAction * action)
{
  const SbMatrix matrix = SoX3DLayoutRegion::apply(action->getState(), this->layout.getValue(), TRUE);
  action->getMatrix().multLeft(matrix);
  action->getInverse().multRight(matrix.inverse());
  inherited::getMatrix(action);
}

#endif // HAVE_X3D
