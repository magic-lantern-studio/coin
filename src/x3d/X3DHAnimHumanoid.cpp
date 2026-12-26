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
  \class SoX3DHAnimHumanoid SoX3DHAnimHumanoid.h Inventor/X3Dnodes/SoX3DHAnimHumanoid.h
  \brief The SoX3DHAnimHumanoid class is the X3D HAnimHumanoid node.

  \ingroup coin_X3Dnodes

  A figure with joints. See ISO/IEC 19775-1, 26.3.2, and ISO/IEC 19774.

  The body can consist of the shapes in the SoX3DHAnimSegment nodes of the \a skeleton, of a \a skin, or both. When the joints
  move, the points of the skin move with them. This does not change the fields of the nodes in \a skinCoord and \a skinNormal. All
  shapes which use these nodes get the new values, also if they are not in this node.
*/

/*!
  \var SoSFNode SoX3DHAnimHumanoid::metadata
  Information about the node.
*/

/*!
  \var SoSFVec3f SoX3DHAnimHumanoid::bboxCenter
  Center of the bounding box given by the author of the scene. This is only a
  hint, which Coin does not use: it computes the actual bounding box.
*/

/*!
  \var SoSFVec3f SoX3DHAnimHumanoid::bboxSize
  Size of the bounding box given by the author of the scene, see \a bboxCenter.
  The default value, (-1, -1, -1), means it is not specified.
*/

/*!
  \var SoSFVec3f SoX3DHAnimHumanoid::center
  The center of rotation and scaling.
*/

/*!
  \var SoMFString SoX3DHAnimHumanoid::info
  Information like "authorName=..." and "copyright=...".
*/

/*!
  \var SoMFNode SoX3DHAnimHumanoid::joints
  The SoX3DHAnimJoint nodes in \a skeleton, for applications. They are not drawn because of this field.
*/

/*!
  \var SoSFString SoX3DHAnimHumanoid::name
  The name of the humanoid.
*/

/*!
  \var SoSFRotation SoX3DHAnimHumanoid::rotation
  The rotation, done after scaling.
*/

/*!
  \var SoSFVec3f SoX3DHAnimHumanoid::scale
  The scale factors. They should be larger than 0.
*/

/*!
  \var SoSFRotation SoX3DHAnimHumanoid::scaleOrientation
  A rotation of the coordinate system in which scaling is done.
*/

/*!
  \var SoMFNode SoX3DHAnimHumanoid::segments
  The SoX3DHAnimSegment nodes in \a skeleton, see \a joints.
*/

/*!
  \var SoMFNode SoX3DHAnimHumanoid::sites
  The SoX3DHAnimSite nodes in \a skeleton, see \a joints.
*/

/*!
  \var SoMFNode SoX3DHAnimHumanoid::skeleton
  The SoX3DHAnimJoint node which contains the others. There can also be SoX3DHAnimSite nodes.
*/

/*!
  \var SoMFNode SoX3DHAnimHumanoid::skin
  Shapes for the skin, which use \a skinCoord and \a skinNormal.
*/

/*!
  \var SoSFNode SoX3DHAnimHumanoid::skinCoord
  The coordinates of the skin when no joint has moved.
*/

/*!
  \var SoSFNode SoX3DHAnimHumanoid::skinNormal
  The normals of the skin when no joint has moved.
*/

/*!
  \var SoSFVec3f SoX3DHAnimHumanoid::translation
  The distance to move, done after rotation.
*/

/*!
  \var SoSFString SoX3DHAnimHumanoid::version
  The version of ISO/IEC 19774 the humanoid is made for.
*/

/*!
  \var SoMFNode SoX3DHAnimHumanoid::viewpoints
  SoX3DHAnimSite nodes with viewpoints which move with the humanoid, but not with its joints.
*/

#include <Inventor/X3Dnodes/SoX3DHAnimHumanoid.h>

#include <map>
#include <set>
#include <vector>

#include <Inventor/SbMatrix.h>
#include <Inventor/SoPath.h>
#include <Inventor/X3Dnodes/SoX3DHAnimDisplacer.h>
#include <Inventor/X3Dnodes/SoX3DHAnimJoint.h>
#include <Inventor/X3Dnodes/SoX3DIndexedFaceSet.h>
#include <Inventor/actions/SoAudioRenderAction.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/actions/SoSearchAction.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/misc/SoState.h>

#include "x3d/SoX3DChildListP.h"
#include "x3d/SoX3DDeformerP.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DHAnimHumanoidP : public SoX3DDeformer {
public:
  SoX3DHAnimHumanoidP(const SoX3DHAnimHumanoid * node) : master(node), current(FALSE) { }

  SbBool deform(Vectors & coords) override;
  SbBool deformNormals(Vectors & normals) override;

  const SoX3DHAnimHumanoid * master;
  SoX3DChildList children;
  SbBool current; // whether the deformer has the nodes in the fields

