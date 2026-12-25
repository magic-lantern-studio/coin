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
  \class SoX3DScene SoX3DScene.h Inventor/X3Dnodes/SoX3DScene.h
  \brief The SoX3DScene class is the top node of an X3D scene.

  \ingroup coin_X3Dnodes

  This is what SoX3DDB::readAll() returns, and SoDB::readAll() for X3D files. It
  is a separator with the root nodes of the scene as its children, and has the
  information from the header of the file. It also does what concerns all of the
  scene: which viewpoint, navigation information and background are bound, and
  lights with \c global set to \c TRUE.

  There is no camera in the scene, since it would replace the one of the
  application. An application which wants to show the viewpoints of the scene can
  use getCamera():

  \code
  SoX3DScene * scene = SoX3DDB::readAll(&in);
  SoSeparator * root = new SoSeparator;
  root->addChild(scene->getCamera());
  root->addChild(scene);
  \endcode
*/

#include <Inventor/X3Dnodes/SoX3DScene.h>

#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include <Inventor/SbMatrix.h>
#include <Inventor/SbName.h>
#include <Inventor/SbString.h>
#include <Inventor/SbViewportRegion.h>
#include <Inventor/SbXfBox3f.h>
#include <Inventor/SoPath.h>
#include <Inventor/X3Dnodes/SoX3DAnchor.h>
#include <Inventor/X3Dnodes/SoX3DBackgroundNode.h>
#include <Inventor/X3Dnodes/SoX3DCADLayer.h>
#include <Inventor/X3Dnodes/SoX3DCamera.h>
#include <Inventor/X3Dnodes/SoX3DChildrenNode.h>
#include <Inventor/X3Dnodes/SoX3DClipPlane.h>
#include <Inventor/X3Dnodes/SoX3DCollision.h>
#include <Inventor/X3Dnodes/SoX3DEnvironmentalSensorNode.h>
#include <Inventor/X3Dnodes/SoX3DFog.h>
#include <Inventor/X3Dnodes/SoX3DInline.h>
#include <Inventor/X3Dnodes/SoX3DKeyDeviceSensorNode.h>
#include <Inventor/X3Dnodes/SoX3DLineGeometryNode.h>
#include <Inventor/X3Dnodes/SoX3DLocalFog.h>
#include <Inventor/X3Dnodes/SoX3DNavigationInfo.h>
#include <Inventor/X3Dnodes/SoX3DPointingDeviceSensorNode.h>
#include <Inventor/X3Dnodes/SoX3DScript.h>
#include <Inventor/X3Dnodes/SoX3DSelectorNode.h>
#include <Inventor/X3Dnodes/SoX3DSound.h>
#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>
#include <Inventor/X3Dnodes/SoX3DTransformSensor.h>
#include <Inventor/X3Dnodes/SoX3DPickSensorNode.h>
#include <Inventor/X3Dnodes/SoX3DPickableGroup.h>
#include <Inventor/X3Dnodes/SoX3DViewpoint.h>
#include <Inventor/SoPickedPoint.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoHandleEventAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/elements/SoEnvironmentElement.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoProjectionMatrixElement.h>
#include <Inventor/elements/SoViewingMatrixElement.h>
#include <Inventor/events/SoKeyboardEvent.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFVec3f.h>
#include <Inventor/lists/SoPickedPointList.h>
#include <Inventor/misc/SoChildList.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/sensors/SoOneShotSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DCubeMapsP.h"
#include "x3d/SoX3DBindingStackP.h"
#include "x3d/SoX3DChildListP.h"
#include "x3d/SoX3DCollisionActionP.h"
#include "x3d/SoX3DContextP.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DNodeRefP.h"
#include "x3d/SoX3DPickQueryP.h"
#include "x3d/SoX3DPickerP.h"
#include "x3d/SoX3DPointerP.h"
#include "x3d/SoX3DViewP.h"

class SoX3DSceneP {
public:
  // The way to a node from the scene, as child indices.
  typedef std::vector<int> Chain;

  enum { VIEWPOINT, NAVIGATIONINFO, BACKGROUND, FOG, NUM_KINDS };

  // More than this is not useful, as OpenGL has few lights.
  static const size_t MAXLIGHTS = 256;
  // How many places all of the environmental sensors and collision nodes can be in.
  static const size_t MAXINSTANCES = 10000;

  SoX3DSceneP(SoX3DScene * scene)
    : master(scene), sensor(syncCB, this), dirty(TRUE), syncing(FALSE), structureversion(0),
      camera(NULL), lastviewpoint(NULL), lastangle(0.0f), lastextent(0.0f, 0.0f, 0.0f, 0.0f), haspointing(FALSE), hasposition(FALSE), hasview(FALSE), numinstances(0)
  {
    this->view.hasprevious = FALSE;
    this->context.reset(new SoX3DContext);
    this->context->scene = scene;
    this->context->library.reset(new SoX3DLibrary);
  }

  static void syncCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    static_cast<SoX3DSceneP *>(closure)->sync();
    static_cast<SoX3DSceneP *>(closure)->updateSensors();
    static_cast<SoX3DSceneP *>(closure)->updatePickSensors();
  }
  void sync(void);
  void collect(void);
  SbBool collect(SoNode * node);
  void collectKept(SoX3DSceneP & destination) const;
  void updateCamera(void);
  SbMatrix getMatrix(const Chain & chain) const;
  SbBool findNode(SoNode * node, const SoNode * wanted, Chain & chain, std::set<const SoNode *> & without, std::vector<Chain> & found) const;
  const std::vector<Chain> & findTarget(const SoNode * target);
  void setTarget(SoX3DTransformSensor * sensor);
  SbBool isUsed(const Chain & chain) const;
  template <class Action> void addScoped(Action * action, void (SoNode::*method)(Action *));
  void renderBackground(SoGLRenderAction * action);
  void applyFog(SoState * state);
  SbBool isCollidable(const Chain & chain) const;
  SbBool isColliding(SoX3DCollision * node, const Chain & chain, const SbVec3f & start, const SbVec3f & end) const;
  void updateCollisions(const SbVec3f & position, const SbTime & now);
  void setView(SoState * state);
  void updateSensors(void);
  void findObjects(SoX3DPickSensorNode * picksensor, const std::vector<Chain> & places, SoX3DPickQuery & query);
  void updatePickSensors(void);
  SbBool handleKey(SoHandleEventAction * action);

  struct Component { SbString name; int level; };
  struct Meta { SbString name, content; };
  struct Unit { SbString category, name; double factor; };

  SoX3DScene * master;
  SbString version, profile;
  std::vector<Component> components;
  std::vector<Meta> meta;
  std::vector<Unit> units;
  std::shared_ptr<SoX3DContext> context;
  std::map<std::string, SoNode *> names; // these have a reference
  std::set<SoX3DScript *> scripts;       // but these remove themselves
  std::vector<std::shared_ptr<SoX3DContext> > contexts; // of scenes which do not exist any more
  SoX3DScene * moveScripts(void);
  std::vector<SoNode *> kept; // nodes of prototypes which are not in the scene, also with a reference
  std::map<std::string, SoX3DNodeRef> exports; // and these
  std::vector<SoX3DImportRoute> importroutes; // and these

  SoOneShotSensor sensor;
  SbBool dirty; // nodes have been added or removed
  SbBool syncing;
  unsigned int structureversion;

  // What collect() finds. The nodes are part of the scene, so they are not
  // destroyed without a notification.
  std::vector<SoX3DBindableNode *> bindables[NUM_KINDS];
  std::map<const SoNode *, Chain> chains; // to the first instance of those
  std::map<const SoNode *, std::vector<Chain> > targets; // to all instances of the objects some sensors are for
  std::vector<std::pair<SoNode *, Chain> > lights;
  std::vector<SoNode *> scoped; // clip planes and fog which are root nodes, and so for all of the scene
  std::set<const SoNode *> single; // groups which only have to be searched once
  std::vector<SoX3DKeyDeviceSensorNode *> keysensors;
  Chain current;

  SoX3DBindingStack stacks[NUM_KINDS];

  SoX3DCamera * camera;
  const SoX3DBindableNode * lastviewpoint;
  SbVec3f lastposition; // of the viewpoint
  SbRotation lastorientation;
  float lastangle;
  SbVec4f lastextent;

  SoX3DPointer pointer;
  SbBool haspointing; // whether there are nodes which need it

  typedef std::map<SoX3DEnvironmentalSensorNode *, std::vector<Chain> > EnvironmentalSensors;
  EnvironmentalSensors environmental;
  std::map<SoX3DCollision *, std::vector<Chain> > collisions;
  std::set<SoX3DSound *> sounds; // these have a reference
  std::set<SoX3DSound *> foundsounds;
  SbBool hasposition;
  SbVec3f lastviewer; // the position of the previous view
  std::set<SoX3DEnvironmentalSensorNode *> updated; // these have a reference
  typedef std::map<SoX3DPickSensorNode *, std::vector<Chain> > PickSensors;
  PickSensors picksensors;
  std::set<SoX3DPickSensorNode *> updatedpicksensors; // these have a reference
  SoX3DPicker picker;
  SoX3DView view;
  SbBool hasview; // it has been rendered
  size_t numinstances;
};

