#ifndef COIN_SOX3DNODEREFP_H
#define COIN_SOX3DNODEREFP_H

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

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>

class SoField;
class SoNode;
class SoX3DContext;
class SoX3DInline;
class SoX3DPrototype;
class SoX3DWeakNode;

// What the fields of an instance of a prototype are in the nodes it is made of.
class SoX3DInterface {
public:
  struct Target {
    SoNode * node;
    std::string field;
  };
  struct Field {
    std::string type;
    SoX3DTypeInfo::AccessType access;
    std::vector<Target> targets; // these are removed when the node is destroyed
    std::shared_ptr<SoField> value; // only if there were no targets at the start
  };

  SoX3DInterface(void) : top(NULL) { }
  ~SoX3DInterface();
  void addField(const std::string & name, const std::string & type, const SoX3DTypeInfo::AccessType access);
  void addTarget(const std::string & name, const Target & target);
  // For fields which are not used in the prototype. This has no effect for others.
  void setValue(const std::string & name, const SoField & value);

  // The first node of an instance is what other nodes have, so this is where to
  // find the instance for it. It is not found by what is in the instance.
  static void add(SoNode * node, const std::shared_ptr<const SoX3DInterface> & interface);
  static std::shared_ptr<const SoX3DInterface> find(const SoNode * node, const SoX3DContext * viewer);
  // Which nodes are the default of the prototype for a field, so that they can be left
  // out when the instance is written.
  void setDefaultNodes(const std::string & name, const std::vector<SoNode *> & nodes);
  SbBool isDefault(const std::string & name, const std::vector<SoNode *> & nodes) const;
  typedef std::vector<std::pair<const SoNode *, std::shared_ptr<const SoX3DInterface> > > List;
  static List findAll(const SoX3DContext * top);

  std::string name; // of the prototype
  std::shared_ptr<SoX3DPrototype> prototype; // which can be an external one
  const SoX3DContext * top; // the scene it is in, which can have been destroyed
  std::map<std::string, Field> fields;
  std::vector<std::string> order; // the names of the fields
  std::map<std::string, std::vector<std::shared_ptr<SoX3DWeakNode> > > defaults;

private:
  void removeTargets(const SoNode * node);
  std::map<const SoNode *, std::unique_ptr<SoX3DWeakNode> > nodes;

  SoX3DInterface(const SoX3DInterface &); // not implemented
  SoX3DInterface & operator=(const SoX3DInterface &);
};

// The interfaces for the copy of a scene. All parts of that have the same ones.
class SoX3DInterfaceCopies {
public:
  typedef std::function<SoNode * (const SoNode *)> Find;

  // Copies all interfaces of a scene. The function returns the copy of a node, or
  // NULL if that has not been copied.
  SoX3DInterfaceCopies(const SoX3DContext * from, const SoX3DContext * to, const Find & find);
  SoNode * find(const SoNode * node) const { return this->findnode(node); }
  // Returns the one for an interface and the first node of the instance.
  std::shared_ptr<const SoX3DInterface> get(const std::shared_ptr<const SoX3DInterface> & interface, const SoNode * node);
  // The same if it has been copied, and otherwise NULL.
  const SoX3DInterface * get(const SoX3DInterface * interface) const;

private:
  const SoX3DContext * top;
  Find findnode;
  std::map<const SoX3DInterface *, std::shared_ptr<const SoX3DInterface> > copies;
};

// A node from a file, as it is seen by routes. For an instance of a prototype,
// this is the first node in that.
struct SoX3DNodeRef {
  SoX3DNodeRef(void) : info(NULL), node(NULL), instances(0.0) { }

  const SoX3DTypeInfo::NodeInfo * info; // NULL if it is not known
  SoNode * node;    // NULL if the type is not supported
  double instances; // number of nodes, including those in its fields
  std::shared_ptr<const SoX3DInterface> links; // NULL if it is not an instance

  // Finds a field of the node, which can also be one a script has declared. This is
  // not for instances.
  const SoX3DTypeInfo::FieldInfo * findField(const std::string & name) const;
  // Finds the fields for one end of a route. Returns what is wrong with it, or an
  // empty string.
  std::string findTargets(const std::string & name, const SbBool output,
                          std::vector<SoX3DInterface::Target> & targets, std::string & type) const;

  // Makes a route. Returns what is wrong with it, or an empty string.
  static std::string connect(const SoX3DNodeRef & from, const std::string & fromfield,
                             const SoX3DNodeRef & to, const std::string & tofield);
  // Removes it from a copy of the second node, which still has the connection.
  static void disconnect(const SoX3DNodeRef & from, const std::string & fromfield,
                         const SoX3DNodeRef & to, const std::string & tofield);
  // The same for the copies of the nodes, which the function returns.
  SoX3DNodeRef copy(SoX3DInterfaceCopies & copies) const;
};

// A route where at least one of the nodes is in an SoX3DInline, which can be read
// later or again.
struct SoX3DImportRoute {
  struct End {
    End(void) : inlinenode(NULL) { }
    SoX3DNodeRef node; // not used if there is an inlinenode
    SoX3DInline * inlinenode;
    std::string exported; // the name of the node in it
    std::string field;
  };
  End ends[2]; // from and to
  std::string location; // for messages
};

// Finds a field from its name in a route, where those which are inputOutput have
// two more names. The function is given the names to try, and returns NULL if
// there is no such field, or one which is not inputOutput if it needs to be.
template <class Find> auto
so_x3d_find_event(const std::string & name, const SbBool output, const Find & find) -> decltype(find(name, FALSE))
{
  const size_t length = name.length();
  if (const auto field = find(name, FALSE)) return field;
  if (!output && name.compare(0, 4, "set_") == 0) return find(name.substr(4), TRUE);
  if (output && length > 8 && name.compare(length - 8, 8, "_changed") == 0) return find(name.substr(0, length - 8), TRUE);
  return NULL;
}

#endif // !COIN_SOX3DNODEREFP_H
