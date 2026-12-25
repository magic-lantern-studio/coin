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
  \class SoToX3DAction SoToX3DAction.h Inventor/X3Dnodes/SoToX3DAction.h
  \brief The SoToX3DAction class makes an X3D scene from an Inventor or VRML97 scene.

  \ingroup coin_X3Dnodes

  \code
  SoToX3DAction convert;
  convert.apply(root);
  SoOutput out;
  if (out.openFile("scene.x3d")) {
    SoX3DWriteAction write(&out);
    write.apply(convert.getX3DSceneGraph());
  }
  \endcode

  Inventor nodes are converted by what they look like. Shapes which X3D does not have
  become an IndexedFaceSet, IndexedLineSet or PointSet, and properties like materials
  are part of each Shape node. VRML97 nodes become the X3D nodes with the same name,
  with their routes and scripts. This works too for nodes which were made from a
  prototype, but the prototype itself is not in the result. X3D nodes are used as
  they are, without a copy.

  Nodes which are used several times are only converted once, if they look the same
  each time. All children of a switch or level of detail are converted.

  There is a warning for what can not be converted, which are mainly:

  \li Engines and other connections between fields of Inventor nodes. The current
  values are used.
  \li Callbacks, shaders and textures for the surroundings.
  \li SoText2 and SoImage, as their size is in pixels.

  Colors of materials are not used in X3D for surfaces with a texture which has
  colors, while Inventor multiplies them.

  \sa SoX3DWriteAction, SoToVRML2Action
*/

#include <Inventor/X3Dnodes/SoToX3DAction.h>

#include <algorithm>
#include <array>
#include <cassert>
#include <cfloat>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <vector>

#include <Inventor/SbMatrix.h>
#include <Inventor/SbViewportRegion.h>
#include <Inventor/SoPath.h>
#include <Inventor/SoPrimitiveVertex.h>
#include <Inventor/X3Dnodes/SoX3DNodes.h>
#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/elements/SoLazyElement.h>
#include <Inventor/elements/SoMultiTextureCoordinateElement.h>
#include <Inventor/elements/SoSwitchElement.h>
#include <Inventor/elements/SoTextureUnitElement.h>
#include <Inventor/engines/SoEngineOutput.h>
#include <Inventor/engines/SoNodeEngine.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/lists/SoEngineOutputList.h>
#include <Inventor/lists/SoFieldList.h>
#include <Inventor/lists/SoPathList.h>
#include <Inventor/misc/SoChildList.h>
#include <Inventor/misc/SoProtoInstance.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/nodes/SoArray.h>
#include <Inventor/nodes/SoAsciiText.h>
#include <Inventor/nodes/SoBumpMap.h>
#include <Inventor/nodes/SoCallback.h>
#include <Inventor/nodes/SoClipPlane.h>
#include <Inventor/nodes/SoCone.h>
#include <Inventor/nodes/SoCube.h>
#include <Inventor/nodes/SoCylinder.h>
#include <Inventor/nodes/SoDirectionalLight.h>
#include <Inventor/nodes/SoEnvironment.h>
#include <Inventor/nodes/SoEventCallback.h>
#include <Inventor/nodes/SoIndexedFaceSet.h>
#include <Inventor/nodes/SoInfo.h>
#include <Inventor/nodes/SoLOD.h>
#include <Inventor/nodes/SoLevelOfDetail.h>
#include <Inventor/nodes/SoMultipleCopy.h>
#include <Inventor/nodes/SoOrthographicCamera.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/nodes/SoPointLight.h>
#include <Inventor/nodes/SoRotation.h>
#include <Inventor/nodes/SoScale.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoShaderProgram.h>
#include <Inventor/nodes/SoSphere.h>
#include <Inventor/nodes/SoSpotLight.h>
#include <Inventor/nodes/SoSwitch.h>
#include <Inventor/nodes/SoTexture2.h>
#include <Inventor/nodes/SoTexture3.h>
#include <Inventor/nodes/SoTextureCoordinateBinding.h>
#include <Inventor/nodes/SoTextureCoordinateDefault.h>
#include <Inventor/nodes/SoTextureCoordinateEnvironment.h>
#include <Inventor/nodes/SoTextureCoordinateFunction.h>
#include <Inventor/nodes/SoTransform.h>
#include <Inventor/nodes/SoTransformSeparator.h>
#include <Inventor/nodes/SoTranslation.h>
#include <Inventor/nodes/SoVertexProperty.h>
#include <Inventor/nodes/SoWWWAnchor.h>
#include <Inventor/nodes/SoWWWInline.h>

#include "actions/SoSubActionP.h"

namespace {

// The part of the scene to which nodes are being added.
struct Open {
  enum Kind {
    GROUP,     // it is not needed for a single node
    TRANSFORM, // of an Inventor node, which is for all that follows it
    OTHER
  };
  Kind kind;
  SoNode * node;
  const SoNode * source;
  int depth; // of the state, or 0 if it is not ended together with it
  std::vector<SoNode *> children;
};

// A property which is not in the state in the form which is needed.
struct Property {
  const SoNode * node;
  int depth;
};

typedef std::vector<int32_t> Indices;

struct Surface {
  Surface(void) : coord(NULL), normal(NULL), color(NULL), texcoord(NULL), colorpervertex(TRUE),
                  normalpervertex(TRUE), material(0) { }
  SoNode * coord, * normal, * color, * texcoord;
  Indices coordindex, normalindex, colorindex, texcoordindex;
  SbBool colorpervertex, normalpervertex;
  int material; // if there is no color
};

// Collects values, which get the same index if they are the same.
template <int NUM> class Values {
public:
  int32_t add(const float * value) {
    std::array<float, NUM> key;
    for (int i = 0; i < NUM; i++) key[i] = value[i] == 0.0f ? 0.0f : value[i]; // not -0
    const std::pair<typename std::map<std::array<float, NUM>, int32_t>::iterator, bool> result =
      this->indices.insert(std::make_pair(key, int32_t(this->list.size())));
    if (result.second) this->list.push_back(key);
    return result.first->second;
  }
  std::vector<std::array<float, NUM> > list;
private:
  std::map<std::array<float, NUM>, int32_t> indices;
};

// What the primitives of a shape are made of.
struct Primitives {
  struct Vertex {
    int32_t coord, normal, texcoord, material;
  };
  Values<3> coords, normals;
  Values<3> texcoords;
  std::vector<Vertex> triangles, lines, points;
};

} // namespace

class SoToX3DActionP {
public:
  SoToX3DActionP(void);
  ~SoToX3DActionP() { this->clear(); }

  void begin(void);
  void end(void);

  SoCallbackAction action;
  SoX3DScene * scene;

private:
  static SoCallbackAction::Response preCB(void * closure, SoCallbackAction *, const SoNode * node) {
    return static_cast<SoToX3DActionP *>(closure)->pre(node);
  }
  static SoCallbackAction::Response postCB(void * closure, SoCallbackAction *, const SoNode * node) {
    static_cast<SoToX3DActionP *>(closure)->post(node);
    return SoCallbackAction::CONTINUE;
  }
  static void triangleCB(void * closure, SoCallbackAction *, const SoPrimitiveVertex * v1,
                         const SoPrimitiveVertex * v2, const SoPrimitiveVertex * v3);
  static void lineCB(void * closure, SoCallbackAction *, const SoPrimitiveVertex * v1, const SoPrimitiveVertex * v2);
  static void pointCB(void * closure, SoCallbackAction *, const SoPrimitiveVertex * v);

  void clear(void);
  void warn(const std::string & message);
  SoState * getState(void) const { return this->action.getState(); }

  // Nodes, which exist until the end of the action.
  template <class Type> Type * create(void);
  SoNode * keep(SoNode * node);
  SoNode * share(const void * key, SoNode * node);
  SoNode * unique(SoNode * node);
  static void copyName(const SoNode * from, SoNode * to);

  void open(const Open::Kind kind, SoNode * node, const SoNode * source, const int depth);
  SoNode * close(void);
  void closeAll(const size_t size) { while (this->opened.size() > size) (void) this->close(); }
  void leave(void);
  void add(SoNode * node) { this->opened.back().children.push_back(node); }

  SoCallbackAction::Response pre(const SoNode * node);
  void post(const SoNode * node);
  SoCallbackAction::Response startShape(const SoShape * node);
  void traverseChildren(const SoNode * node, const SbBool separate);
  SbBool isInPath(void) const { return this->action.getCurPathCode() == SoAction::IN_PATH; }

  // Inventor nodes.
  SoCallbackAction::Response addSwitch(const SoSwitch * node);
  void addLevels(const SoNode * node, const SbVec3f & center, const std::vector<float> & range);
  void addLevelOfDetail(const SoLevelOfDetail * node);
  void addCopies(const SoNode * node, const std::vector<SbMatrix> & matrices);
  void addArray(const SoArray * node);
  void openTransform(const SoNode * node);
  void addLight(const SoLight * node);
  void addCamera(const SoCamera * node);
  void openClipPlane(const SoClipPlane * node);
  void addFog(const SoEnvironment * node);
  void checkSupport(const SoNode * node);

  // Shapes.
  SbBool isPlain(const SoMaterialBinding::Binding part) const;
  SbBool addSolid(const SoShape * node);
  SoNode * createText(const SoAsciiText * node);
  void addFaceSet(const SoIndexedFaceSet * node);
  void addPrimitives(const SoShape * node);
  Primitives::Vertex getVertex(const SoPrimitiveVertex * vertex);
  void addSurface(const SoShape * node, Surface & surface);
  void addEdges(const SoShape * node, SoNode * coord, SoNode * color);
  void addShape(const SoShape * node, SoNode * geometry, const int material, const SbBool surface,
                const SbBool hascolors);
  SoNode * createAppearance(const int material, const SbBool surface, const SbBool hascolors);
  SoNode * createTexture(SoNode *& transform);
  const SoNode * getTexture(void);
  SbBool hasTexture3(void);
  SoNode * createTexture3(const SoTexture3 * source, SoNode *& transform);
  const SoNode * getTextureFunction(void);
  void getColor(const int index, SbColor & color, float & transparency) const;
  int getNumColors(void) const;
  SoNode * createColors(const int num);
  SoNode * getCoordinates(const SbVec3f * values, const int num);
  template <class Node, class Value> SoNode * createValues(const void * key, const Value * values, const int num);

  // VRML97 nodes.
  static const SoX3DTypeInfo::NodeInfo * findInfo(const SoNode * node);
  void addVRML(const SoNode * node, const SoX3DTypeInfo::NodeInfo * info);
  SoNode * copyVRML(const SoNode * node);
  void copyFields(const SoNode * from, SoNode * to, const SoX3DTypeInfo::NodeInfo * info);
  void copyScript(const SoNode * from, SoX3DScript * to);
  void addRoutes(void);
  void addRoute(const SoFieldContainer * container, const SbName & field, SoNode * to, const std::string & tofield);
  void findSources(SoField * field, SoNode * to, const std::string & tofield, const int depth);