#define PRIVATE(obj) ((obj)->pimpl)
#define PUBLIC(obj) ((obj)->master)

SO_NODE_SOURCE(SoX3DScene);

// Returns whether there is something below the node for which all of the places it
// is in matter.
SbBool
SoX3DSceneP::collect(SoNode * node)
{
  // Most nodes are not interesting, and this skips what is used several times.
  // It also keeps the time linear if groups use the same groups again and again.
  if (this->single.count(node)) return FALSE;

  if (node->isOfType(SoX3DBindableNode::getClassTypeId())) {
    int kind = -1;
    if (node->isOfType(SoX3DViewpointNode::getClassTypeId())) kind = VIEWPOINT;
    else if (node->isOfType(SoX3DNavigationInfo::getClassTypeId())) kind = NAVIGATIONINFO;
    else if (node->isOfType(SoX3DBackgroundNode::getClassTypeId())) kind = BACKGROUND;
    else if (node->isOfType(SoX3DFog::getClassTypeId())) kind = FOG;
    if (kind >= 0 && this->chains.insert(std::make_pair(node, this->current)).second) {
      this->bindables[kind].push_back(static_cast<SoX3DBindableNode *>(node));
    }
    return FALSE;
  }
  if (node->isOfType(SoX3DClipPlane::getClassTypeId()) || node->isOfType(SoX3DLocalFog::getClassTypeId())) {
    if (this->current.size() == 1) this->scoped.push_back(node);
    return FALSE;
  }
  if (SoX3DTypeInfo::conformsTo(node->getTypeId(), "X3DLightNode")) {
    if (this->lights.size() < MAXLIGHTS) this->lights.push_back(std::make_pair(node, this->current));
    return this->lights.size() < MAXLIGHTS;
  }
  if (node->isOfType(SoX3DEnvironmentalSensorNode::getClassTypeId())) {
    if (this->numinstances >= MAXINSTANCES) return FALSE;
    this->environmental[static_cast<SoX3DEnvironmentalSensorNode *>(node)].push_back(this->current);
    this->numinstances++;
    return TRUE;
  }
  if (node->isOfType(SoX3DPickSensorNode::getClassTypeId())) {
    if (this->numinstances >= MAXINSTANCES) return FALSE;
    this->picksensors[static_cast<SoX3DPickSensorNode *>(node)].push_back(this->current);
    this->numinstances++;
    return TRUE;
  }
  if (node->isOfType(SoX3DInline::getClassTypeId())) {
    SoX3DInline * inlinenode = static_cast<SoX3DInline *>(node);
    inlinenode->update();
    if (inlinenode->getScene()) inlinenode->getScene()->pimpl->collectKept(*this);
  }
  if (node->isOfType(SoX3DKeyDeviceSensorNode::getClassTypeId())) {
    this->keysensors.push_back(static_cast<SoX3DKeyDeviceSensorNode *>(node));
    this->single.insert(node);
    return FALSE;
  }
  if (node->isOfType(SoX3DPointingDeviceSensorNode::getClassTypeId()) ||
      node->isOfType(SoX3DAnchor::getClassTypeId())) this->haspointing = TRUE;
  if (node->isOfType(SoX3DSound::getClassTypeId())) this->foundsounds.insert(static_cast<SoX3DSound *>(node));
  if (!node->isOfType(SoGroup::getClassTypeId())) return FALSE;

  SbBool several = FALSE;
  if (node->isOfType(SoX3DCollision::getClassTypeId()) && this->numinstances < MAXINSTANCES) {
    this->collisions[static_cast<SoX3DCollision *>(node)].push_back(this->current);
    this->numinstances++;
    several = TRUE;
  }
  const SoChildList * children = node->getChildren();
  for (int i = 0; children && i < children->getLength(); i++) {
    this->current.push_back(i);
    if (this->collect((*children)[i])) several = TRUE;
    this->current.pop_back();
  }
  if (!several) this->single.insert(node);
  return several;
}

// Key sensors do not have to be in the scene.
void
SoX3DSceneP::collectKept(SoX3DSceneP & destination) const
{
  for (size_t i = 0; i < this->kept.size(); i++) {
    if (this->kept[i]->isOfType(SoX3DKeyDeviceSensorNode::getClassTypeId())) (void) destination.collect(this->kept[i]);
  }
}

void
SoX3DSceneP::collect(void)
{
  for (int i = 0; i < NUM_KINDS; i++) this->bindables[i].clear();
  this->chains.clear();
  this->targets.clear();
  this->lights.clear();
  this->scoped.clear();
  this->keysensors.clear();
  this->environmental.clear();
  this->picksensors.clear();
  this->collisions.clear();
  this->numinstances = 0;
  this->haspointing = FALSE;
  this->single.clear();
  this->current.clear();
  (void) this->collect(PUBLIC(this));
  this->collectKept(*this);
  this->single.clear();

  // Those which have been removed are not traversed any more, and must stop.
  std::set<SoX3DSound *>::const_iterator it;
  for (it = this->foundsounds.begin(); it != this->foundsounds.end(); ++it) (*it)->ref();
  this->sounds.swap(this->foundsounds);
  for (it = this->foundsounds.begin(); it != this->foundsounds.end(); ++it) {
    if (!this->sounds.count(*it)) (*it)->stopPlaying();
    (*it)->unref();
  }
  this->foundsounds.clear();
}

// Brings what depends on the contents of the scene up to date.
void
SoX3DSceneP::sync(void)
{
  if (this->syncing) return;
  this->syncing = TRUE;
  if (this->dirty) {
    this->dirty = FALSE;
    this->structureversion = so_x3d_structure_version;
    this->collect();
    for (int i = 0; i < NUM_KINDS; i++) this->stacks[i].setNodes(this->bindables[i]);
  }
  if (this->camera) this->updateCamera();
  this->syncing = FALSE;
}