private:
  // A joint, and how it is moved in the coordinate system of the humanoid.
  struct Joint {
    const SoX3DHAnimJoint * node;
    SbMatrix matrix;
  };
  std::vector<Joint> joints;

  void findJoints(void);
  void addJoints(const SoMFNode & nodes, const SbMatrix & matrix, std::set<const SoNode *> & found);
  std::vector<int> getNormalCoords(const int num) const;
};

#define PRIVATE(obj) ((obj)->pimpl)

void
SoX3DHAnimHumanoidP::addJoints(const SoMFNode & nodes, const SbMatrix & matrix, std::set<const SoNode *> & found)
{
  for (int i = 0; i < nodes.getNum(); i++) {
    const SoNode * node = nodes[i];
    if (!node || !node->isOfType(SoX3DHAnimJoint::getClassTypeId()) || !found.insert(node).second) continue;
    Joint joint;
    joint.node = static_cast<const SoX3DHAnimJoint *>(node);
    joint.matrix = joint.node->makeMatrix(NULL);
    joint.matrix.multRight(matrix);
    this->joints.push_back(joint);
    this->addJoints(joint.node->children, joint.matrix, found);
  }
}

void
SoX3DHAnimHumanoidP::findJoints(void)
{
  std::set<const SoNode *> found;
  this->joints.clear();
  this->addJoints(this->master->skeleton, SbMatrix::identity(), found);
}

// The weights of a point should have the sum 1. What is missing does not move.
SbBool
SoX3DHAnimHumanoidP::deform(Vectors & coords)
{
  this->findJoints();
  const Vectors original = coords;
  const SbMatrix identity = SbMatrix::identity();
  SbBool moved = FALSE;
  for (const Joint & joint : this->joints) {
    if (joint.matrix == identity) continue;
    const SoMFInt32 & index = joint.node->skinCoordIndex;
    const int num = SbMin(index.getNum(), joint.node->skinCoordWeight.getNum());
    for (int i = 0; i < num; i++) {
      if (index[i] < 0 || size_t(index[i]) >= coords.size()) continue;
      const SbVec3f & point = original[index[i]];
      SbVec3f place;
      joint.matrix.multVecMatrix(point, place);
      coords[index[i]] += (place - point) * joint.node->skinCoordWeight[i];
      moved = TRUE;
    }
  }
  // These are in the coordinate system of the joint, but are added to the skin as it is now.
  for (const Joint & joint : this->joints) {
    for (int i = 0; i < joint.node->displacers.getNum(); i++) {
      const SoNode * node = joint.node->displacers[i];
      if (!node || !node->isOfType(SoX3DHAnimDisplacer::getClassTypeId())) continue;
      const SoX3DHAnimDisplacer * displacer = static_cast<const SoX3DHAnimDisplacer *>(node);
      const float weight = displacer->weight.getValue();
      if (weight == 0.0f) continue;
      const int num = SbMin(displacer->coordIndex.getNum(), displacer->displacements.getNum());
      for (int j = 0; j < num; j++) {
        const int32_t index = displacer->coordIndex[j];
        if (index < 0 || size_t(index) >= coords.size()) continue;
        SbVec3f displacement;
        joint.matrix.multDirMatrix(displacer->displacements[j], displacement);
        coords[index] += displacement * weight;
        moved = TRUE;
      }
    }
  }
  return moved;
}

// Which point of the skin each normal is for. It is the one with the same index, unless a face set
// uses the normals in another way.
std::vector<int>
SoX3DHAnimHumanoidP::getNormalCoords(const int num) const
{
  std::vector<int> result(num, -1);
  SoSearchAction search;
  search.setType(SoX3DIndexedFaceSet::getClassTypeId());
  search.setInterest(SoSearchAction::ALL);
  for (int i = 0; i < this->master->skin.getNum(); i++) {
    if (!this->master->skin[i]) continue;
    search.apply(this->master->skin[i]);
    const SoPathList & paths = search.getPaths();
    for (int j = 0; j < paths.getLength(); j++) {
      const SoX3DIndexedFaceSet * faces = static_cast<const SoX3DIndexedFaceSet *>(paths[j]->getTail());
      if (faces->coord.getValue() != this->master->skinCoord.getValue() || faces->normal.getValue() != this->master->skinNormal.getValue()) continue;
      const SbBool pervertex = faces->normalPerVertex.getValue();
      const SoMFInt32 & index = faces->normalIndex;
      if (pervertex && index.getNum() == 0) continue;
      int face = 0;
      SbBool first = TRUE;
      for (int k = 0; k < faces->coordIndex.getNum(); k++) {
        const int32_t coord = faces->coordIndex[k];
        if (coord < 0) {
          face++;
          first = TRUE;
          continue;
        }
        int normal = -1;
        if (pervertex) normal = k < index.getNum() ? index[k] : -1;
        else if (first) normal = index.getNum() == 0 ? face : (face < index.getNum() ? index[face] : -1);
        first = FALSE;
        if (normal >= 0 && normal < num && result[normal] < 0) result[normal] = coord;
      }
    }
    search.reset();
    search.setType(SoX3DIndexedFaceSet::getClassTypeId());
    search.setInterest(SoSearchAction::ALL);
  }
  for (int i = 0; i < num; i++) if (result[i] < 0) result[i] = i;
  return result;
}