  std::vector<SoNode *> nodes;
  std::map<const void *, std::vector<SoNode *> > shared;
  std::map<std::string, SoNode *> known;
  std::vector<Open> opened;
  std::vector<Property> textures, functions;
  std::map<const SoNode *, SoNode *> converted; // the VRML97 nodes
  std::vector<const SoNode *> order;            // of these
  typedef std::pair<const SoNodeEngine *, SbName> Output;
  std::map<const SoField *, std::vector<Output> > outputs; // of these nodes, by the fields they go to
  std::vector<std::pair<const SoNode *, SbMatrix> > transforms;
  std::vector<std::pair<const SoNode *, size_t> > separators;
  std::set<std::string> messages;
  Primitives * primitives;
  const SoVertexProperty * vertexproperty;
  std::vector<const SoNode *> muted; // what is in these is only traversed for the state
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_ACTION_SOURCE(SoToX3DAction);

/*!
  \copydetails SoAction::initClass(void)
*/
void
SoToX3DAction::initClass(void)
{
  SO_ACTION_INTERNAL_INIT_CLASS(SoToX3DAction, SoAction);
}

/*!
  Constructor.
*/
SoToX3DAction::SoToX3DAction(void)
{
  SO_ACTION_CONSTRUCTOR(SoToX3DAction);
  PRIVATE(this) = new SoToX3DActionP;
}

/*!
  Destructor. The scene is deleted if nothing else has a reference to it.
*/
SoToX3DAction::~SoToX3DAction()
{
  if (PRIVATE(this)->scene) PRIVATE(this)->scene->unref();
  delete PRIVATE(this);
}

/*!
  Returns the scene from when the action was applied last, or \c NULL if it was not
  applied yet. The action has a reference to it until it is applied again.
*/
SoX3DScene *
SoToX3DAction::getX3DSceneGraph(void) const
{
  return PRIVATE(this)->scene;
}

// Doc in parent
void
SoToX3DAction::apply(SoNode * node)
{
  PRIVATE(this)->begin();
  PRIVATE(this)->action.apply(node);
  PRIVATE(this)->end();
}

// Doc in parent
void
SoToX3DAction::apply(SoPath * path)
{
  PRIVATE(this)->begin();
  PRIVATE(this)->action.apply(path);
  PRIVATE(this)->end();
}

// Doc in parent
void
SoToX3DAction::apply(const SoPathList & paths, SbBool obeysrules)
{
  PRIVATE(this)->begin();
  if (paths.getLength() > 0) PRIVATE(this)->action.apply(paths, obeysrules);
  PRIVATE(this)->end();
}

// Doc in parent
void
SoToX3DAction::beginTraversal(SoNode *)
{
  assert(0 && "the nodes are traversed by another action");
}

SoToX3DActionP::SoToX3DActionP(void)
  : action(SbViewportRegion(1024, 768)), scene(NULL), primitives(NULL), vertexproperty(NULL)
{
  this->action.addPreCallback(SoNode::getClassTypeId(), preCB, this);
  this->action.addPostCallback(SoNode::getClassTypeId(), postCB, this);
  this->action.addTriangleCallback(SoShape::getClassTypeId(), triangleCB, this);
  this->action.addLineSegmentCallback(SoShape::getClassTypeId(), lineCB, this);
  this->action.addPointCallback(SoShape::getClassTypeId(), pointCB, this);
}

void
SoToX3DActionP::clear(void)
{
  delete this->primitives;
  this->primitives = NULL;
  this->vertexproperty = NULL;
  // From the last one, as others can be in the first ones. What nobody else uses is
  // not in the scene. If there are several with a name, the first one gets it.
  for (size_t i = this->nodes.size(); i > 0; i--) {
    SoNode * node = this->nodes[i - 1];
    if (this->scene && node->getRefCount() > 1 && node->getName() != SbName::empty()) {
      this->scene->setNamedNode(node->getName(), node);
    }
    node->unref();
  }
  this->nodes.clear();
  this->shared.clear();
  this->known.clear();
  this->opened.clear();
  this->textures.clear();
  this->functions.clear();
  this->converted.clear();
  this->order.clear();
  this->outputs.clear();
  this->transforms.clear();
  this->separators.clear();
  this->messages.clear();
  this->muted.clear();
}

void
SoToX3DActionP::begin(void)
{
  if (this->scene) this->scene->unref();
  this->scene = new SoX3DScene;
  this->scene->ref();
  this->scene->setVersion("3.3");
  this->clear();
  this->open(Open::OTHER, NULL, NULL, 0);
}

static SbBool
has_connections(const SoNode * node)
{
  SoFieldList fields, targets;
  const int num = node->getAllFields(fields);
  for (int i = 0; i < num; i++) {
    if (fields[i]->isConnected() || fields[i]->getForwardConnections(targets) > 0) return TRUE;
  }
  return FALSE;
}


void
SoToX3DActionP::end(void)
{
  this->closeAll(1);
  std::vector<SoNode *> children = this->opened.back().children;
  // The scene is a group already.
  if (children.size() == 1 && children[0]->getTypeId() == SoX3DGroup::getClassTypeId() &&
      children[0]->getName() == SbName::empty()) {
    const SoX3DGroup * group = static_cast<const SoX3DGroup *>(children[0]);
    SbBool used = !group->bboxSize.isDefault() || !group->bboxCenter.isDefault();
    for (size_t i = 0; i < this->order.size() && !used; i++) {
      used = this->converted[this->order[i]] == group && has_connections(this->order[i]);
    }
    if (!used) {
      children.clear();
      for (int i = 0; i < group->getNumChildren(); i++) children.push_back(group->getChild(i));
    }
  }
  for (size_t i = 0; i < children.size(); i++) this->scene->addChild(children[i]);
  this->addRoutes();
  this->clear();
}

// The same message is only given once.
void
SoToX3DActionP::warn(const std::string & message)
{
  if (this->messages.insert(message).second) SoDebugError::postWarning("SoToX3DAction", "%s", message.c_str());
}

static std::string
get_type_name(const SoNode * node)
{
  return node->getTypeId().getName().getString();
}

// *************************************************************************
// The nodes of the new scene

SoNode *
SoToX3DActionP::keep(SoNode * node)
{
  node->ref();
  this->nodes.push_back(node);
  return node;
}

template <class Type> Type *
SoToX3DActionP::create(void)
{
  Type * node = new Type;
  this->keep(node);
  return node;
}

void
SoToX3DActionP::copyName(const SoNode * from, SoNode * to)
{
  // What is made from a prototype has the name of its instance.
  const SoProtoInstance * instance = SoProtoInstance::findProtoInstance(from);
  const SbName name = instance && instance->getName() != SbName::empty() ? instance->getName() : from->getName();
  if (name != SbName::empty()) to->setName(name);
}

// Returns an equal node which was made for the same key, or this one.
SoNode *
SoToX3DActionP::share(const void * key, SoNode * node)
{
  static const size_t MAX_COMPARED = 16;
  std::vector<SoNode *> & list = this->shared[key];
  for (size_t i = 0; i < list.size(); i++) {
    if (list[i] == node || (list[i]->getTypeId() == node->getTypeId() && list[i]->getName() == node->getName() &&
                            list[i]->fieldsAreEqual(node))) return list[i];
  }
  if (list.size() < MAX_COMPARED) list.push_back(node);
  return node;
}

// The same for all nodes, which must have few values.
SoNode *
SoToX3DActionP::unique(SoNode * node)
{
  std::string key = get_type_name(node);
  SoFieldList fields;
  const int num = node->getFields(fields);
  for (int i = 0; i < num; i++) {
    if (fields[i]->isOfType(SoSFNode::getClassTypeId())) {
      const SoNode * child = static_cast<const SoSFNode *>(fields[i])->getValue();
      key += "\n" + std::to_string(reinterpret_cast<uintptr_t>(child));
    }
    else {
      SbString text;
      fields[i]->get(text);
      key += std::string("\n") + text.getString();
    }
  }
  return this->known.insert(std::make_pair(key, node)).first->second;
}

void
SoToX3DActionP::open(const Open::Kind kind, SoNode * node, const SoNode * source, const int depth)
{
  Open item;
  item.kind = kind;
  item.node = node;
  item.source = source;
  item.depth = depth;
  this->opened.push_back(item);
}

// Ends the current group, and adds it to the one it is in. Returns NULL if it is
// not needed.
SoNode *
SoToX3DActionP::close(void)
{
  const Open item = this->opened.back();
  this->opened.pop_back();
  SoNode * node = item.node;
  const SbBool hasname = node->getName() != SbName::empty();
  if (item.children.empty() && (item.kind == Open::TRANSFORM || (item.kind == Open::GROUP && !hasname))) return NULL;
  if (item.kind == Open::GROUP && !hasname && item.children.size() == 1 && !item.children[0]->isOfType(SoLight::getClassTypeId())) {
    node = item.children[0]; // a light is only for its group
  }
  else {
    if (!item.children.empty()) {
      SoMFNode * children = static_cast<SoMFNode *>(node->getField("children"));
      std::vector<const SoNode *> values(item.children.begin(), item.children.end());
      children->setValues(0, int(values.size()), &values[0]);
    }
    if (item.source) node = this->share(item.source, node);
  }
  this->add(node);
  return node;
}

// Must be called for each node, as the state can have been restored.
void
SoToX3DActionP::leave(void)
{
  const int depth = this->getState()->getDepth();
  while (this->opened.back().depth > depth) (void) this->close();
  while (!this->textures.empty() && this->textures.back().depth > depth) this->textures.pop_back();
  while (!this->functions.empty() && this->functions.back().depth > depth) this->functions.pop_back();
}

// *************************************************************************
// Traversal

// Traverses the children, each one with the state from before if they are separate.
void
SoToX3DActionP::traverseChildren(const SoNode * node, const SbBool separate)
{
  const SoChildList * children = node->getChildren();
  if (!children) return;
  int num = children->getLength();
  int numindices = 0;
  const int * indices = NULL;
  if (this->action.getPathCode(numindices, indices) == SoAction::IN_PATH) num = numindices;
  else indices = NULL;
  for (int i = 0; i < num && !this->action.hasTerminated(); i++) {
    const int index = indices ? indices[i] : i;
    SoNode * child = (*children)[index];
    const SoAction::PathCode code = this->action.getCurPathCode();
    if (separate) this->getState()->push();
    // It must be one node in a switch.
    const size_t size = this->opened.size();
    if (separate) this->open(Open::GROUP, this->create<SoX3DGroup>(), NULL, 0);
    this->action.pushCurPath(index, child);
    this->action.traverse(child);
    this->action.popCurPath(code);
    if (!separate) continue;
    this->getState()->pop();
    this->closeAll(size + 1);
    // The place of a child must be kept.
    if (!this->close()) this->add(this->unique(this->create<SoX3DGroup>()));
  }
}

SoCallbackAction::Response
SoToX3DActionP::pre(const SoNode * node)
{
  this->leave();
  const int depth = this->getState()->getDepth();

  if (node->isOfType(SoTransformation::getClassTypeId())) {
    // Children of manipulators are not part of the scene.
    this->transforms.push_back(std::make_pair(node, this->action.getModelMatrix()));
    this->muted.push_back(node);
    return SoCallbackAction::CONTINUE;
  }
  if (node->isOfType(SoTransformSeparator::getClassTypeId())) {
    this->separators.push_back(std::make_pair(node, this->opened.size()));
    return SoCallbackAction::CONTINUE;
  }
  if (node->isOfType(SoTexture2::getClassTypeId()) || node->isOfType(SoTexture::getClassTypeId())) {
    if (SoTextureUnitElement::get(this->getState()) != 0) this->warn("Only the first texture unit is converted.");
    else {
      const Property property = { node, depth };
      this->textures.push_back(property);
      if (!node->isOfType(SoTexture2::getClassTypeId()) && !node->isOfType(SoTexture3::getClassTypeId())) {
        this->warn("Textures of type " + get_type_name(node) + " can not be converted.");
      }
    }
    return SoCallbackAction::CONTINUE;
  }
  if (node->isOfType(SoTextureCoordinateFunction::getClassTypeId())) {
    const Property property = { node, depth };
    this->functions.push_back(property);
    return SoCallbackAction::CONTINUE;
  }

  if (!this->muted.empty()) {
    // Only what is needed for the state.
    return node->isOfType(SoShape::getClassTypeId()) ? SoCallbackAction::PRUNE : SoCallbackAction::CONTINUE;
  }

  const std::string type = get_type_name(node);
  if (type.compare(0, 3, "X3D") == 0 || SoX3DTypeInfo::find(node->getTypeId()) ||
      node->isOfType(SoX3DScene::getClassTypeId())) {
    this->add(this->keep(const_cast<SoNode *>(node)));
    return SoCallbackAction::PRUNE;
  }
  if (type.compare(0, 4, "VRML") == 0) {
    const SoX3DTypeInfo::NodeInfo * info = findInfo(node);
    if (info) this->addVRML(node, info);
    else this->warn("X3D has no node like " + type + ".");
    return SoCallbackAction::PRUNE;
  }

  SoFieldList fields;
  const int num = node->getFields(fields);
  for (int i = 0; i < num; i++) {
    if (fields[i]->isConnected()) {
      this->warn("The connections of Inventor nodes are not converted. Their fields have the current values.");
      break;
    }
  }

  if (node->isOfType(SoShape::getClassTypeId())) return this->startShape(static_cast<const SoShape *>(node));
  if (node->isOfType(SoSwitch::getClassTypeId())) return this->addSwitch(static_cast<const SoSwitch *>(node));
  if (node->isOfType(SoLight::getClassTypeId())) {
    this->addLight(static_cast<const SoLight *>(node));
    this->muted.push_back(node);
  }
  else if (node->isOfType(SoCamera::getClassTypeId())) this->addCamera(static_cast<const SoCamera *>(node));
  else if (node->isOfType(SoClipPlane::getClassTypeId())) {
    this->openClipPlane(static_cast<const SoClipPlane *>(node));
    this->muted.push_back(node); // a manipulator has children
  }
  else if (node->isOfType(SoLOD::getClassTypeId()) && !this->isInPath()) {
    const SoLOD * lod = static_cast<const SoLOD *>(node);
    this->addLevels(node, lod->center.getValue(),
                    std::vector<float>(lod->range.getValues(0), lod->range.getValues(0) + lod->range.getNum()));
    return SoCallbackAction::PRUNE;
  }
  else if (node->isOfType(SoLevelOfDetail::getClassTypeId()) && !this->isInPath()) {
    this->addLevelOfDetail(static_cast<const SoLevelOfDetail *>(node));
    return SoCallbackAction::PRUNE;
  }
  else if (node->isOfType(SoMultipleCopy::getClassTypeId())) {
    const SoMFMatrix & matrix = static_cast<const SoMultipleCopy *>(node)->matrix;
    this->addCopies(node, std::vector<SbMatrix>(matrix.getValues(0), matrix.getValues(0) + matrix.getNum()));
    return SoCallbackAction::PRUNE;
  }
  else if (node->isOfType(SoArray::getClassTypeId())) {
    this->addArray(static_cast<const SoArray *>(node));
    return SoCallbackAction::PRUNE;
  }
  else if (node->isOfType(SoWWWInline::getClassTypeId())) {
    const SoWWWInline * source = static_cast<const SoWWWInline *>(node);
    SoX3DInline * target = this->create<SoX3DInline>();
    target->url = source->name.getValue();
    target->bboxCenter = source->bboxCenter;
    target->bboxSize = source->bboxSize;
    copyName(node, target);
    this->add(this->share(node, target));
    return SoCallbackAction::PRUNE;
  }
  else if (node->isOfType(SoWWWAnchor::getClassTypeId())) {
    const SoWWWAnchor * source = static_cast<const SoWWWAnchor *>(node);
    SoX3DAnchor * target = this->create<SoX3DAnchor>();
    target->url = source->name.getValue();
    target->description = source->description;
    copyName(node, target);
    this->open(Open::OTHER, target, node, depth + 1);
  }
  else if (node->isOfType(SoSeparator::getClassTypeId())) {
    SoX3DGroup * target = this->create<SoX3DGroup>();
    copyName(node, target);
    this->open(Open::GROUP, target, node, depth + 1);
  }
  else if (node->isOfType(SoInfo::getClassTypeId())) {
    SoX3DWorldInfo * target = this->create<SoX3DWorldInfo>();
    target->info = static_cast<const SoInfo *>(node)->string.getValue();
    this->add(this->unique(target));
  }
  else if (node->isOfType(SoEnvironment::getClassTypeId())) this->addFog(static_cast<const SoEnvironment *>(node));
  else this->checkSupport(node);
  return SoCallbackAction::CONTINUE;
}

void
SoToX3DActionP::post(const SoNode * node)
{
  this->leave();
  if (!this->transforms.empty() && this->transforms.back().first == node) {
    this->openTransform(node);
    this->transforms.pop_back();
  }
  else if (!this->separators.empty() && this->separators.back().first == node) {
    this->closeAll(this->separators.back().second);
    this->separators.pop_back();
  }
  if (!this->muted.empty() && this->muted.back() == node) this->muted.pop_back();
  if (this->primitives && node->isOfType(SoShape::getClassTypeId())) {
    this->addPrimitives(static_cast<const SoShape *>(node));
    delete this->primitives;
    this->primitives = NULL;
  }
}

// *************************************************************************
// Groups and transformations

SoCallbackAction::Response
SoToX3DActionP::addSwitch(const SoSwitch * node)
{
  int which = node->whichChild.getValue();
  if (which == SO_SWITCH_INHERIT) which = this->action.getSwitch();
  if (this->isInPath() || which == SO_SWITCH_ALL) return SoCallbackAction::CONTINUE;
  const int num = node->getNumChildren();
  if (which >= num && num > 0 && node->whichChild.getValue() == SO_SWITCH_INHERIT) which %= num;

  SoX3DSwitch * target = this->create<SoX3DSwitch>();
  target->whichChoice = which >= 0 && which < num ? which : -1;
  copyName(node, target);
  this->open(Open::OTHER, target, node, 0);
  this->getState()->push();
  SoSwitchElement::set(this->getState(), which);
  this->traverseChildren(node, TRUE);
  this->getState()->pop();
  (void) this->close();
  // The nodes after it can use the state from the child which is selected.
  this->muted.push_back(node);
  return SoCallbackAction::CONTINUE;
}

void
SoToX3DActionP::addLevels(const SoNode * node, const SbVec3f & center, const std::vector<float> & range)
{
  SoX3DLOD * target = this->create<SoX3DLOD>();
  target->center = center;
  // Not more than there are children, as the standard wants that.
  const int num = SbMin(int(range.size()), SbMax(node->getChildren()->getLength() - 1, 0));
  if (num > 0) target->range.setValues(0, num, &range[0]);
  copyName(node, target);
  this->open(Open::OTHER, target, node, 0);
  this->traverseChildren(node, TRUE);
  (void) this->close();
}

// This has areas on the screen, for which there is a distance with a usual camera.
void
SoToX3DActionP::addLevelOfDetail(const SoLevelOfDetail * node)
{
  SoGetBoundingBoxAction box(this->action.getViewportRegion());
  box.apply(const_cast<SoLevelOfDetail *>(node));
  const SbBox3f bounds = box.getBoundingBox();
  float size = 0.0f;
  SbVec3f center(0.0f, 0.0f, 0.0f);
  if (!bounds.isEmpty()) {
    size = (bounds.getMax() - bounds.getMin()).length();
    center = bounds.getCenter();
  }
  const float pixels = float(this->action.getViewportRegion().getViewportSizePixels()[1]);
  const float distance = size * pixels / (2.0f * float(tan(M_PI / 8.0)));
  std::vector<float> range;
  for (int i = 0; i < node->screenArea.getNum(); i++) {
    const float area = node->screenArea[i];
    const float value = area > 0.0f ? distance / float(sqrt(area)) : FLT_MAX;
    range.push_back(SbMax(value, range.empty() ? 0.0f : range.back()));
  }
  this->addLevels(node, center, range);
}

static void
set_transform(SoX3DTransform * node, const SbMatrix & matrix)
{
  SbVec3f translation, scale;
  SbRotation rotation, scaleorientation;
  matrix.getTransform(translation, rotation, scale, scaleorientation);
  node->translation = translation;
  node->rotation = rotation;
  node->scale = scale;
  if (scale[0] != scale[1] || scale[0] != scale[2]) node->scaleOrientation = scaleorientation;
}

void
SoToX3DActionP::addCopies(const SoNode * node, const std::vector<SbMatrix> & matrices)
{
  SoX3DGroup * group = this->create<SoX3DGroup>();
  copyName(node, group);
  this->open(Open::GROUP, group, node, 0);
  for (size_t i = 0; i < matrices.size(); i++) {
    SoX3DTransform * target = this->create<SoX3DTransform>();
    set_transform(target, matrices[i]);
    this->open(Open::OTHER, target, NULL, 0);
    this->getState()->push();
    SoSwitchElement::set(this->getState(), int32_t(i)); // a switch inside can use the number
    const size_t size = this->opened.size();
    this->traverseChildren(node, FALSE);
    this->getState()->pop();
    this->closeAll(size);
    (void) this->close();
  }
  (void) this->close();
}

void
SoToX3DActionP::addArray(const SoArray * node)
{
  const int num[3] = { node->numElements1.getValue(), node->numElements2.getValue(), node->numElements3.getValue() };
  const SbVec3f steps[3] = { node->separation1.getValue(), node->separation2.getValue(), node->separation3.getValue() };
  SbVec3f start(0.0f, 0.0f, 0.0f);
  const float direction = node->origin.getValue() == SoArray::LAST ? -1.0f : 1.0f;
  for (int i = 0; i < 3; i++) {
    if (node->origin.getValue() == SoArray::CENTER) start -= steps[i] * (float(num[i] - 1) * 0.5f);
  }
  std::vector<SbMatrix> matrices;
  for (int i = 0; i < num[2]; i++) {
    for (int j = 0; j < num[1]; j++) {
      for (int k = 0; k < num[0]; k++) {
        SbMatrix matrix;
        matrix.setTranslate(start + (steps[0] * float(k) + steps[1] * float(j) + steps[2] * float(i)) * direction);
        matrices.push_back(matrix);
      }
    }
  }
  this->addCopies(node, matrices);
}

static SbBool
has_ignored(const SoNode * node)
{
  SoFieldList fields;
  const int num = node->getFields(fields);
  for (int i = 0; i < num; i++) {
    if (fields[i]->isIgnored()) return TRUE;
  }
  return FALSE;
}

// All that follows in the group of the node is in its transformation.
void
SoToX3DActionP::openTransform(const SoNode * node)
{
  SoX3DTransform * target = this->create<SoX3DTransform>();
  const SbBool simple = !has_ignored(node);
  if (simple && node->isOfType(SoTransform::getClassTypeId())) {
    const SoTransform * source = static_cast<const SoTransform *>(node);
    target->translation = source->translation;
    target->rotation = source->rotation;
    target->scale = source->scaleFactor;
    target->scaleOrientation = source->scaleOrientation;
    target->center = source->center;
  }
  else if (simple && node->isOfType(SoTranslation::getClassTypeId())) {
    target->translation = static_cast<const SoTranslation *>(node)->translation;
  }
  else if (simple && node->isOfType(SoRotation::getClassTypeId())) {
    target->rotation = static_cast<const SoRotation *>(node)->rotation;
  }
  else if (simple && node->isOfType(SoScale::getClassTypeId())) {
    target->scale = static_cast<const SoScale *>(node)->scaleFactor;
  }
  else {
    // What it has changed.
    const SbMatrix & before = this->transforms.back().second, & after = this->action.getModelMatrix();
    if (before == after) return;
    if (std::fabs(before.det4()) < FLT_MIN) return; // nothing can be seen
    SbMatrix matrix = after;
    matrix.multRight(before.inverse());
    set_transform(target, matrix);
  }
  copyName(node, target);
  this->open(Open::TRANSFORM, target, node, this->getState()->getDepth());
}

// *************************************************************************
// Lights, cameras and other nodes

void
SoToX3DActionP::addLight(const SoLight * node)
{
  static const float RADIUS = 1e6f; // there is no limit in Inventor
  const SbVec3f & factors = this->action.getLightAttenuation();
  const SbVec3f attenuation(factors[2], factors[1], factors[0]);
  SoLight * target = NULL;
  // These lights are only for the group they are in, as in Inventor.
  if (node->isOfType(SoDirectionalLight::getClassTypeId())) {
    SoX3DDirectionalLight * light = this->create<SoX3DDirectionalLight>();
    light->direction = static_cast<const SoDirectionalLight *>(node)->direction;
    light->global = FALSE;
    target = light;
  }
  else if (node->isOfType(SoPointLight::getClassTypeId())) {
    SoX3DPointLight * light = this->create<SoX3DPointLight>();
    light->location = static_cast<const SoPointLight *>(node)->location;
    light->attenuation = attenuation;
    light->radius = RADIUS;
    light->global = FALSE;
    target = light;
  }
  else if (node->isOfType(SoSpotLight::getClassTypeId())) {
    const SoSpotLight * source = static_cast<const SoSpotLight *>(node);
    SoX3DSpotLight * light = this->create<SoX3DSpotLight>();
    light->location = source->location;
    light->direction = source->direction;
    light->cutOffAngle = source->cutOffAngle;
    // Inventor has another function for how the light gets less to the outside.
    light->beamWidth = source->cutOffAngle.getValue() * (1.0f - SbClamp(source->dropOffRate.getValue(), 0.0f, 1.0f));
    light->attenuation = attenuation;
    light->radius = RADIUS;
    light->global = FALSE;
    target = light;
  }
  if (!target) {
    this->warn("Lights of type " + get_type_name(node) + " can not be converted.");
    return;
  }
  target->on = node->on;
  target->intensity = node->intensity;
  target->color = node->color;
  copyName(node, target);
  this->add(this->share(node, target));
}

void
SoToX3DActionP::addCamera(const SoCamera * node)
{
  const float distance = node->focalDistance.getValue();
  SbVec3f direction;
  node->orientation.getValue().multVec(SbVec3f(0.0f, 0.0f, -1.0f), direction);
  const SbVec3f center = node->position.getValue() + direction * distance;
  SoX3DViewpointNode * target;
  if (node->isOfType(SoOrthographicCamera::getClassTypeId())) {
    SoX3DOrthoViewpoint * viewpoint = this->create<SoX3DOrthoViewpoint>();
    const float half = static_cast<const SoOrthographicCamera *>(node)->height.getValue() * 0.5f;
    const float extent[4] = { -half, -half, half, half };
    if (half > 0.0f) viewpoint->fieldOfView.setValues(0, 4, extent);
    viewpoint->position = node->position;
    viewpoint->centerOfRotation = center;
    target = viewpoint;
  }
  else {
    SoX3DViewpoint * viewpoint = this->create<SoX3DViewpoint>();
    if (node->isOfType(SoPerspectiveCamera::getClassTypeId())) {
      viewpoint->fieldOfView = static_cast<const SoPerspectiveCamera *>(node)->heightAngle;
    }
    else this->warn("The camera of type " + get_type_name(node) + " is converted to a Viewpoint, which has another projection.");
    viewpoint->position = node->position;
    viewpoint->centerOfRotation = center;
    target = viewpoint;
  }
  target->orientation = node->orientation;
  copyName(node, target);
  target->description = node->getName().getString();
  this->add(this->share(node, target));
}

// All that follows in the group of the node is cut.
void
SoToX3DActionP::openClipPlane(const SoClipPlane * node)
{
  if (!node->on.getValue()) return;
  const SbPlane & plane = node->plane.getValue();
  const SbVec3f & normal = plane.getNormal();
  SoX3DClipPlane * target = this->create<SoX3DClipPlane>();
  target->plane = SbVec4f(normal[0], normal[1], normal[2], -plane.getDistanceFromOrigin());
  copyName(node, target);
  SoNode * shared = this->share(node, target);
  this->open(Open::TRANSFORM, this->create<SoX3DGroup>(), NULL, this->getState()->getDepth());
  this->add(shared);
}

void
SoToX3DActionP::addFog(const SoEnvironment * node)
{
  if (node->fogType.getValue() == SoEnvironment::NONE) return;
  if (node->fogVisibility.getValue() <= 0.0f) {
    this->warn("Fog without a visibility can not be converted, as it depends on the camera.");
    return;
  }
  SoX3DFog * target = this->create<SoX3DFog>();
  target->color = node->fogColor;
  target->visibilityRange = node->fogVisibility;
  target->fogType = node->fogType.getValue() == SoEnvironment::HAZE ? "LINEAR" : "EXPONENTIAL";
  copyName(node, target);
  this->add(this->share(node, target));
}

// Warns if the node has an effect which is lost.
void
SoToX3DActionP::checkSupport(const SoNode * node)
{
  const SoType types[] = {
    SoShaderProgram::getClassTypeId(), SoCallback::getClassTypeId(),
    SoEventCallback::getClassTypeId(), SoBumpMap::getClassTypeId()
  };
  for (size_t i = 0; i < sizeof(types) / sizeof(types[0]); i++) {
    if (node->isOfType(types[i])) this->warn("Nodes of type " + get_type_name(node) + " can not be converted.");
  }
}

// *************************************************************************
// Shapes

int
SoToX3DActionP::getNumColors(void) const
{
  if (this->vertexproperty && this->vertexproperty->orderedRGBA.getNum() > 0) return this->vertexproperty->orderedRGBA.getNum();
  return SoLazyElement::getInstance(this->getState())->getNumDiffuse();
}

void
SoToX3DActionP::getColor(const int index, SbColor & color, float & transparency) const
{
  if (this->vertexproperty && this->vertexproperty->orderedRGBA.getNum() > 0) {
    const int num = this->vertexproperty->orderedRGBA.getNum();
    (void) color.setPackedValue(this->vertexproperty->orderedRGBA[SbClamp(index, 0, num - 1)], transparency);
    return;
  }
  SbColor ambient, specular, emission;
  float shininess;
  this->action.getMaterial(ambient, color, specular, emission, shininess, transparency,
                           SbClamp(index, 0, SbMax(this->getNumColors() - 1, 0)));
}

// Returns a node with the colors of the materials, or a NULL pointer if there is
// only one.
SoNode *
SoToX3DActionP::createColors(const int num)
{
  if (num < 2) return NULL;
  std::vector<SbColor> colors(num);
  std::vector<float> transparencies(num);
  SbBool opaque = TRUE, same = TRUE;
  for (int i = 0; i < num; i++) {
    this->getColor(i, colors[i], transparencies[i]);
    if (transparencies[i] != transparencies[0]) opaque = FALSE;
    if (colors[i] != colors[0]) same = FALSE;
  }
  if (same && opaque) return NULL;
  if (opaque) { // or all have the same transparency, which is in the material
    SoX3DColor * node = this->create<SoX3DColor>();
    node->color.setValues(0, num, &colors[0]);
    return node;
  }
  std::vector<SbColor4f> values;
  for (int i = 0; i < num; i++) values.push_back(SbColor4f(colors[i], 1.0f - transparencies[i]));
  SoX3DColorRGBA * node = this->create<SoX3DColorRGBA>();
  node->color.setValues(0, num, &values[0]);
  return node;
}

const SoNode *
SoToX3DActionP::getTexture(void)
{
  if (this->textures.empty()) return NULL;
  const SoNode * node = this->textures.back().node;
  if (node->isOfType(SoTexture3::getClassTypeId())) {
    const SoTexture3 * texture = static_cast<const SoTexture3 *>(node);
    SbVec3s size;
    int components;
    const unsigned char * bytes = texture->images.getValue(size, components);
    return (bytes && size[0] > 0 && size[1] > 0 && size[2] > 0) || texture->filenames.getNum() > 0 ? node : NULL;
  }
  if (!node->isOfType(SoTexture2::getClassTypeId())) return NULL;
  const SoTexture2 * texture = static_cast<const SoTexture2 *>(node);
  SbVec2s size;
  int components;
  const unsigned char * bytes = texture->image.getValue(size, components);
  const SbBool hasimage = bytes && size[0] > 0 && size[1] > 0;
  return hasimage || texture->filename.getValue().getLength() > 0 ? node : NULL;
}

// Whether the texture has three dimensions.
SbBool
SoToX3DActionP::hasTexture3(void)
{
  const SoNode * node = this->getTexture();
  return node && node->isOfType(SoTexture3::getClassTypeId());
}

SoNode *
SoToX3DActionP::createTexture3(const SoTexture3 * source, SoNode *& transform)
{
  SoX3DTexture3DNode * texture;
  if (source->filenames.getNum() > 0 && source->filenames[0].getLength() > 0) {
    SoX3DComposedTexture3D * target = this->create<SoX3DComposedTexture3D>();
    for (int i = 0; i < source->filenames.getNum(); i++) {
      SoX3DImageTexture * image = this->create<SoX3DImageTexture>();
      image->url = source->filenames[i];
      target->texture.set1Value(i, image);
    }
    texture = target;
  }
  else {
    SoX3DPixelTexture3D * target = this->create<SoX3DPixelTexture3D>();
    SbVec3s size;
    int components;
    const unsigned char * bytes = source->images.getValue(size, components);
    const int num = int(size[0]) * int(size[1]) * int(size[2]);
    std::vector<int32_t> values;
    values.reserve(size_t(num) + 4);
    values.push_back(components);
    for (int i = 0; i < 3; i++) values.push_back(size[i]);
    for (int i = 0; i < num; i++) {
      uint32_t pixel = 0;
      for (int c = 0; c < components; c++) pixel = (pixel << 8) | *bytes++;
      values.push_back(int32_t(pixel));
    }
    target->image.setValues(0, int(values.size()), &values[0]);
    texture = target;
  }
  texture->repeatS = source->wrapS.getValue() == SoTexture3::REPEAT;
  texture->repeatT = source->wrapT.getValue() == SoTexture3::REPEAT;
  texture->repeatR = source->wrapR.getValue() == SoTexture3::REPEAT;
  copyName(source, texture);

  const SbMatrix & matrix = this->action.getTextureMatrix();
  if (!(matrix == SbMatrix::identity())) {
    SoX3DTextureTransformMatrix3D * target = this->create<SoX3DTextureTransformMatrix3D>();
    target->matrix = matrix;
    transform = this->unique(target);
  }
  return this->share(source, texture);
}

// Returns the node which makes texture coordinates, if there is one.
const SoNode *
SoToX3DActionP::getTextureFunction(void)
{
  if (this->functions.empty() || !this->getTexture()) return NULL;
  if (SoMultiTextureCoordinateElement::getType(this->getState(), 0) != SoMultiTextureCoordinateElement::FUNCTION) return NULL;
  const SoNode * node = this->functions.back().node;
  return node->isOfType(SoTextureCoordinateDefault::getClassTypeId()) ? NULL : node;
}

SoNode *
SoToX3DActionP::createTexture(SoNode *& transform)
{
  if (this->hasTexture3()) return this->createTexture3(static_cast<const SoTexture3 *>(this->getTexture()), transform);
  const SoTexture2 * source = static_cast<const SoTexture2 *>(this->getTexture());
  if (!source) return NULL;
  SoX3DTexture2DNode * texture;
  if (source->filename.getValue().getLength() > 0) {
    SoX3DImageTexture * target = this->create<SoX3DImageTexture>();
    target->url = source->filename.getValue();
    texture = target;
  }
  else {
    SoX3DPixelTexture * target = this->create<SoX3DPixelTexture>();
    target->image = source->image;
    texture = target;
  }
  texture->repeatS = source->wrapS.getValue() == SoTexture2::REPEAT;
  texture->repeatT = source->wrapT.getValue() == SoTexture2::REPEAT;
  copyName(source, texture);

  const SbMatrix & matrix = this->action.getTextureMatrix();
  if (!(matrix == SbMatrix::identity())) {
    // X3D has the translation first, then the rotation, and then the scale.
    SbVec2f scale;
    for (int i = 0; i < 2; i++) scale[i] = float(sqrt(matrix[0][i] * matrix[0][i] + matrix[1][i] * matrix[1][i]));
    const float det = matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0];
    if (det < 0.0f) scale[1] = -scale[1];
    if (scale[0] == 0.0f || scale[1] == 0.0f) this->warn("A texture transformation can not be converted.");
    else {
      const float cosine = matrix[0][0] / scale[0], sine = -matrix[1][0] / scale[0];
      if (std::fabs(matrix[0][0] * matrix[0][1] + matrix[1][0] * matrix[1][1]) > 1e-4f * std::fabs(scale[0] * scale[1])) {
        this->warn("A texture transformation is not exact, as X3D has the rotation before the scale.");
      }
      const float x = matrix[3][0] / scale[0], y = matrix[3][1] / scale[1];
      SoX3DTextureTransform * target = this->create<SoX3DTextureTransform>();
      target->scale = scale;
      target->rotation = float(atan2(sine, cosine));
      target->translation = SbVec2f(x * cosine + y * sine, y * cosine - x * sine);
      transform = this->unique(target);
    }
  }
  return this->share(source, texture);
}