SbMatrix
SoX3DSceneP::getMatrix(const Chain & chain) const
{
  SoPath * path = new SoPath(PUBLIC(this));
  path->ref();
  for (size_t i = 0; i < chain.size(); i++) path->append(chain[i]);
  SoGetMatrixAction action(SbViewportRegion(100, 100));
  action.apply(path);
  path->unref();
  return action.getMatrix();
}

// The camera is set to a viewpoint when that is bound, and then moves with it.
void
SoX3DSceneP::updateCamera(void)
{
  SoX3DViewpointNode * viewpoint =
    static_cast<SoX3DViewpointNode *>(this->stacks[VIEWPOINT].getBound());
  SoX3DCamera * wanted = new SoX3DCamera;
  wanted->ref();
  if (viewpoint) viewpoint->setupCamera(wanted, this->getMatrix(this->chains[viewpoint]));
  else {
    // The standard has one at 0 0 10 for scenes without viewpoints.
    SoX3DViewpoint * standard = new SoX3DViewpoint;
    standard->ref();
    standard->setupCamera(wanted, SbMatrix::identity());
    standard->unref();
  }
  const SbVec3f position = wanted->position.getValue();
  const SbRotation orientation = wanted->orientation.getValue();
  const SbBool isnew = viewpoint != this->lastviewpoint;
  if (isnew && (!viewpoint || viewpoint->jump.getValue())) {
    this->camera->position = position;
    this->camera->orientation = orientation;
    this->camera->focalDistance = wanted->focalDistance.getValue();
    this->camera->heightAngle = wanted->heightAngle.getValue();
    this->camera->orthographic = wanted->orthographic.getValue();
    this->camera->extent = wanted->extent.getValue();
  }
  else if (!isnew && (position != this->lastposition || orientation != this->lastorientation)) {
    // Keep how the user has moved away from the viewpoint.
    const SbRotation inverse = this->lastorientation.inverse();
    SbVec3f offset;
    inverse.multVec(this->camera->position.getValue() - this->lastposition, offset);
    orientation.multVec(offset, offset);
    this->camera->position = position + offset;
    this->camera->orientation = this->camera->orientation.getValue() * inverse * orientation;
  }
  if (!isnew) {
    // The field of view can be animated also.
    if (wanted->heightAngle.getValue() != this->lastangle) this->camera->heightAngle = wanted->heightAngle.getValue();
    if (wanted->extent.getValue() != this->lastextent) this->camera->extent = wanted->extent.getValue();
  }
  this->lastangle = wanted->heightAngle.getValue();
  this->lastextent = wanted->extent.getValue();
  this->lastviewpoint = viewpoint;
  this->lastposition = position;
  this->lastorientation = orientation;
  wanted->unref();
}

// Whether a node is not in a part of a switch, LOD or layer which is not used.
SbBool
SoX3DSceneP::isUsed(const Chain & chain) const
{
  const SoNode * node = PUBLIC(this);
  for (size_t i = 0; i < chain.size(); i++) {
    if (node->isOfType(SoX3DSelectorNode::getClassTypeId()) &&
        static_cast<const SoX3DSelectorNode *>(node)->getCurrentChoice() != chain[i]) return FALSE;
    if (node->isOfType(SoX3DCADLayer::getClassTypeId()) &&
        !static_cast<const SoX3DCADLayer *>(node)->isChildVisible(chain[i])) return FALSE;
    node = (*node->getChildren())[chain[i]];
  }
  return TRUE;
}

// Adds the clip planes and lights for all of the scene: those which are root nodes,
// and lights which are global. They do nothing when they are traversed later.
template <class Action> void
SoX3DSceneP::addScoped(Action * action, void (SoNode::*method)(Action *))
{
  SoState * state = action->getState();
  for (size_t i = 0; i < this->scoped.size(); i++) (this->scoped[i]->*method)(action);
  for (size_t i = 0; i < this->lights.size(); i++) {
    SoNode * light = this->lights[i].first;
    const Chain & chain = this->lights[i].second;
    if (chain.size() > 1) {
      const SoField * global = light->getField("global");
      if (!global || !static_cast<const SoSFBool *>(global)->getValue()) continue;
    }
    if (!this->isUsed(chain)) continue;
    const SbMatrix old = SoModelMatrixElement::get(state);
    SoModelMatrixElement::mult(state, light, this->getMatrix(chain));
    (light->*method)(action);
    SoModelMatrixElement::set(state, PUBLIC(this), old);
  }
}

void
SoX3DSceneP::renderBackground(SoGLRenderAction * action)
{
  SoX3DBackgroundNode * background =
    static_cast<SoX3DBackgroundNode *>(this->stacks[BACKGROUND].getBound());
  // Transparent objects are rendered later, when it has already been drawn.
  if (!background || action->isRenderingDelayedPaths() || action->isRenderingTranspPaths()) return;
  SoState * state = action->getState();
  state->push();
  const SbMatrix scenematrix = SoModelMatrixElement::get(state);
  SoModelMatrixElement::mult(state, background, this->getMatrix(this->chains[background]));
  // Clip planes are also for the background.
  SoNode * node = PUBLIC(this);
  const Chain & chain = this->chains[background];
  const SbMatrix model = SoModelMatrixElement::get(state);
  for (size_t i = 0; i < chain.size(); i++) {
    const SoChildList * children = node->getChildren();
    SbBool found = FALSE;
    for (int j = 0; j < children->getLength(); j++) {
      if (!(*children)[j]->isOfType(SoX3DClipPlane::getClassTypeId())) continue;
      if (!found) {
        SoModelMatrixElement::set(state, background,
                                  this->getMatrix(Chain(chain.begin(), chain.begin() + (i + 1))) * scenematrix);
        found = TRUE;
      }
      (*children)[j]->GLRender(action);
    }
    node = (*children)[chain[i]];
  }
  SoModelMatrixElement::set(state, background, model);
  SoX3DClipPlane::setInfinite(state, TRUE);
  background->render(action);
  SoX3DClipPlane::setInfinite(state, FALSE);
  state->pop();
}

// Sets the fog for everything except the background.
void
SoX3DSceneP::applyFog(SoState * state)
{
  SoX3DFog * fog = static_cast<SoX3DFog *>(this->stacks[FOG].getBound());
  if (!fog || !state->isElementEnabled(SoEnvironmentElement::getClassStackIndex())) return;
  const SbMatrix matrix = this->getMatrix(this->chains[fog]) * SoModelMatrixElement::get(state);
  fog->apply(state, std::cbrt(std::fabs(matrix.det3())));
}

// Whether no other collision node above prevents that this one is used.
SbBool
SoX3DSceneP::isCollidable(const Chain & chain) const
{
  const SoNode * node = PUBLIC(this);
  for (size_t i = 0; i < chain.size(); i++) {
    if (node->isOfType(SoX3DCollision::getClassTypeId())) {
      const SoX3DCollision * collision = static_cast<const SoX3DCollision *>(node);
      if (!collision->enabled.getValue() || collision->proxy.getValue()) return FALSE;
    }
    node = (*node->getChildren())[chain[i]];
  }
  return this->isUsed(chain);
}

