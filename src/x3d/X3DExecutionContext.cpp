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
  \class SoX3DExecutionContext SoX3DExecutionContext.h Inventor/X3Dnodes/SoX3DExecutionContext.h
  \brief The SoX3DExecutionContext class is a scene or an instance of a prototype, as scripts and applications see it.

  \ingroup coin_X3Dnodes

  It has the names, routes and prototypes, see ISO/IEC 19775-2, 6.4. The one of a
  scene is from SoX3DScene::getExecutionContext(), and the one a script is in from
  SoX3DScript::getExecutionContext().

  An instance of a prototype is the first node in it. From outside, it has the fields
  which are declared for the prototype, and in the prototype, it has those of the node.
  This is why functions which are only about a node are here.

  Several objects can be for the same scene. They can exist longer than that, but are
  not valid then.
*/

#include <Inventor/X3Dnodes/SoX3DExecutionContext.h>

#include <string>
#include <vector>

#include <Inventor/X3Dnodes/SoX3DInline.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/X3Dnodes/SoX3DScript.h>
#include <Inventor/errors/SoDebugError.h>

#include "x3d/SoX3DContextP.h"
#include "x3d/SoX3DFieldRefP.h"
#include "x3d/SoX3DProtoDeclarationP.h"
#include "x3d/SoX3DRouteP.h"
#include "x3d/SoX3DSceneBuilderP.h"

#define PRIVATE(obj) ((obj)->pimpl)

/*!
  Constructor. The object is not valid. The functions which are only about a node can
  be used, and see it from outside of all prototypes.
*/
SoX3DExecutionContext::SoX3DExecutionContext(void)
{
}

SoX3DExecutionContext::SoX3DExecutionContext(const std::shared_ptr<SoX3DContext> & context)
  : pimpl(context)
{
}

/*!
  Destructor.
*/
SoX3DExecutionContext::~SoX3DExecutionContext()
{
}

/*!
  Returns whether this is for a scene which exists.
*/
SbBool
SoX3DExecutionContext::isValid(void) const
{
  return this->getScene() != NULL;
}

/*!
  Returns whether this is an instance of a prototype.
*/
SbBool
SoX3DExecutionContext::isPrototype(void) const
{
  return PRIVATE(this) && PRIVATE(this)->parent;
}

/*!
  Returns whether both are for the same scene or instance.
*/
SbBool
SoX3DExecutionContext::operator==(const SoX3DExecutionContext & other) const
{
  return PRIVATE(this) == PRIVATE(&other);
}

/*!
  Returns the scene, or the one the instance is in. It has the profile, components
  and other statements of the file.
*/
SoX3DScene *
SoX3DExecutionContext::getScene(void) const
{
  return PRIVATE(this) ? PRIVATE(this)->getScene() : NULL;
}

/*!
  Returns "VRML" for the Classic VRML encoding, "XML", "BINARY", or "SCRIPTED" if the scene is
  not from a file.
*/
SbString
SoX3DExecutionContext::getEncoding(void) const
{
  return PRIVATE(this) ? PRIVATE(this)->getTop()->encoding.c_str() : "";
}

/*!
  Returns the name of the file, which is empty if there is none.
*/
SbString
SoX3DExecutionContext::getWorldURL(void) const
{
  return PRIVATE(this) ? PRIVATE(this)->getTop()->url.c_str() : "";
}

/*!
  Returns the number of nodes which are not in others. This is only known for scenes.
*/
int
SoX3DExecutionContext::getNumRootNodes(void) const
{
  return this->isValid() && !this->isPrototype() ? this->getScene()->getNumChildren() : 0;
}

/*!
  Returns one of the nodes which are not in others. To change them, use the functions
  of SoGroup for getScene().
*/
SoNode *
SoX3DExecutionContext::getRootNode(const int index) const
{
  return this->getScene()->getChild(index);
}

/*!
  Returns a new node with a \a type such as "Transform", or \c NULL if there is none
  which is supported.
*/
SoNode *
SoX3DExecutionContext::createNode(const char * type) const
{
  if (!this->isValid()) return NULL;
  SoX3DSceneBuilder builder(PRIVATE(this));
  return builder.createNode(type);
}

