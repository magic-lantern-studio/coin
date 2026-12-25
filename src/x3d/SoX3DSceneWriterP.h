#ifndef COIN_SOX3DSCENEWRITERP_H
#define COIN_SOX3DSCENEWRITERP_H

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

#include <deque>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>

#include "x3d/SoX3DContextP.h"
#include "x3d/SoX3DEncoderP.h"
#include "x3d/SoX3DNodeRefP.h"
#include "x3d/SoX3DPrototypeP.h"

class SoField;
class SoNode;
class SoX3DFieldValue;
class SoX3DScene;

// Finds what is in a scene, and gives it to the encoder for one of the encodings.
class SoX3DSceneWriter {
public:
  SoX3DSceneWriter(SoX3DEncoder & encoder);
  ~SoX3DSceneWriter();

  // Writes a file with the nodes. The scene is the one they are in, for the names and
  // what is in the header, and can be NULL. If it is the only node, all of it is written.
  void write(const std::vector<SoNode *> & roots, SoX3DScene * scene);

private:
  typedef SoX3DTypeInfo::FieldInfo FieldInfo;
  typedef SoX3DTypeInfo::NodeInfo NodeInfo;
  typedef std::shared_ptr<SoX3DPrototype> PrototypePtr;
  typedef std::vector<SoX3DCommand> Commands;

  // The names which are used in the file or in a prototype.
  class Names {
  public:
    // Returns the name, or a similar one if it is used already or not allowed.
    std::string add(const std::string & wanted);
    SbBool has(const std::string & name) const { return this->used.count(name) > 0; }
  private:
    std::set<std::string> used;
  };

  // A node which is written.
  struct Entry {
    Entry(void) : info(NULL), scene(FALSE), count(0), needsname(FALSE), written(FALSE) { }
    const NodeInfo * info;
    SbBool scene; // it is a scene in the scene, which is like a group
    std::shared_ptr<const SoX3DInterface> links; // if it is an instance
    int count; // how many times it is in the scene
    std::string name;
    SbBool needsname;
    SbBool written;
  };
  struct NodeField {
    const FieldInfo * info;
    SbBool declared; // by a script
    std::vector<SoNode *> nodes;
  };
  struct Route {
    SoNode * from;
    std::string fromfield;
    SoNode * to;
    std::string tofield;
  };
  typedef std::pair<SoNode *, std::string> Event; // a field of a node or instance
  typedef std::set<std::pair<const SoField *, const SoField *> > Connections;

  // The nodes in a prototype.
  struct TreeNode {
    TreeNode(void) : info(NULL), written(FALSE) { }
    const FieldInfo * findField(const std::string & name) const;
    const NodeInfo * info;
    PrototypePtr prototype;
    std::string name;
    std::vector<std::shared_ptr<const SoX3DDeclaration> > fields;
    std::vector<std::pair<std::string, std::shared_ptr<const SoField> > > values;
    std::vector<std::pair<std::string, std::vector<TreeNode *> > > children;
    std::vector<std::pair<std::string, std::string> > is;
    SbBool written;
  };
  struct Tree {
    std::deque<TreeNode> nodes; // all of them
    std::vector<TreeNode *> roots;
    std::map<std::string, TreeNode *> last; // with this name
    std::vector<std::vector<std::string> > routes;
    Names names;
  };

  void warn(const std::string & message);
  static SbBool isValueField(const FieldInfo * info);
  static SbBool isNodeField(const FieldInfo * info);

  void find(SoNode * node);
  std::vector<NodeField> getNodeFields(SoNode * node, const Entry & entry) const;
  void findRoutes(const SoX3DContext & context);
  void findConnections(void);
  void addNames(const SoX3DContext * context);
  const SoNode * getDefault(const SoNode * node);

  void writeHeader(const SoX3DScene * scene, const SbBool complete);
  void writeNode(SoNode * node, const NodeInfo * parent, const std::string & field);
  void writeFields(SoNode * node, const Entry & entry);
  SoX3DFieldValue getValue(const FieldInfo * info, const SoField & value);
  void writeRoutes(const SoX3DScene * scene, const SbBool complete);
  static std::string getContainer(const NodeInfo * parent, const std::string & field, const NodeInfo * info,
                                  const SbBool instance);

  void addPrototype(const PrototypePtr & prototype, const std::set<const SoX3DPrototype *> & visible);
  void addPrototypes(const Commands & commands, const std::set<const SoX3DPrototype *> & visible);
  void addPrototypesOf(const SoX3DPrototype & prototype, std::set<const SoX3DPrototype *> visible);
  void setName(const SoX3DPrototype * prototype);
  void writePrototype(const SoX3DPrototype & prototype);
  void makeTree(const Commands & commands, const SoX3DPrototype & prototype, Tree & tree) const;
  void addToTree(Tree & tree, TreeNode * parent, const std::string & field, TreeNode * node) const;
  void writeTree(TreeNode & node, const NodeInfo * parent, const std::string & field);
  static const NodeInfo * getType(const SoX3DPrototype & prototype);

  SoX3DEncoder & encoder;
  double anglescale;
  std::set<std::string> messages;
  std::map<SoNode *, Entry> entries;
  std::vector<SoNode *> order; // in which they are found
  std::vector<const SoX3DContext *> contexts; // of the scenes in the scene
  Names names;
  std::map<int, SoNode *> defaults; // by type, these have a reference
  std::vector<Route> routes;
  Connections connections; // which the routes make
  std::vector<PrototypePtr> prototypes;
  std::set<const SoX3DPrototype *> added;
  std::map<const SoX3DPrototype *, std::string> prototypenames;
  Names usedprototypes;
};

#endif // !COIN_SOX3DSCENEWRITERP_H
