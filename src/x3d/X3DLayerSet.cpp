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
  \class SoX3DLayerSet SoX3DLayerSet.h Inventor/X3Dnodes/SoX3DLayerSet.h
  \brief The SoX3DLayerSet class is the X3D LayerSet node.

  \ingroup coin_X3Dnodes

  The layers of a scene, which are drawn over each other. See ISO/IEC 19775-1, 35.4.2.

  It has to be a root node of the scene, and only the first one is used. In a file which is used
  by an SoX3DInline, it is ignored.

  Each layer has its own viewpoint, NavigationInfo node, background and fog, and its own
  sensors for the viewer. Lights are only for the layer they are in. Layers have the numbers 1, 2 and so
  on, and what is not in a layer has the number 0.

  The camera of the application is for the active layer. SoX3DScene::getCamera() returns
  one which follows the viewpoint of that. The others have cameras of their own, and a headlight if their
  NavigationInfo node has one. The bounding box of the scene is that of the active
  layer.

  Before a layer is drawn over another one, the depth buffer is cleared. So an application which
  also draws something else after the scene can only compare that with the last layer.

  What is picked is in the uppermost layer which has something at that place. A ray which the application
  has set itself, with SoRayPickAction::setRay(), is only for the active layer.
*/

/*!
  \var SoSFNode SoX3DLayerSet::metadata
  Information about the node.
*/

/*!
  \var SoSFInt32 SoX3DLayerSet::activeLayer
  The number of the layer the viewer moves in. Default value is 0.
*/

/*!
  \var SoMFNode SoX3DLayerSet::layers
  The layers, as SoX3DLayer or SoX3DLayoutLayer nodes.
*/

/*!
  \var SoMFInt32 SoX3DLayerSet::order
  The numbers of the layers which are drawn, starting with the lowest one. A number for which there
  is no layer is ignored. The default value is 0, so no layer is drawn without setting it.
*/

#include <Inventor/X3Dnodes/SoX3DLayerSet.h>

#include <vector>

#include <Inventor/actions/SoAudioRenderAction.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoHandleEventAction.h>
#include <Inventor/actions/SoRayPickAction.h>

#include "x3d/SoX3DChildListP.h"
#include "x3d/SoX3DLayersP.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DLayerSetP : public SoX3DChildList { };

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DLayerSet);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DLayerSet::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DLayerSet);
}

/*!
  Constructor.
*/
SoX3DLayerSet::SoX3DLayerSet(void)
{
  PRIVATE(this) = new SoX3DLayerSetP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DLayerSet);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_LayerSet();
}

/*!
  Destructor.
*/
SoX3DLayerSet::~SoX3DLayerSet()
{
  delete PRIVATE(this);
}

// Doc in parent
SoChildList *
SoX3DLayerSet::getChildren(void) const
{
  if (!PRIVATE(this)->isValid()) {
    std::vector<SoNode *> nodes(this->layers.getNum());
    for (size_t i = 0; i < nodes.size(); i++) nodes[i] = this->layers[int(i)];
    PRIVATE(this)->update(*SoGroup::children, nodes);
  }
  return SoGroup::children;
}

// The scene traverses one layer at a time, and sets the camera for it. Returns FALSE if that is
// not what is being done.
SbBool
SoX3DLayerSet::traverseCurrent(SoAction * action)
{
  SoChildList * children = this->getChildren();
  const SoX3DLayers::Current & current = SoX3DLayers::get();
  if (current.layerset != this) return FALSE;
  if (current.ordinal > 0 && current.ordinal <= children->getLength()) children->traverse(action, current.ordinal - 1);
  return TRUE;
}

// Without a scene around it, or if there are several of them, nothing is drawn or picked.

// Doc in parent
void
SoX3DLayerSet::callback(SoCallbackAction * action)
{
  (void) this->traverseCurrent(action);
}

// Doc in parent
void
SoX3DLayerSet::GLRenderBelowPath(SoGLRenderAction * action)
{
  (void) this->traverseCurrent(action);
}

// Doc in parent
void
SoX3DLayerSet::GLRenderInPath(SoGLRenderAction * action)
{
  (void) this->traverseCurrent(action);
}

// Doc in parent
void
SoX3DLayerSet::handleEvent(SoHandleEventAction * action)
{
  (void) this->traverseCurrent(action);
}

// Doc in parent
void
SoX3DLayerSet::rayPick(SoRayPickAction * action)
{
  (void) this->traverseCurrent(action);
}

// Doc in parent
void
SoX3DLayerSet::getBoundingBox(SoGetBoundingBoxAction * action)
{
  if (!this->traverseCurrent(action) && action->getCurPathCode() == SoAction::IN_PATH) this->getChildren()->traverse(action);
}

// Doc in parent
void
SoX3DLayerSet::doAction(SoAction * action)
{
  if (this->traverseCurrent(action)) return;
  SoChildList * children = this->getChildren();
  if (action->getCurPathCode() == SoAction::IN_PATH) {
    children->traverse(action);
    return;
  }
  for (int i = 0; i < children->getLength(); i++) {
    if (this->order.find(i + 1) >= 0) children->traverse(action, i);
  }
}

// Doc in parent
void
SoX3DLayerSet::audioRender(SoAudioRenderAction * action)
{
  SoX3DLayerSet::doAction(action);
}

// Doc in parent
void
SoX3DLayerSet::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoX3DLayerSet::doAction(action);
}

// Doc in parent
void
SoX3DLayerSet::getMatrix(SoGetMatrixAction * action)
{
  (void) this->getChildren();
  inherited::getMatrix(action);
}

// SoGroup reads, writes, counts and copies its child list. Here the children
// are in a field, so use what SoNode does for its fields instead.

// Doc in parent
void
SoX3DLayerSet::write(SoWriteAction * action)
{
  SoNode::write(action);
}

// Doc in parent
void
SoX3DLayerSet::addWriteReference(SoOutput * out, SbBool isfromfield)
{
  SoNode::addWriteReference(out, isfromfield);
}

// Doc in parent
SbBool
SoX3DLayerSet::readInstance(SoInput * in, unsigned short flags)
{
  const SbBool ok = SoNode::readInstance(in, flags);
  PRIVATE(this)->invalidate();
  return ok;
}

// Doc in parent
void
SoX3DLayerSet::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  SoNode::copyContents(from, copyconnections);
  PRIVATE(this)->invalidate();
}

// Doc in parent
void
SoX3DLayerSet::notify(SoNotList * list)
{
  // The children notify both the child list's parent, which is this node, and
  // the field. Only the latter is needed.
  if (PRIVATE(this)->isUpdating() || list->getLastRec()->getType() == SoNotRec::PARENT) return;

  SoField * field = list->getLastField();
  if (field == &this->layers) {
    PRIVATE(this)->invalidate();
    // Update the list right away, so that paths through this node are correct
    // when an action is applied to them. A connected field must not be
    // evaluated during notification.
    if (!field->isConnected()) (void) this->getChildren();
  }
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