/*!
  Returns a new instance of the prototype with the \a name, or \c NULL if there is
  none.
*/
SoNode *
SoX3DExecutionContext::createProto(const char * name) const
{
  if (!this->isValid()) return NULL;
  std::shared_ptr<SoX3DPrototype> prototype = PRIVATE(this)->findPrototype(name, FALSE);
  if (!prototype) prototype = PRIVATE(this)->findPrototype(name, TRUE);
  if (!prototype) return NULL;
  SoX3DSceneBuilder builder(PRIVATE(this));
  return builder.createInstance(prototype);
}

/*!
  Returns a new instance of a prototype, or \c NULL if this is not possible.
*/
SoNode *
SoX3DExecutionContext::createProto(const SoX3DProtoDeclaration & declaration) const
{
  if (!this->isValid() || !declaration.isValid()) return NULL;
  SoX3DSceneBuilder builder(PRIVATE(this));
  return builder.createInstance(declaration.pimpl->prototype);
}

/*!
  Returns the node with a \a name from DEF, or \c NULL if there is none.
*/
SoNode *
SoX3DExecutionContext::getNamedNode(const char * name) const
{
  const SoX3DNodeRef * ref = this->isValid() ? PRIVATE(this)->findName(name) : NULL;
  return ref ? ref->node : NULL;
}

/*!
  Gives the \a node a name, which is not used for another any more.
*/
void
SoX3DExecutionContext::updateNamedNode(const char * name, SoNode * node) const
{
  if (!this->isValid()) return;
  if (this->isPrototype()) PRIVATE(this)->setName(name, SoX3DContext::getRef(node, PRIVATE(this).get()));
  else this->getScene()->setNamedNode(name, node);
}

/*!
  Removes a name.
*/
void
SoX3DExecutionContext::removeNamedNode(const char * name) const
{
  this->updateNamedNode(name, NULL);
}

/*!
  Returns the name of a \a node, which is empty if it has none.
*/
SbString
SoX3DExecutionContext::getNodeName(const SoNode * node) const
{
  if (this->isValid()) {
    std::map<std::string, SoX3DContext::Name>::const_iterator it;
    for (it = PRIVATE(this)->names.begin(); it != PRIVATE(this)->names.end(); ++it) {
      if (it->second.node->get() == node) return it->first.c_str();
    }
  }
  return "";
}

/*!
  Returns the node with a \a name from IMPORT, or \c NULL if there is none, or the
  file has not been read.
*/
SoNode *
SoX3DExecutionContext::getImportedNode(const char * name) const
{
  if (!this->isValid()) return NULL;
  const SoX3DContext * top = PRIVATE(this)->getTop();
  const std::map<std::string, SoX3DContext::Import>::const_iterator it = top->imports.find(name);
  if (it == top->imports.end() || !it->second.inlinenode->get()) return NULL;
  const SoX3DScene * scene = static_cast<SoX3DInline *>(it->second.inlinenode->get())->getScene();
  return scene ? scene->getExportedNode(it->second.exported.c_str()) : NULL;
}

/*!
  Imports the node an SoX3DInline has \a exported. Returns \c FALSE if \a inlinenode is
  not one.
*/
SbBool
SoX3DExecutionContext::updateImportedNode(SoNode * inlinenode, const char * exported, const char * name) const
{
  if (!this->isValid() || this->isPrototype() || !inlinenode ||
      !inlinenode->isOfType(SoX3DInline::getClassTypeId())) return FALSE;
  PRIVATE(this)->setImport(name, inlinenode, exported);
  return TRUE;
}

/*!
  Removes an imported name.
*/
void
SoX3DExecutionContext::removeImportedNode(const char * name) const
{
  if (this->isValid()) PRIVATE(this)->imports.erase(name);
}

/*!
  Returns the number of routes, without those for imported nodes.
*/
int
SoX3DExecutionContext::getNumRoutes(void) const
{
  if (!this->isValid()) return 0;
  PRIVATE(this)->removeInvalidRoutes();
  return int(PRIVATE(this)->routes.size());
}

/*!
  Returns one of the routes.
*/
SoX3DRoute
SoX3DExecutionContext::getRoute(const int index) const
{
  SoX3DRoute result;
  if (index >= 0 && index < this->getNumRoutes()) result.pimpl->route = PRIVATE(this)->routes[index];
  return result;
}