SoNode *
SoToX3DActionP::createAppearance(const int material, const SbBool surface, const SbBool hascolors)
{
  SoX3DAppearance * appearance = this->create<SoX3DAppearance>();
  SbColor ambient, diffuse, specular, emission;
  float shininess, transparency;
  const int num = SoLazyElement::getInstance(this->getState())->getNumDiffuse();
  this->action.getMaterial(ambient, diffuse, specular, emission, shininess, transparency, SbClamp(material, 0, SbMax(num - 1, 0)));
  this->getColor(material, diffuse, transparency);
  const SbBool lit = this->action.getLightModel() != SoLightModel::BASE_COLOR;

  // Without a material there is no light, and the colors are used as they are.
  if (lit || !surface || !hascolors || transparency > 0.0f) {
    SoX3DMaterial * target = this->create<SoX3DMaterial>();
    target->transparency = transparency;
    if (surface && lit) {
      const SbVec3f weights(0.299f, 0.587f, 0.114f);
      const float brightness = weights.dot(diffuse);
      target->diffuseColor = diffuse;
      target->ambientIntensity = brightness > 0.0f ? SbClamp(weights.dot(ambient) / brightness, 0.0f, 1.0f) : 0.0f;
      target->specularColor = specular;
      target->emissiveColor = emission;
      target->shininess = shininess;
    }
    else {
      target->diffuseColor = SbColor(0.0f, 0.0f, 0.0f);
      target->ambientIntensity = 0.0f;
      target->emissiveColor = diffuse; // lines and points only have this
    }
    appearance->material = this->unique(target);
  }
  if (surface) {
    SoNode * transform = NULL;
    appearance->texture = this->createTexture(transform);
    appearance->textureTransform = transform;
  }
  else {
    const float width = this->action.getLineWidth();
    const unsigned short pattern = this->action.getLinePattern();
    if (width > 1.0f || pattern != 0xffff) {
      SoX3DLineProperties * target = this->create<SoX3DLineProperties>();
      target->linewidthScaleFactor = width > 1.0f ? width : 0.0f;
      target->linetype = pattern != 0xffff ? 2 : 1;
      appearance->lineProperties = this->unique(target);
    }
  }
  return this->unique(appearance);
}