// Whether there is something in the node between two points in the scene.
SbBool
SoX3DSceneP::isColliding(SoX3DCollision * node, const Chain & chain, const SbVec3f & start, const SbVec3f & end) const
{
  const SbMatrix matrix = this->getMatrix(chain);
  if (matrix.det4() == 0.0f) return FALSE;
  const SbMatrix inverse = matrix.inverse();
  SbVec3f from, to;
  inverse.multVecMatrix(start, from);
  inverse.multVecMatrix(end, to);
  const SbVec3f direction = to - from;
  const float length = direction.length();
  if (!(length > 0.0f)) return FALSE;

  SoX3DCollisionAction action(SbViewportRegion(100, 100));
  action.setPickAll(TRUE);
  action.setRay(from, direction / length, 0.0f, length);
  action.apply(node);
  const SoPickedPointList & points = action.getPickedPointList();
  for (int i = 0; i < points.getLength(); i++) {
    if (!points[i]->getPath()->getTail()->isOfType(SoX3DLineGeometryNode::getClassTypeId())) return TRUE;
  }
  return FALSE;
}

void
SoX3DSceneP::updateCollisions(const SbVec3f & position, const SbTime & now)
{
  this->sync(); // other events may have changed the scene
  if (this->collisions.empty()) return;
  const SbVec3f move = position - this->lastviewer;
  const float distance = move.length();
  if (this->hasposition && distance < 1e-6f) return; // it has only turned
  const SbBool known = this->hasposition;
  this->hasposition = TRUE;
  const SbVec3f previous = this->lastviewer;
  this->lastviewer = position;
  if (!known) return;

  SoX3DNavigationInfo * info = static_cast<SoX3DNavigationInfo *>(this->stacks[NAVIGATIONINFO].getBound());
  const float size = info && info->avatarSize.getNum() ? info->avatarSize[0] : 0.25f;
  // After a while it is more likely that the viewer was moved to another place.
  const SbVec3f start = this->view.hasprevious ? previous : position;
  const SbVec3f end = position + move * (size / distance);

  std::vector<std::pair<SoX3DCollision *, SbBool> > updates;
  std::map<SoX3DCollision *, std::vector<Chain> >::const_iterator it;
  for (it = this->collisions.begin(); it != this->collisions.end(); ++it) {
    SbBool colliding = FALSE;
    for (size_t i = 0; i < it->second.size() && !colliding && it->first->enabled.getValue(); i++) {
      colliding = this->isCollidable(it->second[i]) && this->isColliding(it->first, it->second[i], start, end);
    }
    updates.push_back(std::make_pair(it->first, colliding));
  }
  // The events can change the scene, but not before they are all sent.
  const SoX3DEvents::Scope scope(now);
  for (size_t i = 0; i < updates.size(); i++) updates[i].first->setColliding(updates[i].second, now);
}

// Stores the view the scene is rendered with, and has the sensors updated if it is
// another one. They can not send events while it is being rendered.
void
SoX3DSceneP::setView(SoState * state)
{
  if (this->environmental.empty() && this->collisions.empty()) return;
  const SbMatrix toworld = SoModelMatrixElement::get(state);
  const SbMatrix toeye = toworld * SoViewingMatrixElement::get(state);
  const SbMatrix toclip = toeye * SoProjectionMatrixElement::get(state);
  if (this->hasview && toclip == this->view.scenetoclip) return;
  if (toeye.det4() == 0.0f) return;
  this->view.scenetoclip = toclip;
  this->view.cameratoscene = toeye.inverse();
  this->hasview = TRUE;
  this->sensor.schedule();
}

// Finds the ways to all instances of a node, but not more than MAXINSTANCES. Returns whether
// there are any. Nodes without one are only searched once.
SbBool
SoX3DSceneP::findNode(SoNode * node, const SoNode * wanted, Chain & chain, std::set<const SoNode *> & without, std::vector<Chain> & found) const
{
  if (node == wanted) {
    found.push_back(chain);
    return TRUE;
  }
  // This also ends loops, as a node is in the set while it is searched.
  if (!node->isOfType(SoGroup::getClassTypeId()) || !without.insert(node).second) return FALSE;
  const SoChildList * children = node->getChildren();
  SbBool result = FALSE;
  for (int i = 0; children && i < children->getLength() && found.size() < MAXINSTANCES; i++) {
    chain.push_back(i);
    if (this->findNode((*children)[i], wanted, chain, without, found)) result = TRUE;
    chain.pop_back();
  }
  if (result) without.erase(node);
  return result;
}

const std::vector<SoX3DSceneP::Chain> &
SoX3DSceneP::findTarget(const SoNode * target)
{
  const std::map<const SoNode *, std::vector<Chain> >::const_iterator it = this->targets.find(target);
  if (it != this->targets.end()) return it->second;
  std::vector<Chain> & found = this->targets[target];
  std::set<const SoNode *> without;
  Chain chain;
  (void) this->findNode(PUBLIC(this), target, chain, without, found);
  return found;
}

void
SoX3DSceneP::setTarget(SoX3DTransformSensor * transformsensor)
{
  const SoNode * target = transformsensor->targetObject.getValue();
  if (!target || this->findTarget(target).empty()) {
    transformsensor->setTarget(NULL, SbMatrix::identity());
    return;
  }
  const Chain & chain = this->findTarget(target)[0];
  const SbMatrix matrix = this->getMatrix(chain);
  SoPath * path = new SoPath(PUBLIC(this));
  path->ref();
  for (size_t i = 0; i < chain.size(); i++) path->append(chain[i]);
  SoGetBoundingBoxAction action(SbViewportRegion(100, 100));
  action.apply(path);
  path->unref();
  SbXfBox3f box = action.getXfBoundingBox();
  if (box.isEmpty()) {
    // An object without a shape still has a position.
    SbVec3f origin;
    matrix.multVecMatrix(SbVec3f(0.0f, 0.0f, 0.0f), origin);
    box = SbXfBox3f(origin, origin);
  }
  transformsensor->setTarget(&box, matrix);
}

void
SoX3DSceneP::updateSensors(void)
{
  if (!this->hasview) return;
  const SbTime now = SbTime::getTimeOfDay();
  this->view.hasprevious = this->view.hasprevious && now - this->view.time < SbTime(0.25);
  this->view.previoustime = this->view.time;
  this->view.time = now;
  this->view.hascenter = FALSE;
  SoX3DNavigationInfo * info = static_cast<SoX3DNavigationInfo *>(this->stacks[NAVIGATIONINFO].getBound());
  SoNode * viewpoint = this->stacks[VIEWPOINT].getBound();
  // Both kinds of viewpoints have this field.
  const SoField * center = viewpoint ? viewpoint->getField("centerOfRotation") : NULL;
  if (info && center && center->isOfType(SoSFVec3f::getClassTypeId()) && info->type.find("LOOKAT") >= 0) {
    this->view.hascenter = TRUE;
    this->getMatrix(this->chains[viewpoint]).multVecMatrix(static_cast<const SoSFVec3f *>(center)->getValue(), this->view.center);
  }

  SbVec3f position;
  this->view.cameratoscene.multVecMatrix(SbVec3f(0.0f, 0.0f, 0.0f), position);

  // The events can change the scene, so everything is computed before them.
  std::vector<std::pair<SoX3DEnvironmentalSensorNode *, std::vector<SbMatrix> > > updates;
  EnvironmentalSensors::const_iterator it;
  for (it = this->environmental.begin(); it != this->environmental.end(); ++it) {
    std::vector<SbMatrix> matrices;
    for (size_t i = 0; i < it->second.size(); i++) {
      const SbMatrix matrix = this->getMatrix(it->second[i]);
      if (matrix.det4() != 0.0f) matrices.push_back(matrix);
    }
    updates.push_back(std::make_pair(it->first, matrices));
    if (it->first->isOfType(SoX3DTransformSensor::getClassTypeId())) this->setTarget(static_cast<SoX3DTransformSensor *>(it->first));
    if (this->updated.insert(it->first).second) it->first->ref();
  }
  // Those which have been removed.
  std::vector<SoX3DEnvironmentalSensorNode *> removed;
  std::set<SoX3DEnvironmentalSensorNode *>::const_iterator old;
  for (old = this->updated.begin(); old != this->updated.end(); ++old) {
    if (this->environmental.count(*old)) continue;
    updates.push_back(std::make_pair(*old, std::vector<SbMatrix>()));
    removed.push_back(*old);
  }

  {
    const SoX3DEvents::Scope scope(now);
    for (size_t i = 0; i < updates.size(); i++) {
      const std::vector<SbMatrix> & matrices = updates[i].second;
      updates[i].first->update(this->view, matrices.empty() ? NULL : &matrices[0], int(matrices.size()));
    }
  }
  for (size_t i = 0; i < removed.size(); i++) {
    this->updated.erase(removed[i]);
    removed[i]->unref();
  }
  this->view.previousposition = position;
  this->updateCollisions(position, now);
  this->view.hasprevious = TRUE;
}