SbBool
SoX3DHAnimHumanoidP::deformNormals(Vectors & normals)
{
  this->findJoints();
  // The sum of the matrices for each point, without the translations.
  struct Linear { float m[3][3]; };
  std::map<int, Linear> points;
  const SbMatrix identity = SbMatrix::identity();
  for (const Joint & joint : this->joints) {
    if (joint.matrix == identity) continue;
    const SoMFInt32 & index = joint.node->skinCoordIndex;
    const int num = SbMin(index.getNum(), joint.node->skinCoordWeight.getNum());
    for (int i = 0; i < num; i++) {
      if (index[i] < 0) continue;
      const auto entry = points.insert(std::make_pair(int(index[i]), Linear()));
      Linear & sum = entry.first->second;
      for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 3; column++) {
          const float unit = row == column ? 1.0f : 0.0f;
          if (entry.second) sum.m[row][column] = unit;
          sum.m[row][column] += (joint.matrix[row][column] - unit) * joint.node->skinCoordWeight[i];
        }
      }
    }
  }
  if (points.empty()) return FALSE;

  const std::vector<int> coords = this->getNormalCoords(int(normals.size()));
  for (size_t i = 0; i < normals.size(); i++) {
    const auto point = points.find(coords[i]);
    if (point == points.end()) continue;
    // The cofactors, which are the inverse transpose except for the size and sign.
    const float (* m)[3] = point->second.m;
    const SbVec3f x(m[0]), y(m[1]), z(m[2]);
    const SbVec3f a = y.cross(z), b = z.cross(x), c = x.cross(y);
    SbVec3f normal = a * normals[i][0] + b * normals[i][1] + c * normals[i][2];
    if (x.dot(a) < 0.0f) normal = -normal;
    const float length = normal.length();
    if (length > 0.0f) normals[i] = normal / length;
  }
  return TRUE;
}

SO_NODE_SOURCE(SoX3DHAnimHumanoid);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DHAnimHumanoid::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DHAnimHumanoid);
}

/*!
  Constructor.
*/
SoX3DHAnimHumanoid::SoX3DHAnimHumanoid(void)
{
  PRIVATE(this) = new SoX3DHAnimHumanoidP(this);
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DHAnimHumanoid);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_HAnimHumanoid();
}

/*!
  Destructor.
*/
SoX3DHAnimHumanoid::~SoX3DHAnimHumanoid()
{
  // This causes notifications, as the coordinates get back their own values.
  SoX3DHAnimHumanoidP * deformer = PRIVATE(this);
  PRIVATE(this) = NULL;
  delete deformer;
}

SbMatrix
SoX3DHAnimHumanoid::makeMatrix(void) const
{
  SbMatrix matrix;
  matrix.setTransform(this->translation.getValue(), this->rotation.getValue(),
                      this->scale.getValue(), this->scaleOrientation.getValue(),
                      this->center.getValue());
  return matrix;
}

void
SoX3DHAnimHumanoid::applyMatrix(SoState * state)
{
  if (!state->isElementEnabled(SoModelMatrixElement::getClassStackIndex())) return;
  const SbMatrix matrix = this->makeMatrix();
  if (matrix != SbMatrix::identity()) SoModelMatrixElement::mult(state, this, matrix);
}

// Doc in parent
SoChildList *
SoX3DHAnimHumanoid::getChildren(void) const
{
  if (!PRIVATE(this)) return SoGroup::children; // it is being destroyed
  if (!PRIVATE(this)->children.isValid()) {
    std::vector<SoNode *> nodes;
    const SoMFNode * fields[] = { &this->skeleton, &this->viewpoints, &this->skin };
    for (const SoMFNode * field : fields) {
      for (int i = 0; i < field->getNum(); i++) nodes.push_back((*field)[i]);
    }
    PRIVATE(this)->children.update(*SoGroup::children, nodes);
    so_x3d_structure_version++;
  }
  // This is called before the skin is used.
  if (!PRIVATE(this)->current) {
    PRIVATE(this)->current = TRUE;
    PRIVATE(this)->setNodes(this->skinCoord.getValue(), this->skinNormal.getValue());
  }
  return SoGroup::children;
}

// Doc in parent
void
SoX3DHAnimHumanoid::doAction(SoAction * action)
{
  (void) this->getChildren();
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::doAction(action);
  state->pop();
}

