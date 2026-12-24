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

#include <map>
#include <set>
#include <string>
#include <vector>

#include <Inventor/SbMatrix.h>
#include <Inventor/SbName.h>
#include <Inventor/SbString.h>
#include <Inventor/SbViewportRegion.h>
#include <Inventor/SoPath.h>
#include <Inventor/X3Dnodes/SoX3DBackgroundNode.h>
#include <Inventor/X3Dnodes/SoX3DGroupingNode.h>
#include <Inventor/X3Dnodes/SoX3DNavigationInfo.h>
#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>
#include <Inventor/X3Dnodes/SoX3DViewpoint.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/misc/SoChildList.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/sensors/SoOneShotSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DBindingStackP.h"
#include "x3d/SoX3DChildListP.h"
#include "x3d/SoX3DMacrosP.h"

class SoX3DSceneP {
public:
  // The way to a node from the scene, as child indices.
  typedef std::vector<int> Chain;

  enum { VIEWPOINT, NAVIGATIONINFO, BACKGROUND, NUM_KINDS };

  // More than this is not useful, as OpenGL has few lights.
  static const size_t MAXLIGHTS = 256;

  SoX3DSceneP(SoX3DScene * scene)
    : master(scene), sensor(syncCB, this), dirty(TRUE), syncing(FALSE), structureversion(0),
      camera(NULL), lastviewpoint(NULL) { }

  static void syncCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    static_cast<SoX3DSceneP *>(closure)->sync();
  }
  void sync(void);
  void collect(void);
  SbBool collect(SoNode * node);
  void updateCamera(void);
  SbMatrix getMatrix(const Chain & chain) const;
  template <class Action> void addLights(Action * action, void (SoNode::*method)(Action *));
  void renderBackground(SoGLRenderAction * action);

  struct Component { SbString name; int level; };
  struct Meta { SbString name, content; };
  struct Unit { SbString category, name; double factor; };

  SoX3DScene * master;
  SbString version, profile;
  std::vector<Component> components;
  std::vector<Meta> meta;
  std::vector<Unit> units;
  std::map<std::string, SoNode *> names; // these have a reference

  SoOneShotSensor sensor;
  SbBool dirty; // nodes have been added or removed
  SbBool syncing;
  unsigned int structureversion;

  // What collect() finds. The nodes are part of the scene, so they are not
  // destroyed without a notification.
  std::vector<SoX3DBindableNode *> bindables[NUM_KINDS];
  std::map<const SoNode *, Chain> chains; // to the first instance of those
  std::vector<std::pair<SoNode *, Chain> > lights;
  std::set<const SoNode *> nolights; // groups without lights which have been searched
  Chain current;

  SoX3DBindingStack stacks[NUM_KINDS];

  SoPerspectiveCamera * camera;
  const SoX3DBindableNode * lastviewpoint;
  SbVec3f lastposition; // of the viewpoint
  SbRotation lastorientation;
};

#define PRIVATE(obj) ((obj)->pimpl)
#define PUBLIC(obj) ((obj)->master)

SO_NODE_SOURCE(SoX3DScene);

// Returns whether there are lights below the node.
SbBool
SoX3DSceneP::collect(SoNode * node)
{
  // Most nodes are not interesting, and this skips what is used several times.
  // It also keeps the time linear if groups use the same groups again and again.
  if (this->nolights.count(node)) return FALSE;

  if (node->isOfType(SoX3DBindableNode::getClassTypeId())) {
    int kind = -1;
    if (node->isOfType(SoX3DViewpointNode::getClassTypeId())) kind = VIEWPOINT;
    else if (node->isOfType(SoX3DNavigationInfo::getClassTypeId())) kind = NAVIGATIONINFO;
    else if (node->isOfType(SoX3DBackgroundNode::getClassTypeId())) kind = BACKGROUND;
    if (kind >= 0 && this->chains.insert(std::make_pair(node, this->current)).second) {
      this->bindables[kind].push_back(static_cast<SoX3DBindableNode *>(node));
    }
    return FALSE;
  }
  if (SoX3DTypeInfo::conformsTo(node->getTypeId(), "X3DLightNode")) {
    if (this->lights.size() < MAXLIGHTS) this->lights.push_back(std::make_pair(node, this->current));
    return this->lights.size() < MAXLIGHTS;
  }
  if (!node->isOfType(SoGroup::getClassTypeId())) return FALSE;

  SbBool haslights = FALSE;
  const SoChildList * children = node->getChildren();
  for (int i = 0; children && i < children->getLength(); i++) {
    this->current.push_back(i);
    if (this->collect((*children)[i])) haslights = TRUE;
    this->current.pop_back();
  }
  if (!haslights) this->nolights.insert(node);
  return haslights;
}