// Finds the shapes a pick sensor can find.
void
SoX3DSceneP::findObjects(SoX3DPickSensorNode * picksensor, const std::vector<Chain> & places, SoX3DPickQuery & query)
{
  if (!picksensor->enabled.getValue() || !picksensor->pickingGeometry.getValue()) return;
  std::set<const SoNode *> above;
  for (size_t i = 0; i < places.size(); i++) {
    const SoNode * node = PUBLIC(this);
    for (size_t j = 0; j < places[i].size(); j++) {
      above.insert(node);
      node = (*node->getChildren())[places[i][j]];
    }
  }
  const SoX3DPicker::Filter filter = [&](const SoX3DPickableGroup * group) -> SbBool { return picksensor->canPick(group); };
  std::set<const SoNode *> known;
  for (int i = 0; i < picksensor->pickTarget.getNum(); i++) {
    SoNode * target = picksensor->pickTarget[i];
    if (!target || !known.insert(target).second) continue;
    const std::vector<Chain> & chains = this->findTarget(target);
    for (size_t j = 0; j < chains.size(); j++) {
      if (!this->isUsed(chains[j])) continue;
      const SoNode * node = PUBLIC(this);
      SbBool allowed = TRUE;
      for (size_t k = 0; k < chains[j].size() && allowed; k++) {
        if (node->isOfType(SoX3DPickableGroup::getClassTypeId())) allowed = filter(static_cast<const SoX3DPickableGroup *>(node));
        node = (*node->getChildren())[chains[j][k]];
      }
      if (!allowed) continue;
      // The matrix of the target is left out, as that is traversed.
      const Chain parent(chains[j].begin(), chains[j].empty() ? chains[j].end() : chains[j].end() - 1);
      query.picker.addObjects(target, this->getMatrix(parent), filter, above, query.objects);
    }
  }
}

// Unlike the others, these do not depend on the viewer.
void
SoX3DSceneP::updatePickSensors(void)
{
  this->sync(); // other events may have changed the scene
  if (this->picksensors.empty() && this->updatedpicksensors.empty()) return;

  // As for the others, everything is computed before the events.
  std::vector<std::pair<SoX3DPickSensorNode *, SoX3DPickQuery> > updates;
  PickSensors::const_iterator it;
  for (it = this->picksensors.begin(); it != this->picksensors.end(); ++it) {
    std::vector<SbMatrix> matrices;
    for (size_t i = 0; i < it->second.size(); i++) {
      const SbMatrix matrix = this->getMatrix(it->second[i]);
      if (matrix.det4() != 0.0f) matrices.push_back(matrix);
    }
    updates.push_back(std::make_pair(it->first, SoX3DPickQuery(this->picker)));
    SoX3DPickQuery & query = updates.back().second;
    this->findObjects(it->first, it->second, query);
    it->first->compute(query, matrices.empty() ? NULL : &matrices[0], int(matrices.size()));
    if (this->updatedpicksensors.insert(it->first).second) it->first->ref();
  }
  this->picker.removeUnused();
  std::vector<SoX3DPickSensorNode *> removed;
  std::set<SoX3DPickSensorNode *>::const_iterator old;
  for (old = this->updatedpicksensors.begin(); old != this->updatedpicksensors.end(); ++old) {
    if (this->picksensors.count(*old)) continue;
    updates.push_back(std::make_pair(*old, SoX3DPickQuery(this->picker)));
    removed.push_back(*old);
  }
  {
    const SoX3DEvents::Scope scope(SbTime::getTimeOfDay());
    for (size_t i = 0; i < updates.size(); i++) updates[i].first->update(updates[i].second);
  }
  for (size_t i = 0; i < removed.size(); i++) {
    this->updatedpicksensors.erase(removed[i]);
    removed[i]->unref();
  }
}

// Returns whether the key is used by a sensor.
SbBool
SoX3DSceneP::handleKey(SoHandleEventAction * action)
{
  const SoEvent * event = action->getEvent();
  if (!event->isOfType(SoKeyboardEvent::getClassTypeId())) return FALSE;
  const std::vector<SoX3DKeyDeviceSensorNode *> sensors = this->keysensors;
  SbBool used = FALSE;
  // Nothing is removed by the events until all of the sensors are done.
  const SoX3DEvents::Scope scope(event->getTime() == SbTime::zero() ? SbTime::getTimeOfDay() : event->getTime());
  for (size_t i = 0; i < sensors.size(); i++) {
    if (!sensors[i]->enabled.getValue()) continue;
    sensors[i]->processKey(static_cast<const SoKeyboardEvent *>(event));
    used = TRUE;
  }
  return used;
}

/*!
  Constructor.
*/
SoX3DScene::SoX3DScene(void)
{
  PRIVATE(this) = NULL; // for notify()
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DScene);
  PRIVATE(this) = new SoX3DSceneP(this);
}

/*!
  Destructor.
*/
// The nodes can be used in another scene when this one is destroyed. The scripts of
// those are a part of that then. Returns the scene, or NULL if there is none.
SoX3DScene *
SoX3DSceneP::moveScripts(void)
{
  SoX3DScene * heir = NULL;
  std::vector<SoX3DScript *> moved;
  std::set<SoX3DScript *>::const_iterator it;
  for (it = this->scripts.begin(); it != this->scripts.end(); ++it) {
    if (SoX3DContext::findAbove(*it, [&](const SoBase * node) -> SbBool {
          if (node == PUBLIC(this) || !node->isOfType(SoX3DScene::getClassTypeId())) return FALSE;
          SoX3DScene * scene = const_cast<SoX3DScene *>(static_cast<const SoX3DScene *>(node));
          if (!PRIVATE(scene)) return FALSE; // it is also being destroyed
          if (!heir) heir = scene;
          return scene == heir;
        }, PUBLIC(this))) moved.push_back(*it);
  }
  if (!heir) return NULL;
  for (size_t i = 0; i < moved.size(); i++) {
    this->scripts.erase(moved[i]);
    PRIVATE(heir)->scripts.insert(moved[i]);
  }
  // Those are parts of prototypes.
  for (size_t i = 0; i < this->kept.size(); i++) heir->keepNode(this->kept[i]);
  return heir;
}

