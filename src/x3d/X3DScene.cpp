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

  Only lights have ambient light in X3D, so the default of SoEnvironment::ambientIntensity
  is not used in the scene. Another value, from an SoEnvironment node before the scene, is.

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

#include <Inventor/X3Dnodes/SoX3DGeoLOD.h>
#include <Inventor/X3Dnodes/SoX3DGeoViewpoint.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>

#include <algorithm>
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include <Inventor/SbLine.h>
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
#include <Inventor/X3Dnodes/SoX3DHAnimHumanoid.h>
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
#include <Inventor/X3Dnodes/SoX3DLayerNode.h>
#include <Inventor/X3Dnodes/SoX3DLayerSet.h>
#include <Inventor/X3Dnodes/SoX3DLayoutLayer.h>
#include <Inventor/X3Dnodes/SoX3DParticleSystem.h>
#include <Inventor/X3Dnodes/SoX3DPickSensorNode.h>
#include <Inventor/X3Dnodes/SoX3DPickableGroup.h>
#include <Inventor/X3Dnodes/SoX3DViewpoint.h>
#include <Inventor/X3Dnodes/SoX3DViewport.h>
#include <Inventor/SoPickedPoint.h>
#include <Inventor/actions/SoAudioRenderAction.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoHandleEventAction.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/elements/SoCacheElement.h>
#include <Inventor/elements/SoCullElement.h>
#include <Inventor/elements/SoEnvironmentElement.h>
#include <Inventor/elements/SoGLCacheContextElement.h>
#include <Inventor/elements/SoModelMatrixElement.h>
#include <Inventor/elements/SoProjectionMatrixElement.h>
#include <Inventor/elements/SoViewVolumeElement.h>
#include <Inventor/elements/SoViewingMatrixElement.h>
#include <Inventor/elements/SoViewportRegionElement.h>
#include <Inventor/events/SoKeyboardEvent.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFVec3f.h>
#include <Inventor/lists/SoPickedPointList.h>
#include <Inventor/misc/SoChildList.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/nodes/SoDirectionalLight.h>
#include <Inventor/nodes/SoGroup.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/sensors/SoOneShotSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DCubeMapsP.h"
#include "x3d/SoX3DBindingStackP.h"
#include "x3d/SoX3DChildListP.h"
#include "x3d/SoX3DCollisionActionP.h"
#include "x3d/SoX3DContextP.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DGeoP.h"
#include "x3d/SoX3DLayersP.h"
#include "x3d/SoX3DLayoutElementP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DNestedRenderP.h"
#include "x3d/SoX3DNodeRefP.h"
#include "x3d/SoX3DPickQueryP.h"
#include "x3d/SoX3DPickerP.h"
#include "x3d/SoX3DPointerP.h"
#include "x3d/SoX3DTraversalP.h"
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
    : master(scene), sensor(syncCB, this), dirty(TRUE), syncing(FALSE), structureversion(0), layerset(NULL),
      layersetindex(0), collected(NULL), inlinedepth(0), created(FALSE), independent(FALSE), frame(1), activenode(NULL), region(100, 100), camera(NULL), haspointing(FALSE), numinstances(0)
  {
    this->context.reset(new SoX3DContext);
    this->context->scene = scene;
    this->context->library.reset(new SoX3DLibrary);
    this->layers.push_back(this->getLayer(NULL));
  }

  typedef std::map<SoX3DEnvironmentalSensorNode *, std::vector<Chain> > EnvironmentalSensors;

  // A part of the scene which has its own view. The first one has what is not in an
  // SoX3DLayerNode, and there are no others without an SoX3DLayerSet.
  class Layer {
  public:
    Layer(SoX3DLayerNode * layernode);
    ~Layer();
    void clear(void);
    SbBool isLayout(void) const { return this->node && this->node->isOfType(SoX3DLayoutLayer::getClassTypeId()); }

    SoX3DLayerNode * node; // NULL for the first one

    // What collect() finds. The nodes are part of the scene, so they are not
    // destroyed without a notification.
    std::vector<SoX3DBindableNode *> bindables[NUM_KINDS];
    SoX3DBindableNode * candidates[NUM_KINDS]; // the first ones which are not from an SoX3DInline
    std::vector<std::pair<SoNode *, Chain> > lights;
    std::vector<SoNode *> scoped; // clip planes and fog which are root nodes, and so for all of the scene
    EnvironmentalSensors environmental;
    std::map<SoX3DCollision *, std::vector<Chain> > collisions;

    SoX3DBindingStack stacks[NUM_KINDS];

    SoX3DCamera * camera; // not used while the layer is the active one
    const SoX3DBindableNode * lastviewpoint;
    SbVec3f lastposition; // of the viewpoint
    SbRotation lastorientation;
    float lastangle;
    SbVec4f lastextent;

    SbBool hasposition;
    SbVec3f lastviewer; // the position of the previous view
    SoX3DView view;
    SbBool hasview; // it has been rendered

    // What is added to the coordinates of the scene, so that the camera is near the origin. This
    // is only used with geographic coordinates.
    SbVec3f shift;
    SbBool isShifted(void) const { return this->shift != SbVec3f(0.0f, 0.0f, 0.0f); }
    SbDPMatrix getShift(void) const {
      SbDPMatrix matrix;
      matrix.setTranslate(SbVec3d(this->shift[0], this->shift[1], this->shift[2]));
      return matrix;
    }

  private:
    Layer(const Layer &); // not implemented
    Layer & operator=(const Layer &);
  };
  Layer * getLayer(SoX3DLayerNode * node);
  int getActive(void) const;
  Layer & getActiveLayer(void) const { return *this->layers[this->getActive()]; }
  std::vector<int> getOrder(void) const;
  std::vector<int> getDisplayed(void) const;
  SbBool isDisplayed(const Layer & layer) const;

  SbViewportRegion getRegion(const Layer & layer, const SbViewportRegion & surface) const;
  SoX3DLayers::Current getCurrent(const int ordinal, const SbViewportRegion & surface) const;
  void setupClipping(const Layer & layer, const SoX3DLayers::Current & current);
  void setupView(SoAction * action, const int ordinal, const SbViewportRegion & surface);
  void traverse(SoAction * action, const int ordinal);
  int getPathLayer(SoAction * action) const;
  void render(SoGLRenderAction * action, const int ordinal, const std::function<void (void)> & traversal);
  void renderNested(SoGLRenderAction * action, const int ordinal, const SbViewportRegion & surface, const SoPath * rest);
  void renderLayers(SoGLRenderAction * action);
  static SbBool isRaySet(SoRayPickAction * action);
  static void copyView(SoX3DCamera * to, const SoX3DCamera * from);

  static void syncCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    static_cast<SoX3DSceneP *>(closure)->sync();
    static_cast<SoX3DSceneP *>(closure)->updateSensors();
    static_cast<SoX3DSceneP *>(closure)->updatePickSensors();
  }
  void sync(const SbBool traversing = FALSE);
  void collect(void);
  SbBool collect(SoNode * node);
  void collectKept(SoX3DSceneP & destination) const;
  static void setCreated(SoNode * node, std::set<const SoNode *> & visited);
  void updateCamera(Layer & layer, SoX3DCamera * camera, const SbBool traversing);
  SbBool updateOrigin(Layer & layer, SoX3DCamera * camera, const SbBool traversing);
  SbMatrix getMatrix(const Chain & chain) const;
  SbBool findNode(SoNode * node, const SoNode * wanted, Chain & chain, std::set<const SoNode *> & without, std::vector<Chain> & found) const;
  const std::vector<Chain> & findTarget(const SoNode * target);
  void setTarget(SoX3DTransformSensor * sensor);
  SbBool isUsed(const Chain & chain) const;
  template <class Action> void addScoped(Action * action, const Layer & layer, void (SoNode::*method)(Action *));
  void renderBackground(SoGLRenderAction * action, const Layer & layer);
  void applyAmbient(SoState * state);
  void applyFog(SoState * state, const Layer & layer);
  SbBool isCollidable(const Chain & chain) const;
  SbBool isColliding(SoX3DCollision * node, const Chain & chain, const SbVec3f & start, const SbVec3f & end) const;
  void updateCollisions(Layer & layer, const SbVec3f & position, const SbTime & now);
  void setView(SoState * state, Layer & layer);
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

  // All layers there are, and those with a number. One can have several numbers.
  std::map<const SoNode *, std::unique_ptr<Layer> > alllayers;
  std::vector<Layer *> layers;
  SoX3DLayerSet * layerset;  // NULL if there is none
  int layersetindex;         // as a child of the scene
  Layer * collected;         // the one collect() is in
  int inlinedepth;           // how many SoX3DInline nodes collect() is in
  SbBool created;            // whether setCreated() was called
  SbBool independent;        // see SoX3DTraversal::isIndependent()
  unsigned int frame;        // see SoX3DTraversal::Frame
  std::set<int> others;      // numbers of nodes which are not layers
  const SoNode * activenode; // of the layer the camera is for
  SbViewportRegion region;   // where it was last rendered

  std::map<const SoNode *, Chain> chains; // to the first instance of those which can be bound
  std::map<const SoNode *, std::vector<Chain> > targets; // to all instances of the objects some sensors are for
  std::set<const SoNode *> single; // groups which only have to be searched once
  std::vector<SoX3DKeyDeviceSensorNode *> keysensors;
  Chain current;

  SoX3DCamera * camera; // for the application

  SoX3DPointer pointer;
  SbBool haspointing; // whether there are nodes which need it

  std::set<SoX3DSound *> sounds; // these have a reference
  std::set<SoX3DSound *> foundsounds;
  std::set<SoX3DEnvironmentalSensorNode *> updated; // these have a reference
  typedef std::map<SoX3DPickSensorNode *, std::vector<Chain> > PickSensors;
  PickSensors picksensors;
  std::set<SoX3DPickSensorNode *> updatedpicksensors; // these have a reference
  SoX3DPicker picker;
  size_t numinstances;
};

