#ifndef COIN_SOX3DSCENEBUILDERP_H
#define COIN_SOX3DSCENEBUILDERP_H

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

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <map>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include <Inventor/X3Dnodes/SoX3DDB.h>
#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>

#include "x3d/SoX3DContextP.h"
#include "x3d/SoX3DNodeRefP.h"
#include "x3d/SoX3DPrototypeP.h"
#include "x3d/SoX3DUrlP.h"

class SoField;
class SoNode;
class SoX3DScene;
class SoX3DValueParser;

// Makes a scene from what the readers for the encodings find. The line numbers
// are for messages.
class SoX3DSceneBuilder {
public:
  typedef SoX3DTypeInfo::FieldInfo FieldInfo;
  typedef SoX3DTypeInfo::NodeInfo NodeInfo;

  // If there is a library, only the prototypes are read, and no scene is made.
  SoX3DSceneBuilder(const std::string & filename, const SoX3DDB::Limits & limits,
                    SoX3DLibrary * library = NULL);
  // For adding to a scene which exists.
  SoX3DSceneBuilder(const std::shared_ptr<SoX3DContext> & context);
  ~SoX3DSceneBuilder();

  // An error, which means that the scene can not be read.
  void error(const int line, const char * format, ...);
  // Something which is left out. The same message is only given once.
  void warning(const int line, const char * format, ...);
  // The same, but not again for the same feature.
  void unsupported(const int line, const std::string & feature);

  void setVersion(const int line, const std::string & version);
  void setProfile(const int line, const std::string & profile);
  void addComponent(const int line, const std::string & name, const int level);
  void addUnit(const int line, const std::string & category, const std::string & name,
               const double factor);
  void addMeta(const std::string & name, const std::string & content);

  void setEncoding(const char * encoding);

  // Starts the declaration of a prototype. After it come the fields, and either
  // the body or the URLs, and then one of the functions to end it.
  void beginPrototype(const std::string & name);
  // Returns the field, or NULL if there is no such type.
  const FieldInfo * addInterfaceField(const int line, const SoX3DTypeInfo::AccessType access,
                                      const std::string & type, const std::string & name);
  // The default value of the last field.
  SbBool readDefault(SoX3DValueParser & parser);
  void beginDefaultNodes(void);
  void endDefaultNodes(void);
  void beginPrototypeBody(void);
  void endPrototype(const int line);
  void endExternalPrototype(const std::vector<std::string> & urls);

  // Starts a node, whose fields are set until endNode(). It can be an instance of
  // a prototype, or must be one. It can be a type which is not supported, and is
  // left out then. Returns FALSE if the type is not known at all, and there is
  // nothing to end then.
  SbBool beginNode(const int line, const std::string & type, const SbBool instance = FALSE);
  // Sets the name of the current node.
  void define(const int line, const std::string & name);
  // Ends the node and adds it to a field of the node it is in, or to the scene.
  // The name of the field can be empty, for the default. This returns FALSE after
  // an error.
  SbBool endNode(const int line, const std::string & field);
  void useNode(const int line, const std::string & name, const std::string & field);

  // The type of the current node, or the name of its prototype.
  std::string getNodeType(void) const;
  const FieldInfo * findField(const std::string & name) const;
  // Declares a field of the current node, which must be a script or shader. If the
  // type does not exist, this returns NULL.
  const FieldInfo * addField(const int line, const SoX3DTypeInfo::AccessType access,
                             const std::string & type, const std::string & name);
  void setURLs(const std::vector<std::string> & urls);
  // Reads the value of a field which does not have nodes.
  SbBool readField(SoX3DValueParser & parser, const FieldInfo * field);
  // Must be called before the nodes for a field in an instance.
  void beginNodes(const FieldInfo * field);
  // The field of the current node is one of the prototype.
  void addIS(const int line, const std::string & field, const std::string & prototypefield);

  // The nodes can be defined later.
  void addRoute(const int line, const std::string & fromnode, const std::string & fromfield,
                const std::string & tonode, const std::string & tofield);
  void addImport(const int line, const std::string & inlinename, const std::string & exported,
                 const std::string & name);
  void addExport(const int line, const std::string & name, const std::string & exported);

  // Returns the scene, which has no references.
  SoX3DScene * finish(void);

  // These are for adding to a scene. The nodes have no references.
  SoNode * createNode(const std::string & type);
  SoNode * createInstance(const std::shared_ptr<SoX3DPrototype> & prototype);
  SbBool loadPrototype(const std::shared_ptr<SoX3DPrototype> & prototype);

private:
  typedef std::shared_ptr<SoX3DPrototype> PrototypePtr;
  typedef std::shared_ptr<const SoField> FieldPtr;
  typedef std::vector<SoX3DCommand> Commands;
  typedef std::vector<std::shared_ptr<const SoX3DDeclaration> > Declarations;