SoX3DScene::~SoX3DScene()
{
  SoX3DSceneP * pimpl = PRIVATE(this);
  SoX3DScene * heir = pimpl->moveScripts();
  while (!pimpl->scripts.empty()) {
    SoX3DScript * script = *pimpl->scripts.begin();
    pimpl->scripts.erase(pimpl->scripts.begin());
    script->leaveScene();
  }
  pimpl->contexts.push_back(pimpl->context);
  for (size_t i = 0; i < pimpl->contexts.size(); i++) {
    pimpl->contexts[i]->scene = heir;
    if (heir) PRIVATE(heir)->contexts.push_back(pimpl->contexts[i]);
  }
  PRIVATE(this) = NULL; // for notify()
  if (pimpl->sensor.isScheduled()) pimpl->sensor.unschedule();
  std::map<std::string, SoNode *>::iterator it;
  for (it = pimpl->names.begin(); it != pimpl->names.end(); ++it) it->second->unref();
  if (pimpl->camera) pimpl->camera->unref();
  for (size_t i = 0; i < pimpl->importroutes.size(); i++) {
    for (int j = 0; j < 2; j++) {
      const SoX3DImportRoute::End & end = pimpl->importroutes[i].ends[j];
      if (end.inlinenode) {
        end.inlinenode->removeImporter(this);
        end.inlinenode->unref();
      }
      else if (end.node.node) end.node.node->unref();
    }
  }
  std::map<std::string, SoX3DNodeRef>::iterator exported;
  for (exported = pimpl->exports.begin(); exported != pimpl->exports.end(); ++exported) {
    if (exported->second.node) exported->second.node->unref();
  }
  for (size_t i = 0; i < pimpl->kept.size(); i++) pimpl->kept[i]->unref();
  std::set<SoX3DEnvironmentalSensorNode *>::iterator node;
  for (node = pimpl->updated.begin(); node != pimpl->updated.end(); ++node) (*node)->unref();
  std::set<SoX3DPickSensorNode *>::iterator picksensor;
  for (picksensor = pimpl->updatedpicksensors.begin(); picksensor != pimpl->updatedpicksensors.end(); ++picksensor) (*picksensor)->unref();
  std::set<SoX3DSound *>::iterator sound;
  for (sound = pimpl->sounds.begin(); sound != pimpl->sounds.end(); ++sound) {
    (*sound)->stopPlaying();
    (*sound)->unref();
  }
  delete pimpl;
}

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DScene::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DScene);
}

/*!
  Sets the version of X3D, such as "3.3".
*/
void
SoX3DScene::setVersion(const SbString & version)
{
  PRIVATE(this)->version = version;
}

/*!
  Returns the version of X3D the file is for.
*/
const SbString &
SoX3DScene::getVersion(void) const
{
  return PRIVATE(this)->version;
}

/*!
  Sets the name of the profile, such as "Interchange".
*/
void
SoX3DScene::setProfile(const SbString & profile)
{
  PRIVATE(this)->profile = profile;
}

/*!
  Returns the name of the profile.
*/
const SbString &
SoX3DScene::getProfile(void) const
{
  return PRIVATE(this)->profile;
}

/*!
  Adds a component which is used in addition to those of the profile.
*/
void
SoX3DScene::addComponent(const SbString & name, int level)
{
  const SoX3DSceneP::Component component = { name, level };
  PRIVATE(this)->components.push_back(component);
}

/*!
  Returns the number of components from COMPONENT statements.
*/
int
SoX3DScene::getNumComponents(void) const
{
  return int(PRIVATE(this)->components.size());
}

/*!
  Returns the name of a component.
*/
const SbString &
SoX3DScene::getComponentName(int index) const
{
  return PRIVATE(this)->components[index].name;
}

/*!
  Returns the support level of a component.
*/
int
SoX3DScene::getComponentLevel(int index) const
{
  return PRIVATE(this)->components[index].level;
}

/*!
  Adds information about the scene, such as its title or author.
*/
void
SoX3DScene::addMeta(const SbString & name, const SbString & content)
{
  const SoX3DSceneP::Meta meta = { name, content };
  PRIVATE(this)->meta.push_back(meta);
}

/*!
  Sets the content for the first META statement with the \a name, or adds one.
*/
void
SoX3DScene::setMeta(const SbString & name, const SbString & content)
{
  for (size_t i = 0; i < PRIVATE(this)->meta.size(); i++) {
    if (PRIVATE(this)->meta[i].name != name) continue;
    PRIVATE(this)->meta[i].content = content;
    return;
  }
  this->addMeta(name, content);
}

/*!
  Removes all META statements with the \a name.
*/
void
SoX3DScene::removeMeta(const SbString & name)
{
  for (size_t i = PRIVATE(this)->meta.size(); i > 0; i--) {
    if (PRIVATE(this)->meta[i - 1].name == name) PRIVATE(this)->meta.erase(PRIVATE(this)->meta.begin() + (i - 1));
  }
}

/*!
  Returns the number of META statements.
*/
int
SoX3DScene::getNumMeta(void) const
{
  return int(PRIVATE(this)->meta.size());
}

/*!
  Returns the name in a META statement.
*/
const SbString &
SoX3DScene::getMetaName(int index) const
{
  return PRIVATE(this)->meta[index].name;
}

/*!
  Returns the content in a META statement.
*/
const SbString &
SoX3DScene::getMetaContent(int index) const
{
  return PRIVATE(this)->meta[index].content;
}

/*!
  Adds a unit the scene uses. The \a category is "angle", "force", "length" or
  "mass", and \a factor converts to the standard unit.
*/
void
SoX3DScene::addUnit(const SbString & category, const SbString & name, double factor)
{
  const SoX3DSceneP::Unit unit = { category, name, factor };
  PRIVATE(this)->units.push_back(unit);
}

/*!
  Returns the number of UNIT statements.

  Angles in the nodes are in radians, as they are converted when a file is read.
  Lengths, masses and forces are not converted. All of the scene has the same
  units, so this only matters if it is combined with others.
*/
int
SoX3DScene::getNumUnits(void) const
{
  return int(PRIVATE(this)->units.size());
}

/*!
  Returns the category of a unit.
*/
const SbString &
SoX3DScene::getUnitCategory(int index) const
{
  return PRIVATE(this)->units[index].category;
}

/*!
  Returns the name of a unit.
*/
const SbString &
SoX3DScene::getUnitName(int index) const
{
  return PRIVATE(this)->units[index].name;
}

/*!
  Returns the factor from a unit to the standard unit.
*/
double
SoX3DScene::getUnitFactor(int index) const
{
  return PRIVATE(this)->units[index].factor;
}

/*!
  Sets the node for a name, or removes the name if \a node is \c NULL. The names
  are those from DEF statements.
*/
void
SoX3DScene::setNamedNode(const SbName & name, SoNode * node)
{
  this->setNamedNode(name.getString(), SoX3DContext::getRef(node, PRIVATE(this)->context.get()));
}

void
SoX3DScene::setNamedNode(const std::string & name, const SoX3DNodeRef & node)
{
  if (node.node) node.node->ref();
  const std::map<std::string, SoNode *>::iterator it = PRIVATE(this)->names.find(name);
  SoNode * old = it != PRIVATE(this)->names.end() ? it->second : NULL;
  if (old) PRIVATE(this)->names.erase(it);
  if (node.node) PRIVATE(this)->names[name] = node.node;
  PRIVATE(this)->context->setName(name, node);
  if (old) old->unref();
}

/*!
  Returns the names, routes and prototypes of the scene.
*/
SoX3DExecutionContext
SoX3DScene::getExecutionContext(void) const
{
  return SoX3DExecutionContext(PRIVATE(this)->context);
}

const std::shared_ptr<SoX3DContext> &
SoX3DScene::getContext(void) const
{
  return PRIVATE(this)->context;
}

