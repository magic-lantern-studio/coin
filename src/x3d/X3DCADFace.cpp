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
  \class SoX3DCADFace SoX3DCADFace.h Inventor/X3Dnodes/SoX3DCADFace.h
  \brief The SoX3DCADFace class is the X3D CADFace node.

  \ingroup coin_X3Dnodes

  The geometry of one face of a CAD part. The SoGroup methods which change the
  children, like addChild(), can not be used. Set \a shape instead. Render caching,
  bounding box caching and culling work as documented for SoSeparator. See ISO/IEC
  19775-1, 32.4.2.
*/

/*!
  \var SoSFNode SoX3DCADFace::metadata
  Information about the node.
*/

/*!
  \var SoSFVec3f SoX3DCADFace::bboxCenter
  Center of the bounding box given by the author of the scene. This is only a
  hint, which Coin does not use: it computes the actual bounding box.
*/

/*!
  \var SoSFVec3f SoX3DCADFace::bboxSize
  Size of the bounding box given by the author of the scene, see \a bboxCenter.
  The default value, (-1, -1, -1), means it is not specified.
*/

/*!
  \var SoSFString SoX3DCADFace::name
  The name of the face.
*/

/*!
  \var SoSFNode SoX3DCADFace::shape
  An SoX3DShape, or an SoX3DLOD or SoX3DTransform which contains shapes.
*/

#include <Inventor/X3Dnodes/SoX3DCADFace.h>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/misc/SoChildList.h>

#include "x3d/SoX3DChildListP.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DCADFaceP : public SoX3DChildList { };

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DCADFace);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DCADFace::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DCADFace);
}

/*!
  Constructor.
*/
SoX3DCADFace::SoX3DCADFace(void)
{
  PRIVATE(this) = new SoX3DCADFaceP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DCADFace);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DProductStructureChildNode();
  SO_X3D_ADD_FIELDS_CADFace();
}

/*!
  Destructor.
*/
SoX3DCADFace::~SoX3DCADFace()
{
  delete PRIVATE(this);
}

// Doc in parent
SoChildList *
SoX3DCADFace::getChildren(void) const
{
  if (!PRIVATE(this)->isValid()) {
    std::vector<SoNode *> nodes;
    if (this->shape.getValue()) nodes.push_back(this->shape.getValue());
    PRIVATE(this)->update(*SoGroup::children, nodes);
  }
  return SoGroup::children;
}

// SoSeparator uses SoGroup::children directly in the next four methods, so
// it must be up to date before they are called.

// Doc in parent
void
SoX3DCADFace::callback(SoCallbackAction * action)
{
  (void) this->getChildren();
  inherited::callback(action);
}

// Doc in parent
void
SoX3DCADFace::GLRenderBelowPath(SoGLRenderAction * action)
{
  (void) this->getChildren();
  inherited::GLRenderBelowPath(action);
}

// Doc in parent
void
SoX3DCADFace::GLRenderInPath(SoGLRenderAction * action)
{
  (void) this->getChildren();
  inherited::GLRenderInPath(action);
}

// Doc in parent
void
SoX3DCADFace::getMatrix(SoGetMatrixAction * action)
{
  (void) this->getChildren();
  inherited::getMatrix(action);
}

// SoGroup reads, writes, counts and copies its child list. Here the children
// are in fields, so use what SoNode does for its fields instead.

// Doc in parent
void
SoX3DCADFace::write(SoWriteAction * action)
{
  SoNode::write(action);
}

// Doc in parent
void
SoX3DCADFace::addWriteReference(SoOutput * out, SbBool isfromfield)
{
  SoNode::addWriteReference(out, isfromfield);
}

// Doc in parent
SbBool
SoX3DCADFace::readInstance(SoInput * in, unsigned short flags)
{
  const SbBool ok = SoNode::readInstance(in, flags);
  PRIVATE(this)->invalidate();
  return ok;
}

// Doc in parent
void
SoX3DCADFace::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  SoNode::copyContents(from, copyconnections);
  PRIVATE(this)->invalidate();
}

// Doc in parent
void
SoX3DCADFace::notify(SoNotList * list)
{
  // The children notify both the child list's parent, which is this node, and
  // the field. Only the latter is needed.
  if (PRIVATE(this)->isUpdating() || list->getLastRec()->getType() == SoNotRec::PARENT) return;

  SoField * field = list->getLastField();
  if (field == &this->shape) {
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