  struct OpenNode : public SoX3DNodeRef {
    PrototypePtr prototype;
    Declarations fields; // of a script or shader
    std::string name;
    std::map<std::string, FieldPtr> values; // only for instances
    // The fields with nodes. In an instance, they can be there without any.
    std::vector<std::pair<const FieldInfo *, std::vector<SoX3DNodeRef> > > children;
    std::vector<std::pair<std::string, std::string> > is; // fields of this and the prototype
  };
  struct Route {
    int line;
    std::string fromnode, fromfield, tonode, tofield;
  };
  struct Import {
    int line;
    std::string inlinename, exported;
  };
  // Where names are valid, which is a scene or an instance of a prototype.
  struct Scope {
    Scope(void) : hasscripts(FALSE), prototype(NULL), instance(NULL) { }
    std::shared_ptr<SoX3DContext> scene; // or instance
    SbBool hasscripts;
    std::vector<std::shared_ptr<SoX3DContext::Route> > connected;
    std::vector<OpenNode> open;
    std::map<std::string, SoX3DNodeRef> names;
    std::vector<Route> routes;
    // These are only for instances.
    const SoX3DPrototype * prototype;
    const OpenNode * instance;
    SoX3DUrl::Context context;
    std::shared_ptr<SoX3DInterface> links;
    std::vector<SoX3DNodeRef> roots;
    std::map<std::string, std::vector<SoX3DNodeRef> > defaults;
  };
  // A declaration which is being read. The calls for nodes are stored in it.
  struct Recording {
    PrototypePtr prototype; // NULL if this is not for one, and nothing is stored
    Commands * commands;
    std::vector<OpenNode> open; // without values
    std::vector<PrototypePtr> prototypes;
  };

  std::string getLocation(const int line) const;
  void post(const int line, const std::string & message);
  SoX3DCommand * record(const SoX3DCommand::Type type, const int line);
  PrototypePtr findPrototype(const std::string & name) const;
  void addPrototype(const int line, const PrototypePtr & prototype);
  PrototypePtr resolve(const int line, const PrototypePtr & prototype);
  const SoX3DLibrary::Prototypes & load(const std::string & file);
  const NodeInfo * getType(const int line, const PrototypePtr & prototype);

  void begin(const int line, const NodeInfo * info, const PrototypePtr & prototype);
  void checkGeospatial(const int line, const SoX3DTypeInfo::NodeInfo * info);
  void declare(const std::shared_ptr<const SoX3DDeclaration> & field);
  void setValue(const FieldInfo * field, const FieldPtr & value);
  SbBool replay(const Commands & commands);
  SbBool instantiate(const int line, const OpenNode & instance, SoX3DNodeRef & result);
  SbBool getNodes(const SoX3DPrototype::Field * field, std::vector<SoX3DNodeRef> & nodes);
  void addNode(const int line, const SoX3DNodeRef & node, const std::string & field);
  SbBool checkLimits(const int line);
  void connect(const Route & route);
  static const FieldInfo * findField(const OpenNode & node, const std::string & name);
  static std::string getType(const OpenNode & node);
  FieldPtr parseField(SoX3DValueParser & parser, const FieldInfo * field, SbBool & ok);

  void finishNodes(void);
  SoNode * release(SoNode * node);

  std::string filename;
  SoX3DUrl::Context context;
  SoX3DDB::Limits limits;
  SoX3DScene * scene;
  Scope root;
  Scope * scope;
  int depth; // of instances
  std::vector<Recording> recordings;
  Commands ignored; // for the scene in a library
  std::vector<PrototypePtr> prototypes;
  std::shared_ptr<SoX3DLibrary> ownlibrary;
  SoX3DLibrary * library;
  std::map<std::string, Import> imports;
  std::vector<std::pair<int, std::pair<std::string, std::string> > > exports;
  std::vector<SoNode *> nodes; // these have a reference
  std::set<std::string> reported;
  std::set<std::string> messages;
  double size; // of what has been made from prototypes
  SbBool failed;
  double instances;
  double anglescale;
  int numwarnings;
};

// Whether the values of a field are angles.
SbBool so_x3d_is_angle(const SoX3DTypeInfo::FieldInfo * field);
// Returns the field of a node which another one is for if that is not given, or NULL.
const SoX3DTypeInfo::FieldInfo * so_x3d_find_container(const SoX3DTypeInfo::NodeInfo * parent,
                                                       const SoX3DTypeInfo::NodeInfo * node);

#endif // !COIN_SOX3DSCENEBUILDERP_H