// The script stops when the scene is destroyed. The context is the one of the scene,
// or of a prototype in it.
void
SoX3DScene::addScript(SoX3DScript * script, const std::shared_ptr<SoX3DContext> & context)
{
  script->setContext(context);
  PRIVATE(this)->scripts.insert(script);
}

void
SoX3DScene::removeScript(SoX3DScript * script)
{
  PRIVATE(this)->scripts.erase(script);
}

/*!
  Returns the node which has been exported with a \a name, or \c NULL if there is none.
*/
SoNode *
SoX3DScene::getExportedNode(const char * name) const
{
  const std::map<std::string, SoX3DNodeRef>::const_iterator it = PRIVATE(this)->exports.find(name);
  return it == PRIVATE(this)->exports.end() ? NULL : it->second.node;
}

/*!
  Exports a \a node, so that it can be used in scenes which have this one in an
  SoX3DInline.
*/
void
SoX3DScene::updateExportedNode(const char * name, SoNode * node)
{
  if (node) this->setExport(name, SoX3DContext::getRef(node, PRIVATE(this)->context.get()));
  else this->removeExportedNode(name);
}

/*!
  Removes the name of an exported node.
*/
void
SoX3DScene::removeExportedNode(const char * name)
{
  const std::map<std::string, SoX3DNodeRef>::iterator it = PRIVATE(this)->exports.find(name);
  if (it == PRIVATE(this)->exports.end()) return;
  SoNode * node = it->second.node;
  PRIVATE(this)->exports.erase(it);
  if (node) node->unref();
}

/*!
  Returns the node with the given name in this scene, or \c NULL.
*/
SoNode *
SoX3DScene::getNamedNode(const SbName & name) const
{
  const std::map<std::string, SoNode *>::const_iterator it = PRIVATE(this)->names.find(name.getString());
  return it == PRIVATE(this)->names.end() ? NULL : it->second;
}

// Keeps a node which is not in the scene, but sends or gets events.
void
SoX3DScene::keepNode(SoNode * node)
{
  node->ref();
  PRIVATE(this)->kept.push_back(node);
  PRIVATE(this)->dirty = TRUE;
}

void
SoX3DScene::setExport(const std::string & name, const SoX3DNodeRef & node)
{
  if (node.node) node.node->ref();
  SoX3DNodeRef & destination = PRIVATE(this)->exports[name];
  if (destination.node) destination.node->unref();
  destination = node;
}

void
SoX3DScene::addImportRoute(const SoX3DImportRoute & route)
{
  PRIVATE(this)->importroutes.push_back(route);
  for (int i = 0; i < 2; i++) {
    const SoX3DImportRoute::End & end = route.ends[i];
    if (end.inlinenode) {
      end.inlinenode->ref();
      end.inlinenode->addImporter(this);
    }
    else if (end.node.node) end.node.node->ref();
  }
}

const std::map<std::string, SoX3DNodeRef> &
SoX3DScene::getExports(void) const
{
  return PRIVATE(this)->exports;
}

const std::vector<SoX3DImportRoute> &
SoX3DScene::getImportRoutes(void) const
{
  return PRIVATE(this)->importroutes;
}

// Makes the routes to nodes in other files, if those have been read. When they are
// removed, the connections of the nodes in them are too.
void
SoX3DScene::connectImports(void)
{
  for (size_t i = 0; i < PRIVATE(this)->importroutes.size(); i++) {
    const SoX3DImportRoute & route = PRIVATE(this)->importroutes[i];
    SoX3DNodeRef nodes[2];
    SbBool ready = TRUE;
    std::string problem;
    for (int j = 0; j < 2; j++) {
      const SoX3DImportRoute::End & end = route.ends[j];
      if (!end.inlinenode) {
        nodes[j] = end.node;
        continue;
      }
      const SoX3DScene * scene = end.inlinenode->getScene();
      if (!scene) ready = FALSE;
      else {
        const std::map<std::string, SoX3DNodeRef> & exports = PRIVATE(scene)->exports;
        const std::map<std::string, SoX3DNodeRef>::const_iterator it = exports.find(end.exported);
        if (it != exports.end()) nodes[j] = it->second;
        else problem = "The file does not export a node with the name \"" + end.exported + "\".";
      }
    }
    if (!ready) continue;
    if (problem.empty()) problem = SoX3DNodeRef::connect(nodes[0], route.ends[0].field, nodes[1], route.ends[1].field);
    if (!problem.empty()) {
      SoDebugError::postWarning("SoX3DScene", "%sROUTE: %s", route.location.c_str(), problem.c_str());
    }
  }
}

/*!
  Returns the bound viewpoint, or \c NULL if there is none.
*/
SoX3DViewpointNode *
SoX3DScene::getBoundViewpoint(void)
{
  PRIVATE(this)->sync();
  return static_cast<SoX3DViewpointNode *>(PRIVATE(this)->stacks[SoX3DSceneP::VIEWPOINT].getBound());
}

/*!
  Returns the bound navigation information, or \c NULL if there is none.
*/
SoX3DNavigationInfo *
SoX3DScene::getBoundNavigationInfo(void)
{
  PRIVATE(this)->sync();
  return static_cast<SoX3DNavigationInfo *>(PRIVATE(this)->stacks[SoX3DSceneP::NAVIGATIONINFO].getBound());
}

/*!
  Returns the bound background, or \c NULL if there is none.
*/
SoX3DBackgroundNode *
SoX3DScene::getBoundBackground(void)
{
  PRIVATE(this)->sync();
  return static_cast<SoX3DBackgroundNode *>(PRIVATE(this)->stacks[SoX3DSceneP::BACKGROUND].getBound());
}

/*!
  Returns a camera which is set to the bound viewpoint, and follows it when it
  changes. It is not part of the scene, and must have the same coordinate system.
  Changes to it by a viewer are kept, as offsets from the viewpoint, until another
  viewpoint is bound. The near and far distances are not set.
*/
SoPerspectiveCamera *
SoX3DScene::getCamera(void)
{
  if (!PRIVATE(this)->camera) {
    PRIVATE(this)->camera = new SoX3DCamera;
    PRIVATE(this)->camera->ref();
    PRIVATE(this)->lastviewpoint = NULL;
    // The camera has the values of the standard viewpoint if none is bound.
    SoX3DViewpoint * standard = new SoX3DViewpoint;
    standard->ref();
    standard->setupCamera(PRIVATE(this)->camera, SbMatrix::identity());
    standard->unref();
    PRIVATE(this)->lastposition = PRIVATE(this)->camera->position.getValue();
    PRIVATE(this)->lastorientation = PRIVATE(this)->camera->orientation.getValue();
    PRIVATE(this)->lastangle = PRIVATE(this)->camera->heightAngle.getValue();
    PRIVATE(this)->lastextent = PRIVATE(this)->camera->extent.getValue();
  }
  PRIVATE(this)->sync();
  return PRIVATE(this)->camera;
}

/*!
  Returns the bound fog, or \c NULL if there is none.
*/
SoX3DFog *
SoX3DScene::getBoundFog(void)
{
  PRIVATE(this)->sync();
  return static_cast<SoX3DFog *>(PRIVATE(this)->stacks[SoX3DSceneP::FOG].getBound());
}

// Doc in parent
void
SoX3DScene::callback(SoCallbackAction * action)
{
  PRIVATE(this)->sync();
  SoState * state = action->getState();
  state->push();
  PRIVATE(this)->addScoped(action, &SoNode::callback);
  inherited::callback(action);
  state->pop();
}