void
SoToX3DActionP::addShape(const SoShape * node, SoNode * geometry, const int material, const SbBool surface,
                         const SbBool hascolors)
{
  SoX3DShape * shape = this->create<SoX3DShape>();
  shape->geometry = this->share(node, geometry);
  shape->appearance = this->createAppearance(material, surface, hascolors);
  copyName(node, shape);
  this->add(this->share(node, shape));
}

// Whether the parts of a shape do not have different colors.
SbBool
SoToX3DActionP::isPlain(const SoMaterialBinding::Binding part) const
{
  const SoMaterialBinding::Binding binding = this->action.getMaterialBinding();
  const SbBool different = binding == SoMaterialBinding::PER_PART || binding == SoMaterialBinding::PER_PART_INDEXED || binding == part;
  return !different || this->getNumColors() < 2;
}

// Adds a shape which is there in X3D as well. Returns FALSE if it can not be used.
SbBool
SoToX3DActionP::addSolid(const SoShape * node)
{
  if (this->action.getDrawStyle() != SoDrawStyle::FILLED || !this->isPlain(SoMaterialBinding::PER_PART) ||
      this->getTextureFunction() || this->hasTexture3()) return FALSE;
  SoNode * geometry = NULL;
  if (node->isOfType(SoCube::getClassTypeId())) {
    const SoCube * source = static_cast<const SoCube *>(node);
    if (!this->isPlain(SoMaterialBinding::PER_FACE) || !this->isPlain(SoMaterialBinding::PER_FACE_INDEXED)) return FALSE;
    SoX3DBox * target = this->create<SoX3DBox>();
    target->size = SbVec3f(source->width.getValue(), source->height.getValue(), source->depth.getValue());
    geometry = target;
  }
  else if (node->isOfType(SoSphere::getClassTypeId())) {
    SoX3DSphere * target = this->create<SoX3DSphere>();
    target->radius = static_cast<const SoSphere *>(node)->radius;
    geometry = target;
  }
  else if (node->isOfType(SoCone::getClassTypeId())) {
    const SoCone * source = static_cast<const SoCone *>(node);
    const int parts = source->parts.getValue();
    SoX3DCone * target = this->create<SoX3DCone>();
    target->bottomRadius = source->bottomRadius;
    target->height = source->height;
    target->side = (parts & SoCone::SIDES) != 0;
    target->bottom = (parts & SoCone::BOTTOM) != 0;
    // The inside can be seen then.
    target->solid = parts == SoCone::ALL;
    geometry = target;
  }
  else if (node->isOfType(SoCylinder::getClassTypeId())) {
    const SoCylinder * source = static_cast<const SoCylinder *>(node);
    const int parts = source->parts.getValue();
    SoX3DCylinder * target = this->create<SoX3DCylinder>();
    target->radius = source->radius;
    target->height = source->height;
    target->side = (parts & SoCylinder::SIDES) != 0;
    target->top = (parts & SoCylinder::TOP) != 0;
    target->bottom = (parts & SoCylinder::BOTTOM) != 0;
    target->solid = parts == SoCylinder::ALL;
    geometry = target;
  }
  else if (node->isOfType(SoAsciiText::getClassTypeId())) geometry = this->createText(static_cast<const SoAsciiText *>(node));
  if (!geometry) return FALSE;
  this->addShape(node, geometry, 0, TRUE, FALSE);
  return TRUE;
}