/*!
  Adds a route. If this is not possible, the result is not valid, and \a problem is
  set to the reason.
*/
SoX3DRoute
SoX3DExecutionContext::addRoute(SoNode * from, const char * fromfield, SoNode * to, const char * tofield,
                                SbString * problem) const
{
  SoX3DRoute result;
  std::string message = "There is no node.";
  if (this->isValid() && from && to) {
    const SoX3DNodeRef source = SoX3DContext::getRef(from, PRIVATE(this).get());
    const SoX3DNodeRef destination = SoX3DContext::getRef(to, PRIVATE(this).get());
    message = "The nodes are not X3D nodes.";
    if ((source.info || source.links) && (destination.info || destination.links)) {
      message = SoX3DNodeRef::connect(source, fromfield, destination, tofield);
    }
    if (message.empty()) {
      // It has no effect to add the same route again.
      const int num = this->getNumRoutes();
      for (int i = 0; i < num; i++) {
        const std::shared_ptr<SoX3DContext::Route> & route = PRIVATE(this)->routes[i];
        if (route->nodes[0].node == from && route->nodes[1].node == to && route->fields[0] == fromfield &&
            route->fields[1] == tofield) result.pimpl->route = route;
      }
      if (!result.isValid()) {
        const std::shared_ptr<SoX3DContext::Route> route =
          std::make_shared<SoX3DContext::Route>(source, fromfield, destination, tofield);
        PRIVATE(this)->routes.push_back(route);
        result.pimpl->route = route;
      }
    }
  }
  if (problem) *problem = message.c_str();
  return result;
}

/*!
  Removes a route. Returns \c FALSE if it is not one of these.
*/
SbBool
SoX3DExecutionContext::deleteRoute(const SoX3DRoute & route) const
{
  if (!this->isValid() || !route.isValid()) return FALSE;
  SoX3DContext::Routes & routes = PRIVATE(this)->routes;
  for (size_t i = 0; i < routes.size(); i++) {
    if (routes[i] != route.pimpl->route) continue;
    const std::shared_ptr<SoX3DContext::Route> removed = routes[i];
    routes.erase(routes.begin() + i);
    SoX3DNodeRef::disconnect(removed->nodes[0], removed->fields[0], removed->nodes[1], removed->fields[1]);
    return TRUE;
  }
  return FALSE;
}

/*!
  Returns the number of prototypes which are declared here, either with PROTO, or with
  EXTERNPROTO if they are \a external.
*/
int
SoX3DExecutionContext::getNumProtoDeclarations(const SbBool external) const
{
  int num = 0;
  for (size_t i = 0; this->isValid() && i < PRIVATE(this)->prototypes.size(); i++) {
    if (PRIVATE(this)->prototypes[i]->external == external) num++;
  }
  return num;
}

/*!
  Returns one of the prototypes.
*/
SoX3DProtoDeclaration
SoX3DExecutionContext::getProtoDeclaration(const int index, const SbBool external) const
{
  SoX3DProtoDeclaration result;
  int num = 0;
  for (size_t i = 0; this->isValid() && i < PRIVATE(this)->prototypes.size(); i++) {
    if (PRIVATE(this)->prototypes[i]->external != external || num++ != index) continue;
    result.pimpl->prototype = PRIVATE(this)->prototypes[i];
    result.pimpl->library = PRIVATE(this)->getTop()->library;
  }
  return result;
}

/*!
  Returns the prototype from PROTO with the \a name. It is not valid if there is none.
*/
SoX3DProtoDeclaration
SoX3DExecutionContext::getProtoDeclaration(const char * name) const
{
  SoX3DProtoDeclaration result;
  if (!this->isValid()) return result;
  result.pimpl->prototype = PRIVATE(this)->findPrototype(name, FALSE);
  result.pimpl->library = PRIVATE(this)->getTop()->library;
  return result;
}

/*!
  Returns the prototype from EXTERNPROTO with the \a name. It is not valid if there is
  none.
*/
SoX3DProtoDeclaration
SoX3DExecutionContext::getExternProtoDeclaration(const char * name) const
{
  SoX3DProtoDeclaration result;
  if (!this->isValid()) return result;
  result.pimpl->prototype = PRIVATE(this)->findPrototype(name, TRUE);
  result.pimpl->library = PRIVATE(this)->getTop()->library;
  return result;
}

/*!
  Declares a prototype here, which can be from another scene. It replaces one which
  has the \a name already.
*/
void
SoX3DExecutionContext::updateProtoDeclaration(const char * name, const SoX3DProtoDeclaration & declaration) const
{
  if (!this->isValid() || !declaration.isValid()) return;
  const std::shared_ptr<SoX3DPrototype> source = declaration.pimpl->prototype;
  this->removeProtoDeclaration(name, source->external);
  if (source->name == name) PRIVATE(this)->prototypes.push_back(source);
  else PRIVATE(this)->prototypes.push_back(source->copy(name));
  // Prototypes from other files can use others in those.
  PRIVATE(this)->getTop()->addLibrary(declaration.pimpl->library);
}

