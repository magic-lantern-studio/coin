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
#include <set>
#include <string>
#include <utility>
#include <vector>

#include <Inventor/X3Dnodes/SoX3DDB.h>
#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>

#include "x3d/SoX3DUrlP.h"

class SoNode;
class SoX3DScene;
class SoX3DValueParser;

// Makes a scene from what the readers for the encodings find. The line numbers
// are for messages.
class SoX3DSceneBuilder {
public:
  SoX3DSceneBuilder(const std::string & filename, const SoX3DDB::Limits & limits);
  ~SoX3DSceneBuilder();

  // An error, which means that the scene can not be read.
  void error(const int line, const char * format, ...);
  // Something which is left out.
  void warning(const int line, const char * format, ...);
  // The same, but not again for the same feature.
  void unsupported(const int line, const std::string & feature);

  void setVersion(const int line, const std::string & version);
  void setProfile(const int line, const std::string & profile);
  void addComponent(const int line, const std::string & name, const int level);
  void addUnit(const int line, const std::string & category, const std::string & name,
               const double factor);
  void addMeta(const std::string & name, const std::string & content);

  // The nodes of this type will be left out.
  void addPrototype(const int line, const std::string & name, const char * statement);

  // Starts a node, whose fields are set until endNode(). It can be a type which
  // is not supported, and is left out then. Returns FALSE if the type is not
  // known at all, and there is nothing to end then.
  SbBool beginNode(const int line, const std::string & type);
  // Sets the name of the current node.
  void define(const int line, const std::string & name);
  // Ends the node and adds it to a field of the node it is in, or to the scene.
  // The name of the field can be empty, for the default. This returns FALSE after
  // an error.
  SbBool endNode(const int line, const std::string & field);
  void useNode(const int line, const std::string & name, const std::string & field);

  // The current node.
  const SoX3DTypeInfo::NodeInfo * getNodeInfo(void) const { return this->open.back().info; }
  // Reads the value of a field which does not have nodes.
  SbBool readField(SoX3DValueParser & parser, const SoX3DTypeInfo::FieldInfo * field);

  // The nodes can be defined later.
  void addRoute(const int line, const std::string & fromnode, const std::string & fromfield,
                const std::string & tonode, const std::string & tofield);

  // Returns the scene, which has no references.
  SoX3DScene * finish(void);

private:
  struct Node {
    const SoX3DTypeInfo::NodeInfo * info;
    SoNode * node;    // NULL if the type is not supported
    double instances; // number of nodes, including those in its fields
  };
  struct OpenNode : public Node {
    std::string name;
    std::vector<std::pair<const SoX3DTypeInfo::FieldInfo *, std::vector<SoNode *> > > children;
  };
  struct Route {
    int line;
    std::string fromnode, fromfield, tonode, tofield;
  };

  std::string getLocation(const int line) const;
  void addNode(const int line, const Node & node, const std::string & field);
  const SoX3DTypeInfo::FieldInfo * findRouteField(const Route & route, const Node & node,
                                                  const std::string & name, const SbBool from);
  void connect(const Route & route);

  std::string filename;
  SoX3DUrl::Directories directories;
  SoX3DDB::Limits limits;
  SoX3DScene * scene;
  std::vector<OpenNode> open;
  std::vector<SoNode *> nodes; // these have a reference
  std::map<std::string, Node> names;
  std::set<std::string> reported;
  std::vector<Route> routes;
  double instances;
  double anglescale;
  int numwarnings;
};

#endif // !COIN_SOX3DSCENEBUILDERP_H