SoNode *
SoToX3DActionP::createText(const SoAsciiText * node)
{
  SoX3DText * text = this->create<SoX3DText>();
  text->string = node->string;
  SbBool haswidth = FALSE;
  for (int i = 0; i < node->width.getNum(); i++) haswidth = haswidth || node->width[i] > 0.0f;
  if (haswidth) text->length = node->width;

  SoX3DFontStyle * style = this->create<SoX3DFontStyle>();
  style->size = this->action.getFontSize();
  style->spacing = node->spacing;
  const int justification = node->justification.getValue();
  style->justify = justification == SoAsciiText::RIGHT ? "END" : justification == SoAsciiText::CENTER ? "MIDDLE" : "BEGIN";

  // The name of a font can be "Times:Bold Italic".
  const std::string name = this->action.getFontName().getString();
  const size_t colon = name.find(':');
  const std::string family = name.substr(0, colon);
  const std::string styles = colon == std::string::npos ? std::string() : name.substr(colon + 1);
  const SbBool bold = styles.find("Bold") != std::string::npos;
  const SbBool italic = styles.find("Italic") != std::string::npos || styles.find("Oblique") != std::string::npos;
  style->style = bold ? (italic ? "BOLDITALIC" : "BOLD") : (italic ? "ITALIC" : "PLAIN");
  if (!family.empty() && family != "defaultFont") {
    std::string kind = "SANS";
    if (family.find("Times") != std::string::npos || family.find("Serif") != std::string::npos) kind = "SERIF";
    else if (family.find("Courier") != std::string::npos || family.find("Mono") != std::string::npos) kind = "TYPEWRITER";
    style->family.set1Value(0, family.c_str());
    style->family.set1Value(1, kind.c_str());
  }
  text->fontStyle = this->unique(style);
  return text;
}

