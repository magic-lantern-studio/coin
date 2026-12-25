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