// Doc in parent
void
SoX3DScene::GLRenderBelowPath(SoGLRenderAction * action)
{
  PRIVATE(this)->sync();
  const SbBool delayed = action->isRenderingDelayedPaths() || action->isRenderingTranspPaths();
  SoX3DCubeMaps::Scope maps;
  if (!SoX3DCubeMaps::isRendering()) PRIVATE(this)->setView(action->getState());
  PRIVATE(this)->renderBackground(action);
  SoState * state = action->getState();
  state->push();
  PRIVATE(this)->applyFog(state);
  PRIVATE(this)->addScoped(action, &SoNode::GLRender);
  inherited::GLRenderBelowPath(action);
  state->pop();
  if (!delayed) maps.finish(action, this);
}

// Doc in parent
void
SoX3DScene::GLRenderInPath(SoGLRenderAction * action)
{
  PRIVATE(this)->sync();
  const SbBool delayed = action->isRenderingDelayedPaths() || action->isRenderingTranspPaths();
  SoX3DCubeMaps::Scope maps;
  if (!SoX3DCubeMaps::isRendering()) PRIVATE(this)->setView(action->getState());
  PRIVATE(this)->renderBackground(action);
  SoState * state = action->getState();
  state->push();
  PRIVATE(this)->applyFog(state);
  PRIVATE(this)->addScoped(action, &SoNode::GLRender);
  inherited::GLRenderInPath(action);
  state->pop();
  if (!delayed) maps.finish(action, this);
}

// Doc in parent
void
SoX3DScene::handleEvent(SoHandleEventAction * action)
{
  PRIVATE(this)->sync();
  // The sensors have all events while the button is pressed.
  if (!PRIVATE(this)->pointer.isPressed()) {
    inherited::handleEvent(action);
    if (action->isHandled()) return;
    if (PRIVATE(this)->handleKey(action)) {
      action->setHandled();
      return;
    }
    if (!PRIVATE(this)->haspointing) return;
  }
  if (PRIVATE(this)->pointer.handleEvent(action, this)) action->setHandled();
}

// Doc in parent
void
SoX3DScene::rayPick(SoRayPickAction * action)
{
  PRIVATE(this)->sync();
  SoState * state = action->getState();
  state->push();
  PRIVATE(this)->addScoped(action, &SoNode::rayPick);
  inherited::rayPick(action);
  state->pop();
}

// Doc in parent
void
SoX3DScene::notify(SoNotList * list)
{
  if (PRIVATE(this)) {
    // Other changes than to the children are frequent if there are animations.
    const SoNotRec * record = list->getFirstRec();
    const SoBase * base = record ? record->getBase() : NULL;
    if (base && base->isOfType(SoGroup::getClassTypeId()) &&
        (!base->isOfType(SoX3DChildrenNode::getClassTypeId()) ||
         PRIVATE(this)->structureversion != so_x3d_structure_version)) {
      PRIVATE(this)->dirty = TRUE;
    }
    PRIVATE(this)->sensor.schedule();
  }
  inherited::notify(list);
}

// Connections are only made to the copy of a node if it is known from the start
// that there will be one.
SoNode *
SoX3DScene::addToCopyDict(void) const
{
  const SbBool first = SoFieldContainer::checkCopy(this) == NULL;
  SoNode * copy = inherited::addToCopyDict();
  if (!first) return copy;
  for (size_t i = 0; i < PRIVATE(this)->kept.size(); i++) (void) PRIVATE(this)->kept[i]->addToCopyDict();
  std::map<std::string, SoNode *>::const_iterator it;
  for (it = PRIVATE(this)->names.begin(); it != PRIVATE(this)->names.end(); ++it) (void) it->second->addToCopyDict();
  return copy;
}

// Doc in parent
void
SoX3DScene::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  const SoX3DSceneP * source = PRIVATE(static_cast<const SoX3DScene *>(from));
  PRIVATE(this)->version = source->version;
  PRIVATE(this)->profile = source->profile;
  PRIVATE(this)->components = source->components;
  PRIVATE(this)->meta = source->meta;
  PRIVATE(this)->units = source->units;
  for (size_t i = 0; i < source->kept.size(); i++) {
    SoFieldContainer * node = SoFieldContainer::findCopy(source->kept[i], copyconnections);
    if (node) this->keepNode(static_cast<SoNode *>(node));
  }
  std::map<std::string, SoNode *>::const_iterator it;
  for (it = source->names.begin(); it != source->names.end(); ++it) {
    SoFieldContainer * node = SoFieldContainer::findCopy(it->second, copyconnections);
    if (node) this->setNamedNode(it->first.c_str(), static_cast<SoNode *>(node));
  }

  const auto find = [&](const SoNode * node) -> SoNode * {
    return SoFieldContainer::checkCopy(node) ?
      static_cast<SoNode *>(SoFieldContainer::findCopy(node, copyconnections)) : NULL;
  };

  // The names, routes and prototypes, also of the instances which have scripts.
  std::map<const SoX3DContext *, std::shared_ptr<SoX3DContext> > contexts;
  const std::shared_ptr<SoX3DContext> own(new SoX3DContext);
  own->scene = this;
  SoX3DInterfaceCopies copies(source->context.get(), own.get(), find);
  own->copy(*source->context, copies);
  PRIVATE(this)->context->scene = NULL;
  PRIVATE(this)->context = own;
  contexts[source->context.get()] = own;
  const std::function<std::shared_ptr<SoX3DContext> (const SoX3DContext *)> copycontext =
    [&](const SoX3DContext * context) -> std::shared_ptr<SoX3DContext> {
      std::shared_ptr<SoX3DContext> & result = contexts[context];
      if (result) return result;
      const std::shared_ptr<SoX3DContext> made(new SoX3DContext);
      made->copy(*context, copies);
      result = made;
      if (context->parent) made->parent = copycontext(context->parent.get());
      return made;
    };
  std::set<SoX3DScript *>::const_iterator script;
  for (script = source->scripts.begin(); script != source->scripts.end(); ++script) {
    SoNode * node = find(*script);
    const std::shared_ptr<SoX3DContext> & context = (*script)->getContext();
    if (node && context) this->addScript(static_cast<SoX3DScript *>(node), copycontext(context.get()));
  }

  std::map<std::string, SoX3DNodeRef>::const_iterator exported;
  for (exported = source->exports.begin(); exported != source->exports.end(); ++exported) {
    this->setExport(exported->first, exported->second.copy(copies));
  }
  for (size_t i = 0; i < source->importroutes.size() && copyconnections; i++) {
    SoX3DImportRoute route = source->importroutes[i];
    for (int j = 0; j < 2; j++) {
      SoX3DImportRoute::End & end = route.ends[j];
      if (end.inlinenode) end.inlinenode = static_cast<SoX3DInline *>(find(end.inlinenode));
      else end.node = end.node.copy(copies);
    }
    this->addImportRoute(route);
    // Files are read again for the copy, but it was connected to the original nodes.
    const SoX3DImportRoute::End & from = source->importroutes[i].ends[0];
    if (!from.inlinenode || route.ends[1].inlinenode || !from.inlinenode->getScene()) continue;
    const std::map<std::string, SoX3DNodeRef> & others = PRIVATE(from.inlinenode->getScene())->exports;
    exported = others.find(from.exported);
    if (exported != others.end()) {
      SoX3DNodeRef::disconnect(exported->second, from.field, route.ends[1].node, route.ends[1].field);
    }
  }
}

#undef PRIVATE
#undef PUBLIC

#endif // HAVE_X3D