SoCallbackAction::Response
SoToX3DActionP::startShape(const SoShape * node)
{
  if (this->action.getDrawStyle() == SoDrawStyle::INVISIBLE) return SoCallbackAction::PRUNE;
  this->vertexproperty = NULL;
  const std::string type = get_type_name(node);
  if (type == "Text2" || type == "Image") {
    this->warn("Nodes of type " + type + " can not be converted.");
    return SoCallbackAction::PRUNE;
  }
  if (node->isOfType(SoVertexShape::getClassTypeId())) {
    const SoNode * property = static_cast<const SoVertexShape *>(node)->vertexProperty.getValue();
    if (property && property->isOfType(SoVertexProperty::getClassTypeId())) {
      this->vertexproperty = static_cast<const SoVertexProperty *>(property);
    }
  }
  if (this->addSolid(node)) return SoCallbackAction::PRUNE;
  if (node->isOfType(SoIndexedFaceSet::getClassTypeId()) && !this->getTextureFunction() && !this->hasTexture3()) {
    this->addFaceSet(static_cast<const SoIndexedFaceSet *>(node));
    return SoCallbackAction::PRUNE;
  }
  // The rest is made of what the shape gives to the callbacks.
  delete this->primitives;
  this->primitives = new Primitives;
  return SoCallbackAction::CONTINUE;
}

template <class Node, class Value> SoNode *
SoToX3DActionP::createValues(const void * key, const Value * values, const int num)
{
  Node * node = this->create<Node>();
  SoMField * field = static_cast<SoMField *>(node->getField(node->isOfType(SoX3DNormal::getClassTypeId()) ? "vector" : "point"));
  SoMFVec3f * vectors = field->isOfType(SoMFVec3f::getClassTypeId()) ? static_cast<SoMFVec3f *>(field) : NULL;
  if (num == 0) field->setNum(0);
  else if (vectors) vectors->setValues(0, num, reinterpret_cast<const SbVec3f *>(values));
  else static_cast<SoMFVec2f *>(field)->setValues(0, num, reinterpret_cast<const SbVec2f *>(values));
  return this->share(key, node);
}

// Several shapes can use the same values, which have the same address then.
SoNode *
SoToX3DActionP::getCoordinates(const SbVec3f * values, const int num)
{
  return this->createValues<SoX3DCoordinate>(values, values, num);
}

static Indices
get_indices(const SoMFInt32 & field)
{
  Indices result;
  // A field which is not set has the value -1.
  if (field.getNum() > 1 || (field.getNum() == 1 && field[0] >= 0)) {
    result.assign(field.getValues(0), field.getValues(0) + field.getNum());
  }
  return result;
}

// Returns the numbers 0, 1, 2, ... for each vertex of the faces.
static Indices
get_sequence(const Indices & coordindex)
{
  Indices result;
  int32_t next = 0;
  for (size_t i = 0; i < coordindex.size(); i++) result.push_back(coordindex[i] < 0 ? -1 : next++);
  return result;
}

// Uses the last value where the index is too large, as the node is not valid then.
static void
limit_indices(Indices & indices, const Indices & coordindex, const SbBool pervertex, const int num)
{
  Indices result = indices;
  if (result.empty()) { // what is used instead
    if (pervertex) result = coordindex;
    else {
      for (size_t i = 0; i < coordindex.size(); i++) {
        if (coordindex[i] < 0 || i + 1 == coordindex.size()) result.push_back(int32_t(result.size()));
      }
    }
  }
  SbBool changed = FALSE;
  for (size_t i = 0; i < result.size(); i++) {
    if (result[i] < num) continue;
    result[i] = num - 1;
    changed = TRUE;
  }
  if (changed) indices = result;
}

void
SoToX3DActionP::addFaceSet(const SoIndexedFaceSet * node)
{
  const SoVertexProperty * property = this->vertexproperty;
  Surface surface;
  surface.coordindex = get_indices(node->coordIndex);
  if (property && property->vertex.getNum() > 0) {
    surface.coord = this->getCoordinates(property->vertex.getValues(0), property->vertex.getNum());
  }
  else {
    const int num = this->action.getNumCoordinates();
    if (num > 0) {
      // They can have been given with four dimensions.
      const SbVec3f * first = &this->action.getCoordinate3(0);
      std::vector<SbVec3f> values;
      for (int i = 0; i < num; i++) values.push_back(this->action.getCoordinate3(i));
      surface.coord = this->createValues<SoX3DCoordinate>(num > 1 && &this->action.getCoordinate3(1) == first + 1 ? first : static_cast<const void *>(node),
                                                          &values[0], num);
    }
  }
  if (!surface.coord || surface.coordindex.empty()) return;

  SoMaterialBinding::Binding binding = this->action.getMaterialBinding();
  if (property && property->orderedRGBA.getNum() > 0) {
    binding = static_cast<SoMaterialBinding::Binding>(property->materialBinding.getValue());
  }
  if (binding != SoMaterialBinding::OVERALL) surface.color = this->createColors(this->getNumColors());
  if (surface.color) surface.color = this->share(property ? static_cast<const SoNode *>(property) : node, surface.color);
  const Indices materialindex = get_indices(node->materialIndex);
  switch (binding) {
  case SoMaterialBinding::PER_PART:
  case SoMaterialBinding::PER_FACE: surface.colorpervertex = FALSE; break;
  case SoMaterialBinding::PER_PART_INDEXED:
  case SoMaterialBinding::PER_FACE_INDEXED: surface.colorpervertex = FALSE; surface.colorindex = materialindex; break;
  case SoMaterialBinding::PER_VERTEX: surface.colorindex = get_sequence(surface.coordindex); break;
  default: surface.colorindex = materialindex; break;
  }

  // Normals which are not given are made with the crease angle.
  SoNormalBinding::Binding normalbinding = this->action.getNormalBinding();
  if (property && property->normal.getNum() > 0) {
    normalbinding = static_cast<SoNormalBinding::Binding>(property->normalBinding.getValue());
    surface.normal = this->createValues<SoX3DNormal>(property->normal.getValues(0), property->normal.getValues(0), property->normal.getNum());
  }
  else if (this->action.getNumNormals() > 0) {
    surface.normal = this->createValues<SoX3DNormal>(&this->action.getNormal(0), &this->action.getNormal(0), int(this->action.getNumNormals()));
  }
  const Indices normalindex = get_indices(node->normalIndex);
  switch (normalbinding) {
  case SoNormalBinding::OVERALL:
    {
      int numfaces = surface.coordindex.back() >= 0 ? 1 : 0;
      for (size_t i = 0; i < surface.coordindex.size(); i++) numfaces += surface.coordindex[i] < 0 ? 1 : 0;
      surface.normalpervertex = FALSE;
      surface.normalindex.assign(numfaces, 0);
    }
    break;
  case SoNormalBinding::PER_PART:
  case SoNormalBinding::PER_FACE: surface.normalpervertex = FALSE; break;
  case SoNormalBinding::PER_PART_INDEXED:
  case SoNormalBinding::PER_FACE_INDEXED: surface.normalpervertex = FALSE; surface.normalindex = normalindex; break;
  case SoNormalBinding::PER_VERTEX: surface.normalindex = get_sequence(surface.coordindex); break;
  default: surface.normalindex = normalindex; break;
  }
  if (!surface.normal) {
    surface.normalpervertex = TRUE;
    surface.normalindex.clear();
  }

  if (this->getTexture()) {
    SbBool indexed = this->action.getTextureCoordinateBinding() != SoTextureCoordinateBinding::PER_VERTEX;
    if (property && property->texCoord.getNum() > 0) {
      indexed = TRUE;
      surface.texcoord = this->createValues<SoX3DTextureCoordinate>(property->texCoord.getValues(0), property->texCoord.getValues(0),
                                                                    property->texCoord.getNum());
    }
    else if (this->action.getNumTextureCoordinates() > 0) {
      std::vector<SbVec2f> values;
      for (int i = 0; i < this->action.getNumTextureCoordinates(); i++) values.push_back(this->action.getTextureCoordinate2(i));
      surface.texcoord = this->createValues<SoX3DTextureCoordinate>(node, &values[0], int(values.size()));
    }
    if (surface.texcoord) {
      surface.texcoordindex = indexed ? get_indices(node->textureCoordIndex) : get_sequence(surface.coordindex);
    }
  }
  if (surface.color) limit_indices(surface.colorindex, surface.coordindex, surface.colorpervertex, this->getNumColors());
  if (surface.normal) {
    limit_indices(surface.normalindex, surface.coordindex, surface.normalpervertex,
                  static_cast<const SoX3DNormal *>(surface.normal)->vector.getNum());
  }
  if (surface.texcoord) {
    limit_indices(surface.texcoordindex, surface.coordindex, TRUE,
                  static_cast<const SoX3DTextureCoordinate *>(surface.texcoord)->point.getNum());
  }
  this->addSurface(node, surface);
}

static void
set_indices(SoMFInt32 & field, const Indices & values)
{
  if (!values.empty()) field.setValues(0, int(values.size()), &values[0]);
}

// Adds the first vertex of each face after the last one.
static Indices
close_faces(const Indices & indices)
{
  Indices result;
  size_t start = 0;
  for (size_t i = 0; i <= indices.size(); i++) {
    if (i < indices.size() && indices[i] >= 0) result.push_back(indices[i]);
    else {
      if (i > start) result.push_back(indices[start]);
      if (i < indices.size()) result.push_back(-1);
      start = i + 1;
    }
  }
  return result;
}

void
SoToX3DActionP::addSurface(const SoShape * node, Surface & surface)
{
  const SoDrawStyle::Style style = this->action.getDrawStyle();
  if (style == SoDrawStyle::LINES) {
    SoX3DIndexedLineSet * lines = this->create<SoX3DIndexedLineSet>();
    lines->coord = surface.coord;
    lines->color = surface.color;
    lines->colorPerVertex = surface.colorpervertex;
    set_indices(lines->coordIndex, close_faces(surface.coordindex));
    set_indices(lines->colorIndex, surface.colorpervertex ? close_faces(surface.colorindex) : surface.colorindex);
    this->addShape(node, lines, surface.material, FALSE, surface.color != NULL);
    return;
  }
  if (style == SoDrawStyle::POINTS) {
    const SoMFVec3f & all = static_cast<const SoX3DCoordinate *>(surface.coord)->point;
    std::set<int32_t> used(surface.coordindex.begin(), surface.coordindex.end());
    std::vector<SbVec3f> values;
    for (std::set<int32_t>::const_iterator it = used.begin(); it != used.end(); ++it) {
      if (*it >= 0 && *it < all.getNum()) values.push_back(all[*it]);
    }
    if (values.empty()) return;
    if (surface.color) this->warn("Surfaces which are drawn as points only have one color.");
    SoX3DPointSet * points = this->create<SoX3DPointSet>();
    points->coord = this->createValues<SoX3DCoordinate>(node, &values[0], int(values.size()));
    this->addShape(node, points, surface.material, FALSE, FALSE);
    return;
  }
  SoX3DIndexedFaceSet * faces = this->create<SoX3DIndexedFaceSet>();
  faces->coord = surface.coord;
  faces->normal = surface.normal;
  faces->color = surface.color;
  faces->texCoord = surface.texcoord;
  set_indices(faces->coordIndex, surface.coordindex);
  set_indices(faces->normalIndex, surface.normalindex);
  if (surface.color) set_indices(faces->colorIndex, surface.colorindex);
  set_indices(faces->texCoordIndex, surface.texcoordindex);
  faces->colorPerVertex = surface.colorpervertex || !surface.color;
  faces->normalPerVertex = surface.normalpervertex;
  const SoShapeHints::VertexOrdering ordering = this->action.getVertexOrdering();
  faces->ccw = ordering != SoShapeHints::CLOCKWISE;
  faces->solid = ordering != SoShapeHints::UNKNOWN_ORDERING && this->action.getShapeType() == SoShapeHints::SOLID;
  faces->convex = this->action.getFaceType() != SoShapeHints::UNKNOWN_FACE_TYPE;
  if (!surface.normal) faces->creaseAngle = this->action.getCreaseAngle();
  this->addShape(node, faces, surface.material, TRUE, surface.color != NULL);
}

