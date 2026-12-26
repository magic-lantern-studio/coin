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