// Doc in parent
void
SoX3DHAnimHumanoid::callback(SoCallbackAction * action)
{
  (void) this->getChildren();
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::callback(action);
  state->pop();
}

// Doc in parent
void
SoX3DHAnimHumanoid::getBoundingBox(SoGetBoundingBoxAction * action)
{
  (void) this->getChildren();
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::getBoundingBox(action);
  state->pop();
}

// Doc in parent
void
SoX3DHAnimHumanoid::rayPick(SoRayPickAction * action)
{
  (void) this->getChildren();
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::rayPick(action);
  state->pop();
}

// Doc in parent
void
SoX3DHAnimHumanoid::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  (void) this->getChildren();
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::getPrimitiveCount(action);
  state->pop();
}

// Doc in parent
void
SoX3DHAnimHumanoid::audioRender(SoAudioRenderAction * action)
{
  (void) this->getChildren();
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::audioRender(action);
  state->pop();
}

// Doc in parent
void
SoX3DHAnimHumanoid::GLRenderBelowPath(SoGLRenderAction * action)
{
  (void) this->getChildren();
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::GLRenderBelowPath(action);
  state->pop();
}

// Doc in parent
void
SoX3DHAnimHumanoid::GLRenderInPath(SoGLRenderAction * action)
{
  // The parent class calls GLRenderBelowPath() at the end of the path, which
  // applies the matrix itself.
  if (action->getCurPathCode() != SoAction::IN_PATH) {
    this->GLRenderBelowPath(action);
    return;
  }
  (void) this->getChildren();
  SoState * state = action->getState();
  state->push();
  this->applyMatrix(state);
  inherited::GLRenderInPath(action);
  state->pop();
}

// Doc in parent
void
SoX3DHAnimHumanoid::getMatrix(SoGetMatrixAction * action)
{
  (void) this->getChildren();
  const SbMatrix matrix = this->makeMatrix();
  action->getMatrix().multLeft(matrix);
  action->getInverse().multRight(matrix.inverse());
  inherited::getMatrix(action);
}

// SoGroup reads, writes, counts and copies its child list. Here the children
// are in fields, so use what SoNode does for its fields instead.

// Doc in parent
void
SoX3DHAnimHumanoid::write(SoWriteAction * action)
{
  SoNode::write(action);
}

// Doc in parent
void
SoX3DHAnimHumanoid::addWriteReference(SoOutput * out, SbBool isfromfield)
{
  SoNode::addWriteReference(out, isfromfield);
}

// Doc in parent
SbBool
SoX3DHAnimHumanoid::readInstance(SoInput * in, unsigned short flags)
{
  const SbBool ok = SoNode::readInstance(in, flags);
  PRIVATE(this)->children.invalidate();
  PRIVATE(this)->current = FALSE;
  if (!this->skinCoord.isConnected() && !this->skinNormal.isConnected() && !this->skeleton.isConnected() &&
      !this->skin.isConnected() && !this->viewpoints.isConnected()) (void) this->getChildren();
  return ok;
}

// Doc in parent
void
SoX3DHAnimHumanoid::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  SoNode::copyContents(from, copyconnections);
  PRIVATE(this)->children.invalidate();
  PRIVATE(this)->current = FALSE;
}

// Doc in parent
void
SoX3DHAnimHumanoid::notify(SoNotList * list)
{
  if (!PRIVATE(this)) { // it is being destroyed
    inherited::notify(list);
    return;
  }
  // The children notify both the child list's parent, which is this node, and
  // the field. Only the latter is needed.
  if (PRIVATE(this)->children.isUpdating() || list->getLastRec()->getType() == SoNotRec::PARENT) return;

  const SoField * field = list->getLastField();
  // Whether it is the field which changes, and not a node in it.
  const SbBool own = field && (field->isConnected() || list->getLastRec()->getPrevious() == NULL);
  // The same nodes are in the skeleton.
  if (!own && (field == &this->joints || field == &this->segments || field == &this->sites)) return;

  if (own && (field == &this->skeleton || field == &this->viewpoints || field == &this->skin)) PRIVATE(this)->children.invalidate();
  if (own && (field == &this->skinCoord || field == &this->skinNormal)) PRIVATE(this)->current = FALSE;
  // Update the list right away, so that paths through this node are correct
  // when an action is applied to them. A connected field must not be
  // evaluated during notification.
  if (!this->skeleton.isConnected() && !this->viewpoints.isConnected() && !this->skin.isConnected() &&
      !this->skinCoord.isConnected() && !this->skinNormal.isConnected()) (void) this->getChildren();
  if (field == &this->skeleton || field == &this->skinCoord || field == &this->skinNormal || (own && field == &this->skin)) {
    PRIVATE(this)->invalidate();
  }
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