// *************************************************************************
// Shapes made of triangles, lines or points

Primitives::Vertex
SoToX3DActionP::getVertex(const SoPrimitiveVertex * vertex)
{
  Primitives & p = *this->primitives;
  Primitives::Vertex result;
  result.coord = p.coords.add(vertex->getPoint().getValue());
  result.normal = p.normals.add(vertex->getNormal().getValue());
  const SbVec4f & texcoord = vertex->getTextureCoords();
  const float w = texcoord[3] != 0.0f ? texcoord[3] : 1.0f;
  result.texcoord = p.texcoords.add(SbVec3f(texcoord[0] / w, texcoord[1] / w, this->hasTexture3() ? texcoord[2] / w : 0.0f).getValue());
  result.material = SbClamp(vertex->getMaterialIndex(), 0, SbMax(this->getNumColors() - 1, 0));
  return result;
}

void
SoToX3DActionP::triangleCB(void * closure, SoCallbackAction *, const SoPrimitiveVertex * v1,
                           const SoPrimitiveVertex * v2, const SoPrimitiveVertex * v3)
{
  SoToX3DActionP * thisp = static_cast<SoToX3DActionP *>(closure);
  if (!thisp->primitives) return;
  const SoPrimitiveVertex * const vertices[] = { v1, v2, v3 };
  for (int i = 0; i < 3; i++) thisp->primitives->triangles.push_back(thisp->getVertex(vertices[i]));
}

void
SoToX3DActionP::lineCB(void * closure, SoCallbackAction *, const SoPrimitiveVertex * v1, const SoPrimitiveVertex * v2)
{
  SoToX3DActionP * thisp = static_cast<SoToX3DActionP *>(closure);
  if (!thisp->primitives) return;
  thisp->primitives->lines.push_back(thisp->getVertex(v1));
  thisp->primitives->lines.push_back(thisp->getVertex(v2));
}

void
SoToX3DActionP::pointCB(void * closure, SoCallbackAction *, const SoPrimitiveVertex * v)
{
  SoToX3DActionP * thisp = static_cast<SoToX3DActionP *>(closure);
  if (thisp->primitives) thisp->primitives->points.push_back(thisp->getVertex(v));
}

// Adds the edges of the triangles, but not those inside a flat face.
void
SoToX3DActionP::addEdges(const SoShape * node, SoNode * coord, SoNode * color)
{
  typedef std::pair<int32_t, int32_t> Edge;
  struct Line {
    SbVec3f normal;
    int32_t colors[2];
    SbBool hidden;
  };
  const std::vector<Primitives::Vertex> & triangles = this->primitives->triangles;
  std::map<Edge, Line> lines;
  std::vector<Edge> edges;
  for (size_t i = 0; i + 2 < triangles.size(); i += 3) {
    SbVec3f points[3];
    for (int j = 0; j < 3; j++) points[j] = SbVec3f(&this->primitives->coords.list[triangles[i + j].coord][0]);
    SbVec3f normal = (points[1] - points[0]).cross(points[2] - points[0]);
    if (normal.length() == 0.0f) continue;
    (void) normal.normalize();
    for (int j = 0; j < 3; j++) {
      const Primitives::Vertex & a = triangles[i + j], & b = triangles[i + (j + 1) % 3];
      const Edge edge(SbMin(a.coord, b.coord), SbMax(a.coord, b.coord));
      const Line line = { normal, { a.coord < b.coord ? a.material : b.material, a.coord < b.coord ? b.material : a.material }, FALSE };
      const std::pair<std::map<Edge, Line>::iterator, bool> result = lines.insert(std::make_pair(edge, line));
      if (result.second) edges.push_back(edge);
      else if (std::fabs(result.first->second.normal.dot(normal)) > 0.99999f) result.first->second.hidden = TRUE;
    }
  }
  Indices coordindex, colorindex;
  for (size_t i = 0; i < edges.size(); i++) {
    const Line & line = lines[edges[i]];
    if (line.hidden) continue;
    const int32_t indices[] = { edges[i].first, edges[i].second, -1 };
    const int32_t colors[] = { line.colors[0], line.colors[1], -1 };
    coordindex.insert(coordindex.end(), indices, indices + 3);
    colorindex.insert(colorindex.end(), colors, colors + 3);
  }
  if (coordindex.empty()) return;
  SoX3DIndexedLineSet * target = this->create<SoX3DIndexedLineSet>();
  target->coord = coord;
  target->color = color;
  set_indices(target->coordIndex, coordindex);
  if (color) set_indices(target->colorIndex, colorindex);
  this->addShape(node, target, triangles[0].material, FALSE, color != NULL);
}

static SbBool
has_materials(const std::vector<Primitives::Vertex> & vertices)
{
  for (size_t i = 1; i < vertices.size(); i++) {
    if (vertices[i].material != vertices[0].material) return TRUE;
  }
  return FALSE;
}

void
SoToX3DActionP::addPrimitives(const SoShape * node)
{
  const Primitives & p = *this->primitives;
  if (p.triangles.empty() && p.lines.empty() && p.points.empty()) return;
  const SbVec3f * coords = reinterpret_cast<const SbVec3f *>(&p.coords.list[0]);
  const int numcoords = int(p.coords.list.size());
  SoNode * coord = this->createValues<SoX3DCoordinate>(node, coords, numcoords);

  if (!p.triangles.empty()) {
    Surface surface;
    surface.coord = coord;
    if (has_materials(p.triangles)) surface.color = this->createColors(this->getNumColors());
    if (surface.color) surface.color = this->share(node, surface.color);
    surface.material = p.triangles[0].material;
    if (this->action.getDrawStyle() == SoDrawStyle::LINES) {
      this->addEdges(node, coord, surface.color);
      return;
    }
    const SoNode * function = this->getTextureFunction();
    if (function && function->isOfType(SoTextureCoordinateEnvironment::getClassTypeId())) {
      SoX3DTextureCoordinateGenerator * generator = this->create<SoX3DTextureCoordinateGenerator>();
      generator->mode = "SPHERE";
      surface.texcoord = this->unique(generator);
    }
    else if (this->hasTexture3()) {
      surface.texcoord = this->createValues<SoX3DTextureCoordinate3D>(node, reinterpret_cast<const SbVec3f *>(&p.texcoords.list[0]),
                                                                      int(p.texcoords.list.size()));
    }
    else if (this->getTexture()) {
      std::vector<SbVec2f> values(p.texcoords.list.size());
      for (size_t i = 0; i < values.size(); i++) values[i].setValue(p.texcoords.list[i][0], p.texcoords.list[i][1]);
      surface.texcoord = this->createValues<SoX3DTextureCoordinate>(node, &values[0], int(values.size()));
    }
    surface.normal = this->createValues<SoX3DNormal>(node, reinterpret_cast<const SbVec3f *>(&p.normals.list[0]), int(p.normals.list.size()));
    for (size_t i = 0; i < p.triangles.size(); i++) {
      const Primitives::Vertex & vertex = p.triangles[i];
      surface.coordindex.push_back(vertex.coord);
      surface.normalindex.push_back(vertex.normal);
      if (surface.color) surface.colorindex.push_back(vertex.material);
      if (this->getTexture() && !function) surface.texcoordindex.push_back(vertex.texcoord);
      else if (surface.texcoord && surface.texcoord->isOfType(SoX3DTextureCoordinate::getClassTypeId())) {
        surface.texcoordindex.push_back(vertex.texcoord);
      }
      if (i % 3 != 2) continue;
      surface.coordindex.push_back(-1);
      surface.normalindex.push_back(-1);
      if (surface.color) surface.colorindex.push_back(-1);
      if (!surface.texcoordindex.empty()) surface.texcoordindex.push_back(-1);
    }
    this->addSurface(node, surface);
  }

  if (!p.lines.empty()) {
    SoNode * color = has_materials(p.lines) ? this->createColors(this->getNumColors()) : NULL;
    if (color) color = this->share(node, color);
    Indices coordindex, colorindex;
    for (size_t i = 0; i < p.lines.size(); i += 2) {
      // A line goes on if it starts where the last one ends.
      if (i == 0 || p.lines[i].coord != p.lines[i - 1].coord || p.lines[i].material != p.lines[i - 1].material) {
        if (i > 0) {
          coordindex.push_back(-1);
          colorindex.push_back(-1);
        }
        coordindex.push_back(p.lines[i].coord);
        colorindex.push_back(p.lines[i].material);
      }
      coordindex.push_back(p.lines[i + 1].coord);
      colorindex.push_back(p.lines[i + 1].material);
    }
    coordindex.push_back(-1);
    colorindex.push_back(-1);
    SoX3DIndexedLineSet * lines = this->create<SoX3DIndexedLineSet>();
    lines->coord = coord;
    lines->color = color;
    set_indices(lines->coordIndex, coordindex);
    if (color) set_indices(lines->colorIndex, colorindex);
    this->addShape(node, lines, p.lines[0].material, FALSE, color != NULL);
  }

  if (!p.points.empty()) {
    // There is no index, so each point has its own color.
    SoX3DPointSet * points = this->create<SoX3DPointSet>();
    std::vector<SbVec3f> values;
    for (size_t i = 0; i < p.points.size(); i++) values.push_back(coords[p.points[i].coord]);
    points->coord = this->createValues<SoX3DCoordinate>(node, &values[0], int(values.size()));
    SoNode * color = NULL;
    if (has_materials(p.points)) {
      std::vector<SbColor4f> colors;
      SbBool opaque = TRUE;
      for (size_t i = 0; i < p.points.size(); i++) {
        SbColor value;
        float transparency;
        this->getColor(p.points[i].material, value, transparency);
        opaque = opaque && transparency == 0.0f;
        colors.push_back(SbColor4f(value, 1.0f - transparency));
      }
      if (opaque) {
        SoX3DColor * target = this->create<SoX3DColor>();
        for (size_t i = 0; i < colors.size(); i++) target->color.set1Value(int(i), colors[i].getValue());
        color = target;
      }
      else {
        SoX3DColorRGBA * target = this->create<SoX3DColorRGBA>();
        target->color.setValues(0, int(colors.size()), &colors[0]);
        color = target;
      }
      points->color = this->share(node, color);
    }
    this->addShape(node, points, p.points[0].material, FALSE, color != NULL);
  }
}

// *************************************************************************
// VRML97 nodes