/*!
  Removes a declaration. Instances are not changed.
*/
void
SoX3DExecutionContext::removeProtoDeclaration(const char * name, const SbBool external) const
{
  if (!this->isValid()) return;
  SoX3DContext::Prototypes & prototypes = PRIVATE(this)->prototypes;
  for (size_t i = prototypes.size(); i > 0; i--) {
    if (prototypes[i - 1]->name == name && prototypes[i - 1]->external == external) {
      prototypes.erase(prototypes.begin() + (i - 1));
    }
  }
}

/*!
  Reads the file with a prototype, if this has not been done yet. Returns \c FALSE if
  it can not be found.
*/
SbBool
SoX3DExecutionContext::loadProto(const SoX3DProtoDeclaration & declaration) const
{
  if (!this->isValid() || !declaration.isValid()) return FALSE;
  SoX3DSceneBuilder builder(PRIVATE(this));
  return builder.loadPrototype(declaration.pimpl->prototype);
}

/*!
  Returns the type of a \a node, such as "Transform", or the name of the prototype it
  is an instance of.
*/
SbString
SoX3DExecutionContext::getNodeTypeName(SoNode * node) const
{
  const SoX3DNodeRef ref = SoX3DContext::getRef(node, PRIVATE(this).get());
  if (ref.links) return ref.links->name.c_str();
  if (ref.info) return ref.info->name;
  return node ? node->getTypeId().getName().getString() : "";
}

/*!
  Returns the number of fields of a \a node.
*/
int
SoX3DExecutionContext::getNumFields(SoNode * node) const
{
  const SoX3DNodeRef ref = SoX3DContext::getRef(node, PRIVATE(this).get());
  if (ref.links) return int(ref.links->order.size());
  if (!ref.info) return 0;
  const SbBool isscript = node->isOfType(SoX3DScript::getClassTypeId());
  return ref.info->numfields + (isscript ? static_cast<SoX3DScript *>(node)->getNumUserFields() : 0);
}

/*!
  Returns one of the fields of a \a node.
*/
SoX3DFieldRef
SoX3DExecutionContext::getField(SoNode * node, const int index) const
{
  if (index < 0 || index >= this->getNumFields(node)) return SoX3DFieldRef();
  const SoX3DNodeRef ref = SoX3DContext::getRef(node, PRIVATE(this).get());
  if (ref.links) return this->getField(node, ref.links->order[index].c_str());
  if (index < ref.info->numfields) return this->getField(node, ref.info->fields[index].name);
  return this->getField(node, static_cast<SoX3DScript *>(node)->getUserField(index - ref.info->numfields)->name);
}

/*!
  Returns the field with a \a name. It is not valid if there is none. Fields which are
  \c INPUT_OUTPUT can also be found with the names of their events, such as
  "set_translation" and "translation_changed".
*/
SoX3DFieldRef
SoX3DExecutionContext::getField(SoNode * node, const char * name) const
{
  SoX3DFieldRef result;
  const SoX3DNodeRef ref = SoX3DContext::getRef(node, PRIVATE(this).get());
  if (!ref.info && !ref.links) return result;
  SoX3DFieldRefP * field = result.pimpl;
  const auto find = [&](const std::string & text, const SbBool both) -> SoX3DFieldRefP * {
    if (ref.links) {
      const std::map<std::string, SoX3DInterface::Field>::const_iterator it = ref.links->fields.find(text);
      if (it == ref.links->fields.end()) return NULL;
      field->access = it->second.access;
      field->type = it->second.type;
    }
    else {
      const SoX3DTypeInfo::FieldInfo * info = ref.findField(text);
      if (!info) return NULL;
      field->access = info->access;
      field->type = info->type;
    }
    field->name = text;
    return both && field->access != SoX3DTypeInfo::INPUT_OUTPUT ? NULL : field;
  };
  if (!so_x3d_find_event(name, FALSE, find) && !so_x3d_find_event(name, TRUE, find)) return SoX3DFieldRef();
  field->links = ref.links;
  field->node = std::make_shared<SoX3DWeakNode>(node);
  return result;
}

#undef PRIVATE

#endif // HAVE_X3D