void
SoX3DSceneP::collect(void)
{
  for (int i = 0; i < NUM_KINDS; i++) this->bindables[i].clear();
  this->chains.clear();
  this->lights.clear();
  this->nolights.clear();
  this->current.clear();
  (void) this->collect(PUBLIC(this));
  this->nolights.clear();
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
  SoPerspectiveCamera * wanted = new SoPerspectiveCamera;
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
  this->lastviewpoint = viewpoint;
  this->lastposition = position;
  this->lastorientation = orientation;
  wanted->unref();
}

// Adds the lights for all of the scene: those which are root nodes, and those
// which are global. They do nothing when they are traversed later.
template <class Action> void
SoX3DSceneP::addLights(Action * action, void (SoNode::*method)(Action *))
{
  SoState * state = action->getState();
  for (size_t i = 0; i < this->lights.size(); i++) {
    SoNode * light = this->lights[i].first;
    const Chain & chain = this->lights[i].second;
    if (chain.size() > 1) {
      const SoField * global = light->getField("global");
      if (!global || !static_cast<const SoSFBool *>(global)->getValue()) continue;
    }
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
  if (!background || action->isRenderingDelayedPaths()) return;
  SoState * state = action->getState();
  state->push();
  SoModelMatrixElement::mult(state, background, this->getMatrix(this->chains[background]));
  background->render(action);
  state->pop();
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
SoX3DScene::~SoX3DScene()
{
  SoX3DSceneP * pimpl = PRIVATE(this);
  PRIVATE(this) = NULL; // for notify()
  pimpl->sensor.unschedule();
  std::map<std::string, SoNode *>::iterator it;
  for (it = pimpl->names.begin(); it != pimpl->names.end(); ++it) it->second->unref();
  if (pimpl->camera) pimpl->camera->unref();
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
  if (node) node->ref();
  std::map<std::string, SoNode *>::iterator it = PRIVATE(this)->names.find(name.getString());
  if (it != PRIVATE(this)->names.end()) {
    it->second->unref();
    PRIVATE(this)->names.erase(it);
  }
  if (node) PRIVATE(this)->names[name.getString()] = node;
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
    PRIVATE(this)->camera = new SoPerspectiveCamera;
    PRIVATE(this)->camera->ref();
    PRIVATE(this)->lastviewpoint = NULL;
    // The camera has the values of the standard viewpoint if none is bound.
    SoX3DViewpoint * standard = new SoX3DViewpoint;
    standard->ref();
    standard->setupCamera(PRIVATE(this)->camera, SbMatrix::identity());
    standard->unref();
    PRIVATE(this)->lastposition = PRIVATE(this)->camera->position.getValue();
    PRIVATE(this)->lastorientation = PRIVATE(this)->camera->orientation.getValue();
  }
  PRIVATE(this)->sync();
  return PRIVATE(this)->camera;
}

// Doc in parent
void
SoX3DScene::callback(SoCallbackAction * action)
{
  PRIVATE(this)->sync();
  SoState * state = action->getState();
  state->push();
  PRIVATE(this)->addLights(action, &SoNode::callback);
  inherited::callback(action);
  state->pop();
}

// Doc in parent
void
SoX3DScene::GLRenderBelowPath(SoGLRenderAction * action)
{
  PRIVATE(this)->sync();
  PRIVATE(this)->renderBackground(action);
  SoState * state = action->getState();
  state->push();
  PRIVATE(this)->addLights(action, &SoNode::GLRender);
  inherited::GLRenderBelowPath(action);
  state->pop();
}

// Doc in parent
void
SoX3DScene::GLRenderInPath(SoGLRenderAction * action)
{
  PRIVATE(this)->sync();
  PRIVATE(this)->renderBackground(action);
  SoState * state = action->getState();
  state->push();
  PRIVATE(this)->addLights(action, &SoNode::GLRender);
  inherited::GLRenderInPath(action);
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
        (!base->isOfType(SoX3DGroupingNode::getClassTypeId()) ||
         PRIVATE(this)->structureversion != so_x3d_structure_version)) {
      PRIVATE(this)->dirty = TRUE;
    }
    PRIVATE(this)->sensor.schedule();
  }
  inherited::notify(list);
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
  std::map<std::string, SoNode *>::const_iterator it;
  for (it = source->names.begin(); it != source->names.end(); ++it) {
    SoFieldContainer * node = SoFieldContainer::findCopy(it->second, copyconnections);
    if (node) this->setNamedNode(it->first.c_str(), static_cast<SoNode *>(node));
  }
}

#undef PRIVATE
#undef PUBLIC

#endif // HAVE_X3D