#define PRIVATE(obj) ((obj)->pimpl)
#define PUBLIC(obj) ((obj)->master)

SO_NODE_SOURCE(SoX3DScene);

SoX3DSceneP::Layer::Layer(SoX3DLayerNode * layernode)
  : node(layernode), camera(new SoX3DCamera), lastviewpoint(NULL), hasposition(FALSE), hasview(FALSE), shift(0.0f, 0.0f, 0.0f)
{
  for (int i = 0; i < NUM_KINDS; i++) this->candidates[i] = NULL;
  this->view.hasprevious = FALSE;
  this->camera->ref();
  // The camera has the values of the standard viewpoint if none is bound.
  SoX3DViewpoint * standard = new SoX3DViewpoint;
  standard->ref();
  standard->setupCamera(this->camera, SbMatrix::identity());
  standard->unref();
  this->lastposition = this->camera->position.getValue();
  this->lastorientation = this->camera->orientation.getValue();
  this->lastangle = this->camera->heightAngle.getValue();
  this->lastextent = this->camera->extent.getValue();
}

SoX3DSceneP::Layer::~Layer()
{
  this->camera->unref();
}

// Before collect() is called.
void
SoX3DSceneP::Layer::clear(void)
{
  for (int i = 0; i < NUM_KINDS; i++) {
    this->bindables[i].clear();
    this->candidates[i] = NULL;
  }
  this->lights.clear();
  this->scoped.clear();
  this->environmental.clear();
  this->collisions.clear();
}

SoX3DSceneP::Layer *
SoX3DSceneP::getLayer(SoX3DLayerNode * node)
{
  std::unique_ptr<Layer> & layer = this->alllayers[node];
  if (!layer) layer.reset(new Layer(node));
  return layer.get();
}

// The number of the layer which the camera of the application is for.
int
SoX3DSceneP::getActive(void) const
{
  const int active = this->layerset ? this->layerset->activeLayer.getValue() : 0;
  return active > 0 && active < int(this->layers.size()) ? active : 0;
}

// The numbers of the layers which are drawn, starting with the lowest one.
std::vector<int>
SoX3DSceneP::getOrder(void) const
{
  std::vector<int> result;
  if (!this->layerset) result.push_back(0);
  for (int i = 0; this->layerset && i < this->layerset->order.getNum(); i++) {
    const int ordinal = this->layerset->order[i];
    if (ordinal >= 0 && ordinal < int(this->layers.size())) result.push_back(ordinal);
  }
  return result;
}

// The same without repetitions. Only the last one counts, as it covers the others.
std::vector<int>
SoX3DSceneP::getDisplayed(void) const
{
  const std::vector<int> order = this->getOrder();
  std::vector<int> result;
  for (size_t i = 0; i < order.size(); i++) {
    if (std::find(order.begin() + (i + 1), order.end(), order[i]) == order.end()) result.push_back(order[i]);
  }
  return result;
}

SbBool
SoX3DSceneP::isDisplayed(const Layer & layer) const
{
  const std::vector<int> order = this->getOrder();
  for (size_t i = 0; i < order.size(); i++) if (this->layers[order[i]] == &layer) return TRUE;
  return FALSE;
}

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
      SoX3DBindableNode * bindable = static_cast<SoX3DBindableNode *>(node);
      this->collected->bindables[kind].push_back(bindable);
      if (this->inlinedepth == 0 && (!bindable->created || this->created) && !this->collected->candidates[kind]) {
        this->collected->candidates[kind] = bindable;
      }
    }
    return FALSE;
  }
  if (node->isOfType(SoX3DClipPlane::getClassTypeId()) || node->isOfType(SoX3DLocalFog::getClassTypeId())) {
    if (this->current.size() == 1) this->collected->scoped.push_back(node);
    return FALSE;
  }
  if (SoX3DTypeInfo::conformsTo(node->getTypeId(), "X3DLightNode")) {
    if (this->collected->lights.size() < MAXLIGHTS) this->collected->lights.push_back(std::make_pair(node, this->current));
    return this->collected->lights.size() < MAXLIGHTS;
  }
  if (node->isOfType(SoX3DEnvironmentalSensorNode::getClassTypeId())) {
    if (this->numinstances >= MAXINSTANCES) return FALSE;
    this->collected->environmental[static_cast<SoX3DEnvironmentalSensorNode *>(node)].push_back(this->current);
    this->numinstances++;
    return TRUE;
  }
  if (node->isOfType(SoX3DPickSensorNode::getClassTypeId())) {
    if (this->numinstances >= MAXINSTANCES) return FALSE;
    this->picksensors[static_cast<SoX3DPickSensorNode *>(node)].push_back(this->current);
    this->numinstances++;
    return TRUE;
  }
  if (node->isOfType(SoX3DLayerSet::getClassTypeId())) {
    // This is only found once, as it is in the set of groups without instances.
    this->single.insert(node);
    if (this->current.size() != 1 || this->layerset) {
      SoDebugError::postWarning("SoX3DLayerSet", "Only the first LayerSet node is used, and only if it is a root node of the scene.");
      return FALSE;
    }
    this->layerset = static_cast<SoX3DLayerSet *>(node);
    this->layersetindex = this->current[0];
    const SoChildList * children = node->getChildren();
    for (int i = 0; i < children->getLength(); i++) {
      SoNode * child = (*children)[i];
      if (!child->isOfType(SoX3DLayerNode::getClassTypeId())) {
        // This one stays empty, so that the numbers of the others are right.
        this->layers.push_back(this->getLayer(NULL));
        this->others.insert(int(this->layers.size()) - 1);
        continue;
      }
      this->collected = this->getLayer(static_cast<SoX3DLayerNode *>(child));
      this->layers.push_back(this->collected);
      this->current.push_back(i);
      (void) this->collect(child);
      this->current.pop_back();
    }
    this->collected = this->layers[0];
    return FALSE;
  }
  if (node->isOfType(SoX3DInline::getClassTypeId())) {
    SoX3DInline * inlinenode = static_cast<SoX3DInline *>(node);
    inlinenode->update();
    if (inlinenode->getScene()) inlinenode->getScene()->pimpl->collectKept(*this);
  }
  if (node->isOfType(SoX3DGeoLOD::getClassTypeId())) static_cast<SoX3DGeoLOD *>(node)->update();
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
    this->collected->collisions[static_cast<SoX3DCollision *>(node)].push_back(this->current);
    this->numinstances++;
    several = TRUE;
  }
  // The standard has that the first node is bound, but not one from another file.
  const SbBool isinline = node->isOfType(SoX3DInline::getClassTypeId());
  if (isinline) this->inlinedepth++;
  const SoChildList * children = node->getChildren();
  for (int i = 0; children && i < children->getLength(); i++) {
    this->current.push_back(i);
    if (this->collect((*children)[i])) several = TRUE;
    this->current.pop_back();
  }
  if (isinline) this->inlinedepth--;
  if (!several) this->single.insert(node);
  return several;
}

void
SoX3DSceneP::setCreated(SoNode * node, std::set<const SoNode *> & visited)
{
  if (!node || !visited.insert(node).second) return;
  if (node->isOfType(SoX3DBindableNode::getClassTypeId())) static_cast<SoX3DBindableNode *>(node)->created = TRUE;
  const SoChildList * children = node->getChildren();
  for (int i = 0; children && i < children->getLength(); i++) setCreated((*children)[i], visited);
}