// Returns the X3D node with the same name, if Coin has it.
const SoX3DTypeInfo::NodeInfo *
SoToX3DActionP::findInfo(const SoNode * node)
{
  const std::string type = get_type_name(node);
  const SoX3DTypeInfo::NodeInfo * info = type.compare(0, 4, "VRML") == 0 ? SoX3DTypeInfo::find(type.c_str() + 4) : NULL;
  if (!info) return NULL;
  const SoType target = SoType::fromName((std::string("SoX3D") + info->name).c_str());
  return !target.isBad() && target.canCreateInstance() ? info : NULL;
}

// The fields which have another name in X3D.
static const char *
get_x3d_name(const std::string & type, const char * name)
{
  static const char * const names[][3] = {
    { "Switch", "choice", "children" }, { "LOD", "level", "children" }, { "Collision", "collide", "enabled" }
  };
  for (size_t i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
    if (type == names[i][0] && strcmp(name, names[i][1]) == 0) return names[i][2];
  }
  return name;
}

void
SoToX3DActionP::addVRML(const SoNode * node, const SoX3DTypeInfo::NodeInfo * info)
{
  // There can be Inventor nodes in groups, so that these are traversed.
  const SbBool group = SoType::fromName((std::string("SoX3D") + info->name).c_str()).isDerivedFrom(SoX3DGroupingNode::getClassTypeId());
  if (!group || !node->getChildren()) {
    SoNode * copy = this->copyVRML(node);
    if (copy && copy->isOfType(SoX3DGeometryNode::getClassTypeId())) {
      // Coin draws it without a Shape as well.
      SoX3DShape * shape = this->create<SoX3DShape>();
      SoX3DAppearance * appearance = this->create<SoX3DAppearance>();
      appearance->material = this->unique(this->create<SoX3DMaterial>());
      shape->appearance = this->unique(appearance);
      shape->geometry = copy;
      copy = shape;
    }
    this->add(copy);
    return;
  }
  const std::string type = info->name;
  SoNode * target = this->keep(static_cast<SoNode *>(SoType::fromName((std::string("SoX3D") + info->name).c_str()).createInstance()));
  copyName(node, target);
  this->copyFields(node, target, info);
  const SbBool selector = type == "Switch" || type == "LOD";
  this->open(Open::OTHER, target, node, 0);
  this->getState()->push();
  const size_t size = this->opened.size();
  this->traverseChildren(node, selector);
  this->getState()->pop();
  this->closeAll(size);
  target = this->close();
  if (this->converted.insert(std::make_pair(node, target)).second) this->order.push_back(node);
}

// Copies a node with all that is in its fields.
SoNode *
SoToX3DActionP::copyVRML(const SoNode * node)
{
  const std::map<const SoNode *, SoNode *>::const_iterator it = this->converted.find(node);
  if (it != this->converted.end()) return it->second;
  const SoX3DTypeInfo::NodeInfo * info = findInfo(node);
  if (!info) {
    if (SoX3DTypeInfo::find(node->getTypeId())) return const_cast<SoNode *>(node);
    this->warn("X3D has no node like " + get_type_name(node) + ".");
    return NULL;
  }
  SoNode * target = this->keep(static_cast<SoNode *>(SoType::fromName((std::string("SoX3D") + info->name).c_str()).createInstance()));
  this->converted[node] = target;
  this->order.push_back(node);
  copyName(node, target);
  this->copyFields(node, target, info);
  const SoNode * children = node; // of a group which is in a field
  if (target->isOfType(SoX3DGroupingNode::getClassTypeId()) && children->getChildren()) {
    for (int i = 0; i < children->getChildren()->getLength(); i++) {
      SoNode * child = this->copyVRML((*children->getChildren())[i]);
      if (child) static_cast<SoX3DGroupingNode *>(target)->addChild(child);
    }
  }
  if (target->isOfType(SoX3DScript::getClassTypeId())) this->copyScript(node, static_cast<SoX3DScript *>(target));
  return target;
}

void
SoToX3DActionP::copyFields(const SoNode * from, SoNode * to, const SoX3DTypeInfo::NodeInfo * info)
{
  SoFieldList fields;
  const int num = from->getFields(fields);
  for (int i = 0; i < num; i++) {
    SbName name;
    if (!from->getFieldName(fields[i], name)) continue;
    const char * x3dname = get_x3d_name(info->name, name.getString());
    const SoX3DTypeInfo::FieldInfo * field = info->findField(x3dname);
    SoField * target = to->getField(x3dname);
    if (!field || !target || strcmp(x3dname, "children") == 0 || field->access == SoX3DTypeInfo::INPUT_ONLY ||
        field->access == SoX3DTypeInfo::OUTPUT_ONLY) continue;
    // Some of the defaults of Coin are not those of VRML97, which X3D has as well.
    // Only the type of navigation is another one in X3D.
    if (fields[i]->isDefault() && !fields[i]->isConnected() && strcmp(x3dname, "type") != 0) continue;
    if (target->isOfType(SoSFNode::getClassTypeId()) && fields[i]->isOfType(SoSFNode::getClassTypeId())) {
      const SoNode * value = static_cast<const SoSFNode *>(fields[i])->getValue();
      if (value) static_cast<SoSFNode *>(target)->setValue(this->copyVRML(value));
    }
    else if (target->isOfType(SoSFString::getClassTypeId()) && fields[i]->isOfType(SoMFString::getClassTypeId())) {
      // The style of a font.
      const SoMFString * values = static_cast<const SoMFString *>(fields[i]);
      if (values->getNum() > 0) static_cast<SoSFString *>(target)->setValue((*values)[0]);
    }
    else if (target->getTypeId() == fields[i]->getTypeId() && !target->isOfType(SoMFNode::getClassTypeId())) {
      if (!target->isSame(*fields[i])) target->copyFrom(*fields[i]);
    }
  }
}

void
SoToX3DActionP::copyScript(const SoNode * from, SoX3DScript * to)
{
  // The language has another name in X3D.
  static const char * const prefix = "javascript:";
  for (int i = 0; i < to->url.getNum(); i++) {
    if (strncmp(to->url[i].getString(), prefix, strlen(prefix)) != 0) continue;
    to->url.set1Value(i, (std::string("ecmascript:") + (to->url[i].getString() + strlen(prefix))).c_str());
  }
  SoFieldList fields;
  const int num = from->getAllFields(fields);
  for (int i = 0; i < num; i++) {
    SbName name;
    if (!from->getFieldName(fields[i], name) || to->getField(name)) continue;
    SoX3DTypeInfo::AccessType access;
    switch (fields[i]->getFieldType()) {
    case SoField::EVENTIN_FIELD: access = SoX3DTypeInfo::INPUT_ONLY; break;
    case SoField::EVENTOUT_FIELD: access = SoX3DTypeInfo::OUTPUT_ONLY; break;
    case SoField::EXPOSED_FIELD: access = SoX3DTypeInfo::INPUT_OUTPUT; break;
    default: access = SoX3DTypeInfo::INITIALIZE_ONLY; break;
    }
    SoField * target = to->addField(access, fields[i]->getTypeId().getName().getString(), name.getString());
    if (!target || access == SoX3DTypeInfo::INPUT_ONLY || access == SoX3DTypeInfo::OUTPUT_ONLY) continue;
    if (target->isOfType(SoSFNode::getClassTypeId())) {
      const SoNode * value = static_cast<const SoSFNode *>(fields[i])->getValue();
      if (value) static_cast<SoSFNode *>(target)->setValue(this->copyVRML(value));
    }
    else if (target->isOfType(SoMFNode::getClassTypeId())) {
      const SoMFNode * values = static_cast<const SoMFNode *>(fields[i]);
      for (int j = 0; j < values->getNum(); j++) {
        SoNode * value = (*values)[j] ? this->copyVRML((*values)[j]) : NULL;
        if (value) static_cast<SoMFNode *>(target)->addNode(value);
      }
    }
    else if (target->getTypeId() == fields[i]->getTypeId()) target->copyFrom(*fields[i]);
  }
}

// Adds a route for each connection between the nodes.
void
SoToX3DActionP::addRoutes(void)
{
  // A field only knows one of the engines it is connected to.
  for (size_t i = 0; i < this->order.size(); i++) {
    if (!this->order[i]->isOfType(SoNodeEngine::getClassTypeId())) continue;
    const SoNodeEngine * engine = static_cast<const SoNodeEngine *>(this->order[i]);
    SoEngineOutputList list;
    const int num = engine->getOutputs(list);
    for (int j = 0; j < num; j++) {
      SbName name;
      SoFieldList targets;
      if (!engine->getOutputName(list[j], name)) continue;
      const int numtargets = list[j]->getForwardConnections(targets);
      for (int k = 0; k < numtargets; k++) this->outputs[targets[k]].push_back(Output(engine, name));
    }
  }

  for (size_t i = 0; i < this->order.size(); i++) {
    const SoNode * node = this->order[i];
    const std::string type = get_type_name(node).substr(4);
    SoFieldList fields;
    const int num = node->getAllFields(fields);
    for (int j = 0; j < num; j++) {
      SbName name;
      if (!fields[j]->isConnected() || !node->getFieldName(fields[j], name)) continue;
      // Coin has fields of its own, such as the one a TimeSensor gets the time from.
      if (!this->converted[node]->getField(get_x3d_name(type, name.getString()))) continue;
      this->findSources(fields[j], this->converted[node], get_x3d_name(type, name.getString()), 0);
    }
  }
}

void
SoToX3DActionP::findSources(SoField * field, SoNode * to, const std::string & tofield, const int depth)
{
  static const int MAX_DEPTH = 100;
  if (depth > MAX_DEPTH) return;
  const std::map<const SoField *, std::vector<Output> >::const_iterator it = this->outputs.find(field);
  if (it != this->outputs.end()) {
    for (size_t i = 0; i < it->second.size(); i++) this->addRoute(it->second[i].first, it->second[i].second, to, tofield);
  }
  else {
    SoEngineOutput * output = NULL;
    if (field->getConnectedEngine(output) && output) this->warn("Connections to engines can not be converted.");
  }
  SoFieldList masters;
  const int num = field->getConnections(masters);
  for (int i = 0; i < num; i++) {
    const SoFieldContainer * container = masters[i]->getContainer();
    SbName name;
    if (!container || !container->getFieldName(masters[i], name)) continue;
    // The fields of a prototype are only between the nodes.
    if (container->isOfType(SoProtoInstance::getClassTypeId())) this->findSources(masters[i], to, tofield, depth + 1);
    else this->addRoute(container, name, to, tofield);
  }
}

void
SoToX3DActionP::addRoute(const SoFieldContainer * container, const SbName & field, SoNode * to, const std::string & tofield)
{
  const SoNode * node = container->isOfType(SoNode::getClassTypeId()) ? static_cast<const SoNode *>(container) : NULL;
  const std::map<const SoNode *, SoNode *>::const_iterator it = this->converted.find(node);
  if (!node || it == this->converted.end()) {
    this->warn("The field \"" + tofield + "\" of " + get_type_name(to) + " is connected to a node which is not in the scene.");
    return;
  }
  SbString problem;
  const char * name = get_x3d_name(get_type_name(node).substr(4), field.getString());
  const SoX3DRoute route = this->scene->getExecutionContext().addRoute(it->second, name, to, tofield.c_str(), &problem);
  if (!route.isValid()) this->warn(std::string("A route can not be converted: ") + problem.getString());
}

#endif // HAVE_X3D
