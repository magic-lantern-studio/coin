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

class SoNode;
class SoX3DInline;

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
    std::vector<Target> targets; // these have a reference to the node
  };

  SoX3DInterface(void) { }
  ~SoX3DInterface();
  void addTarget(const std::string & name, const Target & target);

  std::map<std::string, Field> fields;

private:
  SoX3DInterface(const SoX3DInterface &); // not implemented
  SoX3DInterface & operator=(const SoX3DInterface &);
};

// A node from a file, as it is seen by routes. For an instance of a prototype,
// this is the first node in that.
struct SoX3DNodeRef {
  SoX3DNodeRef(void) : info(NULL), node(NULL), instances(0.0) { }

  const SoX3DTypeInfo::NodeInfo * info; // NULL if it is not known
  SoNode * node;    // NULL if the type is not supported
  double instances; // number of nodes, including those in its fields
  std::shared_ptr<const SoX3DInterface> links; // NULL if it is not an instance

  // Makes a route. Returns what is wrong with it, or an empty string.
  static std::string connect(const SoX3DNodeRef & from, const std::string & fromfield,
                             const SoX3DNodeRef & to, const std::string & tofield);
  // Removes it from a copy of the second node, which still has the connection.
  static void disconnect(const SoX3DNodeRef & from, const std::string & fromfield,
                         const SoX3DNodeRef & to, const std::string & tofield);
  // The same for the copies of the nodes, which the function returns.
  SoX3DNodeRef copy(const std::function<SoNode * (const SoNode *)> & find) const;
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