// For the services of the browser which make a scene. The nodes are only bound without
// an event as long as they are in this one.
void
SoX3DScene::setCreated(void)
{
  PRIVATE(this)->created = TRUE;
  std::set<const SoNode *> visited;
  SoX3DSceneP::setCreated(this, visited);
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
  std::map<const SoNode *, std::unique_ptr<Layer> >::iterator layer;
  for (layer = this->alllayers.begin(); layer != this->alllayers.end(); ++layer) layer->second->clear();
  this->layers.clear();
  this->layers.push_back(this->getLayer(NULL));
  this->collected = this->layers[0];
  this->others.clear();
  this->layerset = NULL;
  this->chains.clear();
  this->targets.clear();
  this->keysensors.clear();
  this->picksensors.clear();
  this->numinstances = 0;
  this->haspointing = FALSE;
  this->single.clear();
  this->current.clear();
  (void) this->collect(PUBLIC(this));
  this->independent = SoX3DTraversal::isIndependent(*PUBLIC(this)->getChildren());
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

// Brings what depends on the contents of the scene up to date. If it is being traversed, the
// application has already used the camera.
void
SoX3DSceneP::sync(const SbBool traversing)
{
  if (this->syncing) return;
  this->syncing = TRUE;
  // The paths which are used must not destroy a scene without a reference.
  PUBLIC(this)->ref();
  if (this->dirty) {
    this->dirty = FALSE;
    this->structureversion = so_x3d_structure_version;
    this->collect();
    std::map<const SoNode *, std::unique_ptr<Layer> >::iterator it;
    for (it = this->alllayers.begin(); it != this->alllayers.end(); ++it) {
      for (int i = 0; i < NUM_KINDS; i++) it->second->stacks[i].setNodes(it->second->bindables[i], it->second->candidates[i]);
    }
    // The nodes of these are in other layers or not in the scene any more.
    for (it = this->alllayers.begin(); it != this->alllayers.end(); ) {
      if (std::find(this->layers.begin(), this->layers.end(), it->second.get()) != this->layers.end()) ++it;
      else this->alllayers.erase(it++);
    }
  }
  Layer & active = this->getActiveLayer();
  if (this->camera && this->activenode != active.node) {
    // Each layer keeps where the viewer has moved to.
    const std::map<const SoNode *, std::unique_ptr<Layer> >::iterator old = this->alllayers.find(this->activenode);
    if (old != this->alllayers.end()) copyView(old->second->camera, this->camera);
    copyView(this->camera, active.camera);
  }
  this->activenode = active.node;
  for (size_t i = 0; i < this->layers.size(); i++) {
    Layer & layer = *this->layers[i];
    if (this->camera && &layer == &active) this->updateCamera(layer, this->camera, traversing);
    else if (this->layerset && !layer.isLayout()) this->updateCamera(layer, layer.camera, FALSE);
  }
  PUBLIC(this)->unrefNoDelete();
  this->syncing = FALSE;
}

SbMatrix
SoX3DSceneP::getMatrix(const Chain & chain) const
{
  SoPath * path = new SoPath(PUBLIC(this));
  path->ref();
  for (size_t i = 0; i < chain.size(); i++) path->append(chain[i]);
  SoGetMatrixAction action(this->region);
  action.apply(path);
  path->unref();
  return action.getMatrix();
}

void
SoX3DSceneP::copyView(SoX3DCamera * to, const SoX3DCamera * from)
{
  to->position = from->position.getValue();
  to->orientation = from->orientation.getValue();
  to->focalDistance = from->focalDistance.getValue();
  to->heightAngle = from->heightAngle.getValue();
  to->orthographic = from->orthographic.getValue();
  to->extent = from->extent.getValue();
}

static SbVec3d
to_double(const SbVec3f & v)
{
  return SbVec3d(v[0], v[1], v[2]);
}

// Moves the origin near to the camera if a geospatial viewpoint is bound, and back to the center of the earth
// if there is none. Returns FALSE if this has to be done, but can not be now.
SbBool
SoX3DSceneP::updateOrigin(Layer & layer, SoX3DCamera * camera, const SbBool traversing)
{
  const SbVec3d shift = to_double(layer.shift);
  SbVec3f wanted(0.0f, 0.0f, 0.0f);
  const SoNode * bound = layer.stacks[VIEWPOINT].getBound();
  if (bound && bound->isOfType(SoX3DGeoViewpoint::getClassTypeId()) &&
      !static_cast<const SoX3DGeoViewpoint *>(bound)->geoOrigin.getValue()) {
    const SoX3DGeoViewpoint * viewpoint = static_cast<const SoX3DGeoViewpoint *>(bound);
    // Where the camera is going to be.
    const SbVec3d eye = viewpoint->getEye(this->getMatrix(this->chains[viewpoint])) - shift;
    SbVec3d target = to_double(camera->position.getValue()) - shift;
    if (viewpoint == layer.lastviewpoint) target += eye - (to_double(layer.lastposition) - shift);
    else if (viewpoint->jump.getValue()) target = eye;
    // Less precision is needed for a view from space.
    const double allowed = SbMax(10000.0, target.length() - 6378137.0);
    if ((target + shift).length() > allowed) {
      // Single precision has most of these integers.
      for (int i = 0; i < 3; i++) wanted[i] = float(-std::rint(target[i]));
    }
    else wanted = layer.shift;
  }
  if (wanted == layer.shift) return TRUE;
  if (traversing) {
    this->sensor.schedule();
    return FALSE;
  }

  const SbVec3d change = to_double(wanted) - shift;
  const auto move = [&](const SbVec3f & position) { return SbVec3f(to_double(position) + change); };
  layer.shift = wanted;
  camera->position = move(camera->position.getValue());
  layer.lastposition = move(layer.lastposition);
  layer.lastviewer = move(layer.lastviewer);
  if (layer.hasview) {
    SbDPMatrix matrix;
    matrix.setTranslate(change);
    layer.view.cameratoscene = SoX3DGeo::toFloat(SoX3DGeo::toDouble(layer.view.cameratoscene) * matrix);
    layer.view.scenetoclip = SoX3DGeo::toFloat(matrix.inverse() * SoX3DGeo::toDouble(layer.view.scenetoclip));
    layer.view.previousposition = move(layer.view.previousposition);
  }
  PUBLIC(this)->touch();
  return TRUE;
}

// The camera is set to a viewpoint when that is bound, and then moves with it.
void
SoX3DSceneP::updateCamera(Layer & layer, SoX3DCamera * camera, const SbBool traversing)
{
  if (!this->updateOrigin(layer, camera, traversing)) return;
  SoX3DViewpointNode * viewpoint =
    static_cast<SoX3DViewpointNode *>(layer.stacks[VIEWPOINT].getBound());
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
  const SbBool isnew = viewpoint != layer.lastviewpoint;
  if (isnew && (!viewpoint || viewpoint->jump.getValue())) {
    copyView(camera, wanted);
  }
  else if (!isnew && (position != layer.lastposition || orientation != layer.lastorientation)) {
    // Keep how the user has moved away from the viewpoint.
    const SbRotation inverse = layer.lastorientation.inverse();
    SbVec3f offset;
    inverse.multVec(camera->position.getValue() - layer.lastposition, offset);
    orientation.multVec(offset, offset);
    camera->position = position + offset;
    camera->orientation = camera->orientation.getValue() * inverse * orientation;
  }
  if (!isnew) {
    // The field of view can be animated also.
    if (wanted->heightAngle.getValue() != layer.lastangle) camera->heightAngle = wanted->heightAngle.getValue();
    if (wanted->extent.getValue() != layer.lastextent) camera->extent = wanted->extent.getValue();
  }
  layer.lastangle = wanted->heightAngle.getValue();
  layer.lastextent = wanted->extent.getValue();
  layer.lastviewpoint = viewpoint;
  layer.lastposition = position;
  layer.lastorientation = orientation;
  wanted->unref();
}

// Whether a node is not in a part of a switch, LOD or layer which is not used.
SbBool
SoX3DSceneP::isUsed(const Chain & chain) const
{
  const SoNode * node = PUBLIC(this);
  if (!chain.empty() && this->layerset && chain[0] != this->layersetindex && !this->isDisplayed(*this->layers[0])) return FALSE;
  for (size_t i = 0; i < chain.size(); i++) {
    if (node->isOfType(SoX3DSelectorNode::getClassTypeId()) &&
        static_cast<const SoX3DSelectorNode *>(node)->getCurrentChoice() != chain[i]) return FALSE;
    if (node->isOfType(SoX3DCADLayer::getClassTypeId()) &&
        !static_cast<const SoX3DCADLayer *>(node)->isChildVisible(chain[i])) return FALSE;
    if (node == this->layerset && !this->isDisplayed(*this->layers[chain[i] + 1])) return FALSE;
    node = (*node->getChildren())[chain[i]];
  }
  return TRUE;
}

// Adds the clip planes and lights for all of the scene: those which are root nodes,
// and lights which are global. They do nothing when they are traversed later.
template <class Action> void
SoX3DSceneP::addScoped(Action * action, const Layer & layer, void (SoNode::*method)(Action *))
{
  SoState * state = action->getState();
  const SbMatrix outside = SoModelMatrixElement::get(state);
  if (layer.isShifted() && !layer.scoped.empty()) SoX3DGeo::apply(state, PUBLIC(this), layer.getShift());
  for (size_t i = 0; i < layer.scoped.size(); i++) (layer.scoped[i]->*method)(action);
  if (layer.isShifted() && !layer.scoped.empty()) SoModelMatrixElement::set(state, PUBLIC(this), outside);
  for (size_t i = 0; i < layer.lights.size(); i++) {
    SoNode * light = layer.lights[i].first;
    const Chain & chain = layer.lights[i].second;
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
SoX3DSceneP::renderBackground(SoGLRenderAction * action, const Layer & layer)
{
  SoX3DBackgroundNode * background =
    static_cast<SoX3DBackgroundNode *>(layer.stacks[BACKGROUND].getBound());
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
        // The path goes to the clip plane, as the next node of the chain can have a matrix of its own.
        Chain clipchain(chain.begin(), chain.begin() + i);
        clipchain.push_back(j);
        SoModelMatrixElement::set(state, background, this->getMatrix(clipchain) * scenematrix);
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

// Only lights have ambient light in the lighting equation of the standard. So Coin's default for
// the whole scene is not used, but a value which was set by the application is.
void
SoX3DSceneP::applyAmbient(SoState * state)
{
  if (!state->isElementEnabled(SoEnvironmentElement::getClassStackIndex())) return;
  struct Values {
    float intensity, visibility, start;
    SbColor ambient, fogcolor;
    SbVec3f attenuation;
    int32_t type;
  } now, standard;
  SoEnvironmentElement::get(state, now.intensity, now.ambient, now.attenuation, now.type, now.fogcolor, now.visibility, now.start);
  SoEnvironmentElement::getDefault(standard.intensity, standard.ambient, standard.attenuation, standard.type,
                                   standard.fogcolor, standard.visibility, standard.start);
  if (now.intensity != standard.intensity || now.ambient != standard.ambient) return;
  SoEnvironmentElement::set(state, PUBLIC(this), 0.0f, now.ambient, now.attenuation, now.type, now.fogcolor, now.visibility, now.start);
}

// Sets the fog for everything except the background.
void
SoX3DSceneP::applyFog(SoState * state, const Layer & layer)
{
  SoX3DFog * fog = static_cast<SoX3DFog *>(layer.stacks[FOG].getBound());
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
SoX3DSceneP::updateCollisions(Layer & layer, const SbVec3f & position, const SbTime & now)
{
  if (layer.collisions.empty()) return;
  const SbVec3f move = position - layer.lastviewer;
  const float distance = move.length();
  if (layer.hasposition && distance < 1e-6f) return; // it has only turned
  const SbBool known = layer.hasposition;
  layer.hasposition = TRUE;
  const SbVec3f previous = layer.lastviewer;
  layer.lastviewer = position;
  if (!known) return;

  SoX3DNavigationInfo * info = static_cast<SoX3DNavigationInfo *>(layer.stacks[NAVIGATIONINFO].getBound());
  const float size = info && info->avatarSize.getNum() ? info->avatarSize[0] : 0.25f;
  // After a while it is more likely that the viewer was moved to another place.
  const SbVec3f start = layer.view.hasprevious ? previous : position;
  const SbVec3f end = position + move * (size / distance);

  std::vector<std::pair<SoX3DCollision *, SbBool> > updates;
  std::map<SoX3DCollision *, std::vector<Chain> >::const_iterator it;
  for (it = layer.collisions.begin(); it != layer.collisions.end(); ++it) {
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
SoX3DSceneP::setView(SoState * state, Layer & layer)
{
  if (layer.environmental.empty() && layer.collisions.empty()) return;
  const SbMatrix toworld = SoModelMatrixElement::get(state);
  const SbMatrix toeye = toworld * SoViewingMatrixElement::get(state);
  const SbMatrix toclip = toeye * SoProjectionMatrixElement::get(state);
  if (layer.hasview && toclip == layer.view.scenetoclip) return;
  if (toeye.det4() == 0.0f) return;
  layer.view.scenetoclip = toclip;
  layer.view.cameratoscene = toeye.inverse();
  layer.hasview = TRUE;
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
  SoGetBoundingBoxAction action(this->region);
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
  // The events can change the scene, so everything is computed before them.
  struct Update { SoX3DEnvironmentalSensorNode * node; std::shared_ptr<SoX3DView> view; std::vector<SbMatrix> matrices; };
  std::vector<Update> updates;
  std::vector<std::pair<const SoNode *, SbVec3f> > positions; // of the viewer, in each layer
  std::set<const SoNode *> known;
  const SbTime now = SbTime::getTimeOfDay();
  SbBool ready = TRUE;
  std::map<const SoNode *, std::unique_ptr<Layer> >::iterator current;
  for (current = this->alllayers.begin(); current != this->alllayers.end(); ++current) {
    Layer & layer = *current->second;
    if (!this->isDisplayed(layer)) continue;
    if (!layer.hasview) {
      if (!layer.environmental.empty() || !layer.collisions.empty()) ready = FALSE;
      continue;
    }
    layer.view.hasprevious = layer.view.hasprevious && now - layer.view.time < SbTime(0.25);
    layer.view.previoustime = layer.view.time;
    layer.view.time = now;
    layer.view.hascenter = FALSE;
    SoX3DNavigationInfo * info = static_cast<SoX3DNavigationInfo *>(layer.stacks[NAVIGATIONINFO].getBound());
    SoNode * viewpoint = layer.stacks[VIEWPOINT].getBound();
    // Both kinds of viewpoints have this field.
    const SoField * center = viewpoint ? viewpoint->getField("centerOfRotation") : NULL;
    if (info && center && center->isOfType(SoSFVec3f::getClassTypeId()) && info->type.find("LOOKAT") >= 0) {
      layer.view.hascenter = TRUE;
      this->getMatrix(this->chains[viewpoint]).multVecMatrix(static_cast<const SoSFVec3f *>(center)->getValue(), layer.view.center);
    }
    else if (info && viewpoint && viewpoint->isOfType(SoX3DGeoViewpoint::getClassTypeId()) && info->type.find("LOOKAT") >= 0) {
      layer.view.hascenter = TRUE;
      layer.view.center = static_cast<SoX3DGeoViewpoint *>(viewpoint)->getCenter(this->getMatrix(this->chains[viewpoint]));
    }
    SbVec3f position;
    layer.view.cameratoscene.multVecMatrix(SbVec3f(0.0f, 0.0f, 0.0f), position);
    positions.push_back(std::make_pair(current->first, position));

    const std::shared_ptr<SoX3DView> view(new SoX3DView(layer.view));
    EnvironmentalSensors::const_iterator it;
    for (it = layer.environmental.begin(); it != layer.environmental.end(); ++it) {
      if (!known.insert(it->first).second) continue; // it is also in another layer
      Update update;
      update.node = it->first;
      update.view = view;
      for (size_t i = 0; i < it->second.size(); i++) {
        const SbMatrix matrix = this->getMatrix(it->second[i]);
        if (matrix.det4() != 0.0f) update.matrices.push_back(matrix);
      }
      updates.push_back(update);
      if (it->first->isOfType(SoX3DTransformSensor::getClassTypeId())) this->setTarget(static_cast<SoX3DTransformSensor *>(it->first));
      if (this->updated.insert(it->first).second) it->first->ref();
    }
  }
  // Those which have been removed, or are in a layer which is not displayed any more.
  std::vector<SoX3DEnvironmentalSensorNode *> removed;
  std::set<SoX3DEnvironmentalSensorNode *>::const_iterator old;
  for (old = this->updated.begin(); old != this->updated.end() && ready; ++old) {
    if (known.count(*old)) continue;
    Update update;
    update.node = *old;
    update.view.reset(new SoX3DView(this->layers[0]->view));
    update.view->time = now;
    updates.push_back(update);
    removed.push_back(*old);
  }

  if (!updates.empty()) {
    const SoX3DEvents::Scope scope(now);
    for (size_t i = 0; i < updates.size(); i++) {
      const std::vector<SbMatrix> & matrices = updates[i].matrices;
      updates[i].node->update(*updates[i].view, matrices.empty() ? NULL : &matrices[0], int(matrices.size()));
    }
  }
  for (size_t i = 0; i < removed.size(); i++) {
    this->updated.erase(removed[i]);
    removed[i]->unref();
  }
  for (size_t i = 0; i < positions.size(); i++) {
    this->sync(); // the events may have changed the scene
    const std::map<const SoNode *, std::unique_ptr<Layer> >::iterator it = this->alllayers.find(positions[i].first);
    if (it == this->alllayers.end()) continue;
    Layer & layer = *it->second;
    layer.view.previousposition = positions[i].second;
    this->updateCollisions(layer, positions[i].second, now);
    if (this->alllayers.count(positions[i].first)) this->alllayers[positions[i].first]->view.hasprevious = TRUE;
  }
}

// Finds the shapes a pick sensor can find.
void
SoX3DSceneP::findObjects(SoX3DPickSensorNode * picksensor, const std::vector<Chain> & places, SoX3DPickQuery & query)
{
  if (!picksensor->enabled.getValue() || !picksensor->pickingGeometry.getValue()) return;
  std::set<const SoNode *> above;
  std::set<int> found; // the layers it is in
  for (size_t i = 0; i < places.size(); i++) {
    const SoNode * node = PUBLIC(this);
    found.insert(this->layerset && places[i].size() > 1 && places[i][0] == this->layersetindex ? places[i][1] + 1 : 0);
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
      // Each layer has its own coordinate system.
      const int ordinal = this->layerset && chains[j].size() > 1 && chains[j][0] == this->layersetindex ? chains[j][1] + 1 : 0;
      if (!found.count(ordinal) || (this->layers[ordinal]->node && !this->layers[ordinal]->node->isPickable.getValue())) continue;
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
  Returns the bound viewpoint of the active layer, or \c NULL if there is none.
*/
SoX3DViewpointNode *
SoX3DScene::getBoundViewpoint(void)
{
  PRIVATE(this)->sync();
  return static_cast<SoX3DViewpointNode *>(PRIVATE(this)->getActiveLayer().stacks[SoX3DSceneP::VIEWPOINT].getBound());
}

/*!
  Returns the bound navigation information of the active layer, or \c NULL if there is none.
*/
SoX3DNavigationInfo *
SoX3DScene::getBoundNavigationInfo(void)
{
  PRIVATE(this)->sync();
  return static_cast<SoX3DNavigationInfo *>(PRIVATE(this)->getActiveLayer().stacks[SoX3DSceneP::NAVIGATIONINFO].getBound());
}

/*!
  Returns the bound background of the active layer, or \c NULL if there is none.
*/
SoX3DBackgroundNode *
SoX3DScene::getBoundBackground(void)
{
  PRIVATE(this)->sync();
  return static_cast<SoX3DBackgroundNode *>(PRIVATE(this)->getActiveLayer().stacks[SoX3DSceneP::BACKGROUND].getBound());
}

/*!
  Returns a camera which is set to the bound viewpoint, and follows it when it
  changes. It is not part of the scene, and must have the same coordinate system.
  Changes to it by a viewer are kept, as offsets from the viewpoint, until another
  viewpoint is bound. The near and far distances are not set.

  If an SoX3DGeoViewpoint is bound, the camera is relative to getGeoOrigin().

  If there are layers, it is for the active one. See SoX3DLayerSet.
*/
SoPerspectiveCamera *
SoX3DScene::getCamera(void)
{
  PRIVATE(this)->sync();
  if (!PRIVATE(this)->camera) {
    const SoX3DSceneP::Layer & active = PRIVATE(this)->getActiveLayer();
    PRIVATE(this)->camera = new SoX3DCamera;
    PRIVATE(this)->camera->ref();
    SoX3DSceneP::copyView(PRIVATE(this)->camera, active.camera);
    PRIVATE(this)->activenode = active.node;
  }
  PRIVATE(this)->sync();
  return PRIVATE(this)->camera;
}

/*!
  Returns the geocentric coordinates of the origin of the scene, in meters.

  This is 0 0 0, except when an SoX3DGeoViewpoint without an SoX3DGeoOrigin is bound, and getCamera() has been called. Then
  it is a place near to the camera, as single precision is not enough for something the size of the earth. All of the
  scene is moved, also nodes which do not have geographic coordinates. It stays the same until the camera has
  moved several kilometers. The camera and the scene are changed at the same time, so this can not be
  seen. But positions in the coordinate system the scene is in, like those from SoPickedPoint::getPoint(), are relative to it.

  If there are layers, it is for the active one. Each layer has its own.
*/
SbVec3d
SoX3DScene::getGeoOrigin(void)
{
  PRIVATE(this)->sync();
  const SbVec3f & shift = PRIVATE(this)->getActiveLayer().shift;
  return SbVec3d(0.0, 0.0, 0.0) - to_double(shift);
}

/*!
  Returns the speed a viewer should move with, in meters per second. This is that of the bound SoX3DNavigationInfo, or
  depends on the height if an SoX3DGeoViewpoint is bound. Coin does not use it.
*/
float
SoX3DScene::getNavigationSpeed(void)
{
  PRIVATE(this)->sync();
  const SoX3DSceneP::Layer & active = PRIVATE(this)->getActiveLayer();
  const SoNode * viewpoint = active.stacks[SoX3DSceneP::VIEWPOINT].getBound();
  if (viewpoint && viewpoint->isOfType(SoX3DGeoViewpoint::getClassTypeId())) {
    return static_cast<const SoX3DGeoViewpoint *>(viewpoint)->getSpeed(this->getCamera()->position.getValue(),
                                                                       PRIVATE(this)->getMatrix(PRIVATE(this)->chains[viewpoint]));
  }
  const SoNode * info = active.stacks[SoX3DSceneP::NAVIGATIONINFO].getBound();
  return info ? static_cast<const SoX3DNavigationInfo *>(info)->speed.getValue() : 1.0f;
}

/*!
  Returns the bound fog of the active layer, or \c NULL if there is none.
*/
SoX3DFog *
SoX3DScene::getBoundFog(void)
{
  PRIVATE(this)->sync();
  return static_cast<SoX3DFog *>(PRIVATE(this)->getActiveLayer().stacks[SoX3DSceneP::FOG].getBound());
}

// The part of what is drawn on which is for a layer.
SbViewportRegion
SoX3DSceneP::getRegion(const Layer & layer, const SbViewportRegion & surface) const
{
  SoNode * node = layer.node && !layer.isLayout() ? layer.node->viewport.getValue() : NULL;
  if (!node || !node->isOfType(SoX3DViewport::getClassTypeId())) return surface;
  const SoMFFloat & boundary = static_cast<const SoX3DViewport *>(node)->clipBoundary;
  if (boundary.getNum() < 4) return surface;
  const SbVec2s origin = surface.getViewportOriginPixels(), pixels = surface.getViewportSizePixels();
  short low[2], high[2];
  for (int i = 0; i < 2; i++) {
    low[i] = short(std::floor(origin[i] + SbClamp(boundary[i * 2], 0.0f, 1.0f) * pixels[i] + 0.5f));
    high[i] = short(std::floor(origin[i] + SbClamp(boundary[i * 2 + 1], 0.0f, 1.0f) * pixels[i] + 0.5f));
    if (high[i] <= low[i]) return surface; // nothing is visible
  }
  SbViewportRegion region = surface;
  region.setViewportPixels(low[0], low[1], short(high[0] - low[0]), short(high[1] - low[1]));
  return region;
}

SoX3DLayers::Current
SoX3DSceneP::getCurrent(const int ordinal, const SbViewportRegion & surface) const
{
  SoX3DLayers::Current result;
  result.scene = PUBLIC(this);
  result.layerset = this->layerset;
  result.ordinal = ordinal;
  result.surface = surface;
  result.hascamera = FALSE;
  const Layer & layer = *this->layers[ordinal];
  result.isexternal = &layer == &this->getActiveLayer() && !layer.isLayout();
  return result;
}

// Sets up the camera of a layer which does not have that of the application. The near and far
// planes are around what is in it.
void
SoX3DSceneP::setupClipping(const Layer & layer, const SoX3DLayers::Current & current)
{
  SoX3DCamera * camera = layer.camera;
  if (layer.isLayout()) {
    // The units are pixels.
    const SbVec2s size = current.surface.getViewportSizePixels();
    camera->orthographic = TRUE;
    camera->extent = SbVec4f(size[0] * -0.5f, size[1] * -0.5f, size[0] * 0.5f, size[1] * 0.5f);
    camera->orientation = SbRotation::identity();
  }
  SbBox3f box;
  {
    SoX3DLayers::Current other = current;
    other.hascamera = TRUE;
    const SoX3DLayers::Scope scope(other);
    // The camera is for the nodes with a size in pixels.
    SoGroup * root = new SoGroup;
    root->ref();
    root->addChild(layer.camera);
    root->addChild(PUBLIC(this));
    SoGetBoundingBoxAction action(this->getRegion(layer, current.surface));
    action.apply(root);
    box = action.getBoundingBox();
    root->unref();
  }
  if (layer.isLayout()) {
    camera->position.setValue(0.0f, 0.0f, box.isEmpty() ? 10.0f : box.getMax()[2] + SbMax(box.getMax()[2] - box.getMin()[2], 1.0f));
  }
  float nearest = 0.1f, farthest = 100.0f;
  if (!box.isEmpty()) {
    SbMatrix matrix;
    matrix.setTranslate(-camera->position.getValue());
    SbMatrix turned;
    turned.setRotate(camera->orientation.getValue().inverse());
    matrix.multRight(turned);
    SbXfBox3f seen(box);
    seen.transform(matrix);
    const SbBox3f local = seen.project();
    const float margin = SbMax(local.getMax()[2] - local.getMin()[2], std::fabs(local.getMin()[2]) * 1e-3f) * 0.01f;
    const float low = -local.getMax()[2] - margin, high = -local.getMin()[2] + margin;
    const SoX3DNavigationInfo * info = static_cast<SoX3DNavigationInfo *>(layer.stacks[NAVIGATIONINFO].getBound());
    if (high > 0.0f) {
      farthest = high;
      if (info && info->visibilityLimit.getValue() > 0.0f && !layer.isLayout()) farthest = SbMin(farthest, info->visibilityLimit.getValue());
      nearest = SbMax(low, farthest * 1e-4f);
      if (nearest >= farthest) nearest = farthest * 1e-4f;
    }
  }
  camera->nearDistance = nearest;
  camera->farDistance = farthest;
}

// Sets the view for a layer in the state.
void
SoX3DSceneP::setupView(SoAction * action, const int ordinal, const SbViewportRegion & surface)
{
  if (!this->layerset) return;
  SoState * state = action->getState();
  SoX3DLayoutElement::Values values = SoX3DLayoutElement::get(state);
  values.hassurface = TRUE;
  values.surface = surface;
  SoX3DLayoutElement::set(state, values);
  if (SoX3DLayers::get().scene == PUBLIC(this) && SoX3DLayers::get().hascamera) return;
  if (!state->isElementEnabled(SoViewVolumeElement::getClassStackIndex()) ||
      !state->isElementEnabled(SoViewportRegionElement::getClassStackIndex())) return;

  const Layer & layer = *this->layers[ordinal];
  const SoX3DLayers::Current current = this->getCurrent(ordinal, surface);
  const SbViewportRegion region = this->getRegion(layer, surface);
  const SbBool same = region == surface;
  if (!same) SoViewportRegionElement::set(state, region);
  if (!current.isexternal) {
    this->setupClipping(layer, current);
    if (action->isOfType(SoRayPickAction::getClassTypeId())) layer.camera->rayPick(static_cast<SoRayPickAction *>(action));
    else if (action->isOfType(SoHandleEventAction::getClassTypeId())) layer.camera->handleEvent(static_cast<SoHandleEventAction *>(action));
    else layer.camera->SoCamera::doAction(action);
    return;
  }
  if (same) return;

  // The camera has set the view for the shape of all of the window. It keeps its angle for the
  // shorter side, as with SoCamera::ADJUST_CAMERA.
  SbViewVolume volume = SoViewVolumeElement::get(state);
  if (!(volume.getDepth() > 0.0f) || !(volume.getWidth() > 0.0f) || !(volume.getHeight() > 0.0f)) return;
  const float aspect = volume.getWidth() / volume.getHeight(), wanted = region.getViewportAspectRatio();
  const float height = SbMin(aspect, 1.0f) / SbMin(wanted, 1.0f);
  volume.scaleHeight(height);
  volume.scaleWidth(height * wanted / aspect);
  SoViewVolumeElement::set(state, PUBLIC(this), volume);
  if (state->isElementEnabled(SoProjectionMatrixElement::getClassStackIndex())) {
    SbMatrix affine, projection;
    volume.getMatrices(affine, projection);
    SoProjectionMatrixElement::set(state, PUBLIC(this), projection);
  }
  if (state->isElementEnabled(SoCullElement::getClassStackIndex())) SoCullElement::setViewVolume(state, volume);
  if (action->isOfType(SoRayPickAction::getClassTypeId())) static_cast<SoRayPickAction *>(action)->computeWorldSpaceRay();
}

// Traverses what is in a layer. The scope for it must be there.
void
SoX3DSceneP::traverse(SoAction * action, const int ordinal)
{
  if (this->others.count(ordinal)) return;
  SoChildList * children = PUBLIC(this)->getChildren();
  SoState * state = action->getState();
  const SbBool shifted = this->layers[ordinal]->isShifted();
  if (shifted) {
    state->push();
    SoX3DGeo::apply(state, PUBLIC(this), this->layers[ordinal]->getShift());
  }
  if (ordinal > 0) children->traverse(action, this->layersetindex);
  else {
    for (int i = 0; i < children->getLength() && !action->hasTerminated(); i++) {
      if (i != this->layersetindex || !this->layerset) children->traverse(action, i);
    }
  }
  if (shifted) state->pop();
}

// The number of the layer which the path of the action goes to.
int
SoX3DSceneP::getPathLayer(SoAction * action) const
{
  if (!this->layerset) return 0;
  const SoPath * path = NULL;
  if (action->getWhatAppliedTo() == SoAction::PATH) path = action->getPathAppliedTo();
  else if (action->getWhatAppliedTo() == SoAction::PATH_LIST) path = (*action->getPathListAppliedTo())[0];
  if (!path) return 0;
  const SoFullPath * full = static_cast<const SoFullPath *>(path);
  for (int i = 0; i < full->getLength(); i++) {
    if (full->getNode(i) != PUBLIC(this)) continue;
    const int ordinal = PUBLIC(this)->getPickedLayer(path, i);
    return ordinal < int(this->layers.size()) ? ordinal : 0;
  }
  return 0;
}

// Draws a layer with the view in the state.
void
SoX3DSceneP::render(SoGLRenderAction * action, const int ordinal, const std::function<void (void)> & traversal)
{
  Layer & layer = *this->layers[ordinal];
  SoState * state = action->getState();
  if (!SoX3DCubeMaps::isRendering()) this->setView(state, layer);
  {
    state->push();
    const SbBool first = !action->isRenderingDelayedPaths() && !action->isRenderingTranspPaths();
    if (layer.node && first) {
      // This is only for the part of the window. The background uses the matrix itself.
      const SbMatrix matrix = SoModelMatrixElement::get(state);
      layer.node->applyLayout(state);
      SoModelMatrixElement::set(state, layer.node, matrix);
    }
    const SoX3DLayoutElement::Scissor scissor(state);
    this->renderBackground(action, layer);
    state->pop();
  }
  state->push();
  this->applyAmbient(state);
  this->applyFog(state, layer);
  this->addScoped(action, layer, &SoNode::GLRender);
  traversal();
  state->pop();
}

// Draws a layer with an action of its own. So its transparent objects are drawn before what is
// in the layers over it.
void
SoX3DSceneP::renderNested(SoGLRenderAction * action, const int ordinal, const SbViewportRegion & surface, const SoPath * rest)
{
  const Layer & layer = *this->layers[ordinal];
  SoX3DLayers::Current current = this->getCurrent(ordinal, surface);
  SoGLRenderAction nested(current.isexternal ? action->getViewportRegion() : this->getRegion(layer, surface));
  nested.setCacheContext(action->getCacheContext());
  nested.setTransparencyType(action->getTransparencyType());
  nested.setTransparentDelayedObjectRenderType(action->getTransparentDelayedObjectRenderType());
  nested.setSortedLayersNumPasses(action->getSortedLayersNumPasses());
  nested.setSmoothing(action->isSmoothing());
  nested.setRenderingIsRemote(action->getRenderingIsRemote());
  nested.setDelayedObjDepthWrite(action->getDelayedObjDepthWrite());

  SoPath * path;
  SoSeparator * root = NULL;
  if (current.isexternal) path = action->getCurPath()->copy(); // has the camera and all else of the application
  else {
    this->setupClipping(layer, current);
    current.hascamera = TRUE;
    root = new SoSeparator;
    root->ref();
    root->renderCaching = SoSeparator::OFF;
    root->addChild(layer.camera);
    const SoX3DNavigationInfo * info = static_cast<SoX3DNavigationInfo *>(layer.stacks[NAVIGATIONINFO].getBound());
    if (!info || info->headlight.getValue()) {
      SoDirectionalLight * light = new SoDirectionalLight;
      SbVec3f direction;
      layer.camera->orientation.getValue().multVec(SbVec3f(0.0f, 0.0f, -1.0f), direction);
      light->direction = direction;
      root->addChild(light);
    }
    root->addChild(PUBLIC(this));
    path = new SoPath(root);
    path->append(root->getNumChildren() - 1);
  }
  path->ref();
  if (rest) {
    const SoFullPath * full = static_cast<const SoFullPath *>(rest);
    for (int i = 1; i < full->getLength(); i++) path->append(full->getIndex(i));
  }
  {
    const SoX3DLayers::Scope scope(current);
    nested.apply(path);
  }
  path->unref();
  if (root) root->unref();
}

// Draws the layers, or only the one which the path of the action goes to.
void
SoX3DSceneP::renderLayers(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  const SoX3DLayers::Current & known = SoX3DLayers::get();
  if (known.scene == PUBLIC(this)) {
    // renderNested() or SoX3DCubeMaps has started this.
    const int ordinal = known.ordinal < int(this->layers.size()) ? known.ordinal : 0;
    state->push();
    this->setupView(action, ordinal, known.surface);
    this->render(action, ordinal, [&]() { this->traverse(action, ordinal); });
    state->pop();
    return;
  }
  const SbViewportRegion surface = SoViewportRegionElement::get(state);
  this->region = surface;
  const int active = this->getActive();
  const auto renderdirect = [&](const int ordinal) {
    state->push();
    this->setupView(action, ordinal, surface);
    const SoX3DLayers::Scope scope(this->getCurrent(ordinal, surface));
    this->render(action, ordinal, [&]() { this->traverse(action, ordinal); });
    state->pop();
  };

  std::vector<int> order = this->getOrder();
  SoPath * rest = NULL;
  if (action->getCurPathCode() == SoAction::IN_PATH) {
    const SoPath * applied = NULL;
    if (action->getWhatAppliedTo() == SoAction::PATH) applied = action->getPathAppliedTo();
    else if (action->getWhatAppliedTo() == SoAction::PATH_LIST) applied = (*action->getPathListAppliedTo())[0];
    const SoFullPath * full = static_cast<const SoFullPath *>(applied);
    int first = 0;
    while (full && first < full->getLength() && full->getNode(first) != PUBLIC(this)) first++;
    int ordinal = 0;
    if (full && first + 1 < full->getLength()) {
      if (full->getNode(first + 1) == this->layerset && first + 2 < full->getLength()) ordinal = full->getIndex(first + 2) + 1;
      rest = full->copy(first);
      rest->ref();
    }
    order.assign(1, ordinal < int(this->layers.size()) ? ordinal : 0);
  }
  if (order.size() == 1 && order[0] == active && !this->layers[active]->isLayout()) {
    renderdirect(active);
    if (rest) rest->unref();
    return;
  }

  // The nested actions change what a cache would have to know.
  if (state->isCacheOpen()) SoCacheElement::invalidate(state);
  SoGLCacheContextElement::shouldAutoCache(state, SoGLCacheContextElement::DONT_AUTO_CACHE);
  const cc_glglue * glue = cc_glglue_instance(SoGLCacheContextElement::get(state));
  for (size_t i = 0; i < order.size(); i++) {
    if (this->others.count(order[i])) continue;
    const SoX3DNestedRender saved(glue);
    SoX3DNestedRender::reset(glue);
    if (i > 0) {
      const SbVec2s origin = surface.getViewportOriginPixels(), size = surface.getViewportSizePixels();
      glScissor(origin[0], origin[1], size[0], size[1]);
      glEnable(GL_SCISSOR_TEST);
      glClear(GL_DEPTH_BUFFER_BIT);
      glDisable(GL_SCISSOR_TEST);
    }
    this->renderNested(action, order[i], surface, rest);
  }
  if (rest) rest->unref();
}

// Whether the application has set the ray, instead of a place in the window. The ray must be
// computed again after this.
SbBool
SoX3DSceneP::isRaySet(SoRayPickAction * action)
{
  SbVec3f position, direction, otherposition, otherdirection;
  if (!SoX3DLayoutElement::getWorldRay(action, position, direction)) return FALSE;
  // One which is set does not change with the view.
  SoState * state = action->getState();
  state->push();
  SbViewVolume volume;
  volume.ortho(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f);
  volume.translateCamera(position + SbVec3f(10.0f, 20.0f, 30.0f));
  SoViewVolumeElement::set(state, NULL, volume);
  action->computeWorldSpaceRay();
  const SbBool known = SoX3DLayoutElement::getWorldRay(action, otherposition, otherdirection);
  state->pop();
  return known && position == otherposition && direction == otherdirection;
}

// The number of the layer something is in. The scene is at the index \a first of the path.
int
SoX3DScene::getPickedLayer(const SoPath * path, const int first) const
{
  const SoFullPath * full = static_cast<const SoFullPath *>(path);
  if (!PRIVATE(this)->layerset || first + 2 >= full->getLength() || full->getNode(first + 1) != PRIVATE(this)->layerset) return 0;
  return full->getIndex(first + 2) + 1;
}

// Whether a node, with a path from the scene, is in the layer the viewer moves in.
SbBool
SoX3DScene::isActiveLayer(const SoPath * path) const
{
  return this->getPickedLayer(path, 0) == PRIVATE(this)->getActive();
}

// The ray for the place of an event, as it is seen in a layer.
SbLine
SoX3DScene::getEventRay(SoHandleEventAction * action, const int layer)
{
  SoState * state = action->getState();
  const SbViewportRegion surface = SoViewportRegionElement::get(state);
  SbLine ray;
  state->push();
  const int ordinal = layer < int(PRIVATE(this)->layers.size()) ? layer : 0;
  PRIVATE(this)->setupView(action, ordinal, surface);
  const SbViewportRegion region = PRIVATE(this)->layerset ? SoViewportRegionElement::get(state) : action->getViewportRegion();
  SoViewVolumeElement::get(state).projectPointToLine(action->getEvent()->getNormalizedPosition(region), ray);
  state->pop();
  return ray;
}

// Doc in parent
void
SoX3DScene::callback(SoCallbackAction * action)
{
  PRIVATE(this)->sync(TRUE);
  SoState * state = action->getState();
  if (!PRIVATE(this)->layerset) {
    state->push();
    PRIVATE(this)->addScoped(action, *PRIVATE(this)->layers[0], &SoNode::callback);
    if (PRIVATE(this)->layers[0]->isShifted()) PRIVATE(this)->traverse(action, 0);
    else inherited::callback(action);
    state->pop();
    return;
  }
  const SbViewportRegion surface = SoViewportRegionElement::get(state);
  const std::vector<int> displayed = PRIVATE(this)->getDisplayed();
  for (size_t i = 0; i < displayed.size() && !action->hasTerminated(); i++) {
    state->push();
    PRIVATE(this)->setupView(action, displayed[i], surface);
    const SoX3DLayers::Scope scope(PRIVATE(this)->getCurrent(displayed[i], surface));
    PRIVATE(this)->addScoped(action, *PRIVATE(this)->layers[displayed[i]], &SoNode::callback);
    PRIVATE(this)->traverse(action, displayed[i]);
    state->pop();
  }
}

// Doc in parent
void
SoX3DScene::getBoundingBox(SoGetBoundingBoxAction * action)
{
  PRIVATE(this)->sync(TRUE);
  SoState * state = action->getState();
  SoChildList * children = this->getChildren();
  const auto traversechildren = [&](const std::function<SbBool (const int)> & isincluded) {
    SbVec3f center(0.0f, 0.0f, 0.0f);
    int num = 0;
    for (int i = 0; i < children->getLength(); i++) {
      if (!isincluded(i)) continue;
      children->traverse(action, i);
      if (!action->isCenterSet()) continue;
      center += action->getCenter();
      num++;
      action->resetCenter();
    }
    if (num) action->setCenter(center / float(num), FALSE);
  };
  const SbBool inpath = action->getCurPathCode() == SoAction::IN_PATH;
  if (!PRIVATE(this)->layerset || inpath) {
    const SoX3DSceneP::Layer & layer = *PRIVATE(this)->layers[inpath ? PRIVATE(this)->getPathLayer(action) : 0];
    if (!layer.isShifted()) {
      inherited::getBoundingBox(action);
      return;
    }
    state->push();
    SoX3DGeo::apply(state, this, layer.getShift());
    traversechildren([](const int) { return TRUE; });
    state->pop();
    return;
  }
  // The coordinate systems of the others have nothing to do with this one.
  SoX3DLayers::Current current = SoX3DLayers::get();
  if (current.scene != this) current = PRIVATE(this)->getCurrent(PRIVATE(this)->getActive(), SoViewportRegionElement::get(action->getState()));
  const SoX3DLayers::Scope scope(current);
  if (PRIVATE(this)->others.count(current.ordinal)) return;
  state->push();
  const SoX3DSceneP::Layer & layer = *PRIVATE(this)->layers[current.ordinal];
  if (layer.isShifted()) SoX3DGeo::apply(state, this, layer.getShift());
  SoX3DLayoutElement::Values values = SoX3DLayoutElement::get(state);
  values.hassurface = TRUE;
  values.surface = current.surface;
  SoX3DLayoutElement::set(state, values);
  traversechildren([&](const int i) { return (i == PRIVATE(this)->layersetindex) == (current.ordinal > 0); });
  state->pop();
}

// Doc in parent
void
SoX3DScene::GLRenderBelowPath(SoGLRenderAction * action)
{
  PRIVATE(this)->sync(TRUE);
  const SbBool delayed = action->isRenderingDelayedPaths() || action->isRenderingTranspPaths();
  if (!delayed && SoX3DTraversal::Frame::get() == 0 && ++PRIVATE(this)->frame == 0) PRIVATE(this)->frame = 1;
  const SoX3DTraversal::Frame frame(PRIVATE(this)->frame);
  SoX3DCubeMaps::Scope maps(this);
  if (PRIVATE(this)->layerset) PRIVATE(this)->renderLayers(action);
  else {
    if (!SoX3DCubeMaps::isRendering()) PRIVATE(this)->region = SoViewportRegionElement::get(action->getState());
    PRIVATE(this)->render(action, 0, [&]() {
      // Caches and culling of the scene as a whole would need the large coordinates.
      if (PRIVATE(this)->layers[0]->isShifted()) PRIVATE(this)->traverse(action, 0);
      else this->inherited::GLRenderBelowPath(action);
    });
  }
  if (!delayed) maps.finish(action);
}

// Doc in parent
void
SoX3DScene::GLRenderInPath(SoGLRenderAction * action)
{
  PRIVATE(this)->sync(TRUE);
  const SbBool delayed = action->isRenderingDelayedPaths() || action->isRenderingTranspPaths();
  if (!delayed && SoX3DTraversal::Frame::get() == 0 && ++PRIVATE(this)->frame == 0) PRIVATE(this)->frame = 1;
  const SoX3DTraversal::Frame frame(PRIVATE(this)->frame);
  SoX3DCubeMaps::Scope maps(this);
  if (PRIVATE(this)->layerset) PRIVATE(this)->renderLayers(action);
  else PRIVATE(this)->render(action, 0, [&]() {
      // Caches and culling of the scene as a whole would need the large coordinates.
      if (PRIVATE(this)->layers[0]->isShifted()) PRIVATE(this)->traverse(action, 0);
      else this->inherited::GLRenderInPath(action);
    });
  if (!delayed) maps.finish(action);
}

// Doc in parent
void
SoX3DScene::handleEvent(SoHandleEventAction * action)
{
  PRIVATE(this)->sync(TRUE);
  // The sensors have all events while the button is pressed.
  if (!PRIVATE(this)->pointer.isPressed()) {
    if (!PRIVATE(this)->layerset && PRIVATE(this)->layers[0]->isShifted()) PRIVATE(this)->traverse(action, 0);
    else if (!PRIVATE(this)->layerset) inherited::handleEvent(action);
    else {
      SoState * state = action->getState();
      const SbViewportRegion surface = SoViewportRegionElement::get(state);
      const std::vector<int> displayed = PRIVATE(this)->getDisplayed();
      for (size_t i = displayed.size(); i > 0 && !action->isHandled(); i--) {
        const int ordinal = displayed[i - 1];
        if (ordinal >= int(PRIVATE(this)->layers.size())) continue; // an event has removed it
        state->push();
        PRIVATE(this)->setupView(action, ordinal, surface);
        const SoX3DLayers::Scope scope(PRIVATE(this)->getCurrent(ordinal, surface));
        PRIVATE(this)->traverse(action, ordinal);
        state->pop();
      }
    }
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
  PRIVATE(this)->sync(TRUE);
  SoState * state = action->getState();
  if (!PRIVATE(this)->layerset) {
    state->push();
    PRIVATE(this)->addScoped(action, *PRIVATE(this)->layers[0], &SoNode::rayPick);
    if (PRIVATE(this)->layers[0]->isShifted()) PRIVATE(this)->traverse(action, 0);
    else inherited::rayPick(action);
    state->pop();
    return;
  }
  const SbViewportRegion surface = SoViewportRegionElement::get(state);
  const auto restore = [&]() {
    const SbViewVolume & volume = SoViewVolumeElement::get(state);
    if (volume.getDepth() > 0.0f && volume.getWidth() > 0.0f && volume.getHeight() > 0.0f) action->computeWorldSpaceRay();
  };
  const SbBool isset = SoX3DSceneP::isRaySet(action);
  restore();
  std::vector<int> displayed = PRIVATE(this)->getDisplayed();
  if (isset) displayed.assign(1, PRIVATE(this)->getActive());
  for (size_t i = displayed.size(); i > 0; i--) {
    const int ordinal = displayed[i - 1];
    const SoX3DSceneP::Layer & layer = *PRIVATE(this)->layers[ordinal];
    if (layer.node && !layer.node->isPickable.getValue()) continue;
    if (isset && layer.isLayout()) continue;
    const int num = action->getPickedPointList().getLength();
    const SoPickedPoint * nearest = num ? action->getPickedPoint() : NULL;
    state->push();
    if (!isset) PRIVATE(this)->setupView(action, ordinal, surface);
    {
      const SoX3DLayers::Scope scope(PRIVATE(this)->getCurrent(ordinal, surface));
      PRIVATE(this)->addScoped(action, layer, &SoNode::rayPick);
      PRIVATE(this)->traverse(action, ordinal);
    }
    state->pop();
    restore();
    // What is below this layer is behind it.
    if (action->getPickedPointList().getLength() != num || (num && action->getPickedPoint() != nearest)) break;
  }
}

// Doc in parent
void
SoX3DScene::getMatrix(SoGetMatrixAction * action)
{
  if (action->getCurPathCode() == SoAction::IN_PATH) {
    const SoX3DSceneP::Layer & layer = *PRIVATE(this)->layers[PRIVATE(this)->getPathLayer(action)];
    if (layer.isShifted()) SoX3DGeo::apply(action, layer.getShift());
  }
  if (PRIVATE(this)->independent && !PRIVATE(this)->dirty && SoX3DTraversal::getMatrix(action, *this->getChildren())) return;
  inherited::getMatrix(action);
}

// Doc in parent
void
SoX3DScene::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  if (!PRIVATE(this)->layerset && PRIVATE(this)->layers[0]->isShifted()) PRIVATE(this)->traverse(action, 0);
  else inherited::getPrimitiveCount(action);
}

// Doc in parent
void
SoX3DScene::audioRender(SoAudioRenderAction * action)
{
  if (!PRIVATE(this)->layerset && PRIVATE(this)->layers[0]->isShifted()) PRIVATE(this)->traverse(action, 0);
  else inherited::audioRender(action);
}

// Doc in parent
void
SoX3DScene::notify(SoNotList * list)
{
  if (PRIVATE(this)) {
    // Other changes than to the children are frequent if there are animations.
    const SoNotRec * record = list->getFirstRec();
    const SoBase * base = record ? record->getBase() : NULL;
    if (base && base->isOfType(SoGroup::getClassTypeId()) && !base->isOfType(SoX3DParticleSystem::getClassTypeId()) &&
        ((!base->isOfType(SoX3DChildrenNode::getClassTypeId()) && !base->isOfType(SoX3DHAnimHumanoid::getClassTypeId())) ||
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
