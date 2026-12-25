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
  \class SoX3DLayoutGroup SoX3DLayoutGroup.h Inventor/X3Dnodes/SoX3DLayoutGroup.h
  \brief The SoX3DLayoutGroup class is the X3D LayoutGroup node.

  \ingroup coin_X3Dnodes

  A region in the one of an SoX3DLayoutLayer or of another group. See ISO/IEC 19775-1, 36.4.2.

  The origin for the children is in the center of the region. They are not hidden outside of
  it, but outside of the \a viewport. Elsewhere in a scene, this node is a group without a layout.
*/

/*!
  \var SoSFNode SoX3DLayoutGroup::layout
  The size and place of the region, as an SoX3DLayout. The region is as large as the one around
  it if this is \c NULL.
*/

/*!
  \var SoSFNode SoX3DLayoutGroup::viewport
  The part of the window the children are visible in, as an SoX3DViewport. The boundary is relative to
  the window, and not to the region.
*/

#include <Inventor/X3Dnodes/SoX3DLayoutGroup.h>

#include <Inventor/X3Dnodes/SoX3DViewport.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/misc/SoState.h>

#include "x3d/SoX3DLayoutElementP.h"
#include "x3d/SoX3DLayoutRegionP.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DLayoutGroup);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DLayoutGroup::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DLayoutGroup);
}

/*!
  Constructor.
*/
SoX3DLayoutGroup::SoX3DLayoutGroup(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DLayoutGroup);
  SO_X3D_ADD_FIELDS_LayoutGroup();
}

/*!
  Destructor.
*/
SoX3DLayoutGroup::~SoX3DLayoutGroup()
{
}

// Doc in parent
SbMatrix
SoX3DLayoutGroup::makeMatrix(SoState * state) const
{
  // This also sets the region for the groups in this one.
  if (!state || !SoX3DLayoutElement::get(state).haslayout) return SbMatrix::identity();
  return SoX3DLayoutRegion::apply(state, this->layout.getValue(), FALSE);
}

// Doc in parent
void
SoX3DLayoutGroup::applyMatrix(SoState * state)
{
  SoNode * node = this->viewport.getValue();
  if (node && node->isOfType(SoX3DViewport::getClassTypeId())) SoX3DLayoutElement::clip(state, static_cast<SoX3DViewport *>(node)->clipBoundary);
  inherited::applyMatrix(state);
}

// Doc in parent
void
SoX3DLayoutGroup::GLRenderBelowPath(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  {
    const SoX3DLayoutElement::Scissor scissor(state);
    SoX3DGroupingNode::GLRenderBelowPath(action);
  }
  state->pop();
}

// Doc in parent
void
SoX3DLayoutGroup::GLRenderInPath(SoGLRenderAction * action)
{
  if (action->getCurPathCode() != SoAction::IN_PATH) {
    this->GLRenderBelowPath(action);
    return;
  }
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  {
    const SoX3DLayoutElement::Scissor scissor(state);
    SoX3DGroupingNode::GLRenderInPath(action);
  }
  state->pop();
}

// Doc in parent
void
SoX3DLayoutGroup::getMatrix(SoGetMatrixAction * action)
{
  const SbMatrix matrix = this->makeMatrix(action->getState());
  action->getMatrix().multLeft(matrix);
  action->getInverse().multRight(matrix.inverse());
  SoX3DGroupingNode::getMatrix(action);
}

// Doc in parent
void
SoX3DLayoutGroup::rayPick(SoRayPickAction * action)
{
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  if (SoX3DLayoutElement::isPickInside(action)) SoX3DGroupingNode::rayPick(action);
  state->pop();
}

#endif // HAVE_X3D
