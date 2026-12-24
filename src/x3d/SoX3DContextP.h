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

#ifndef COIN_SOX3DCONTEXTP_H
#define COIN_SOX3DCONTEXTP_H

#ifndef COIN_INTERNAL
#error this is a private header file
#endif // !COIN_INTERNAL

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "x3d/SoX3DNodeRefP.h"
#include "x3d/SoX3DPrototypeP.h"
#include "x3d/SoX3DUrlP.h"
#include "x3d/SoX3DWeakNodeP.h"

class SoBase;
class SoX3DScene;
class SoX3DScript;

// Where the names of nodes are valid, which is a scene or an instance of a
// prototype. It is what an SoX3DExecutionContext refers to.
class SoX3DContext {
public:
  struct Name {
    SoX3DNodeRef ref;
    std::shared_ptr<SoX3DWeakNode> node;
  };
  struct Route {
    Route(const SoX3DNodeRef & from, const std::string & fromfield, const SoX3DNodeRef & to, const std::string & tofield)
      : source(from.node), destination(to.node) {
      this->nodes[0] = from;
      this->nodes[1] = to;
      this->fields[0] = fromfield;
      this->fields[1] = tofield;
    }
    SbBool isValid(void) const { return this->source.get() && this->destination.get(); }
    SoX3DNodeRef nodes[2];
    std::string fields[2];
    SoX3DWeakNode source, destination;
  };
  struct Import {
    std::shared_ptr<SoX3DWeakNode> inlinenode;
    std::string exported;
  };
  typedef std::vector<std::shared_ptr<Route> > Routes;
  typedef std::vector<std::shared_ptr<SoX3DPrototype> > Prototypes;

  SoX3DContext(void) : scene(NULL), instance(NULL), encoding("SCRIPTED") { }

  // Returns the scene this is in, or NULL if that has been destroyed.
  SoX3DScene * getScene(void) const;
  const SoX3DContext * getTop(void) const;
  // Whether this is in the instance, so that it sees what that is made of.
  SbBool isInside(const SoX3DInterface * other) const;
  void setName(const std::string & name, const SoX3DNodeRef & ref);
  const SoX3DNodeRef * findName(const std::string & name) const; // NULL if there is none
  // How the node is seen from here.
  static SoX3DNodeRef getRef(SoNode * node, const SoX3DContext * viewer);
  std::shared_ptr<SoX3DPrototype> findPrototype(const std::string & name, const SbBool external) const;
  void removeInvalidRoutes(void);
  void setImport(const std::string & name, SoNode * inlinenode, const std::string & exported);
  // For prototypes from another scene.
  void addLibrary(const std::shared_ptr<SoX3DLibrary> & other) const;
  // Calls the function for a node and for all it is in, the nearest first, until it
  // returns TRUE. Returns whether it has. What the last node is in is left out.
  static SbBool findAbove(const SoBase * node, const std::function<SbBool (const SoBase *)> & found,
                          const SoBase * last = NULL);

  // Copies everything except the scene and the parent.
  void copy(const SoX3DContext & from, SoX3DInterfaceCopies & copies);

  SoX3DScene * scene; // only at the top
  std::shared_ptr<SoX3DContext> parent; // of an instance
  const SoX3DInterface * instance; // only for comparing
  std::map<std::string, Name> names;
  std::map<std::string, Import> imports; // only at the top
  Routes routes;
  Prototypes prototypes;
  std::shared_ptr<SoX3DLibrary> library; // only at the top, never NULL there
  std::string encoding, url;
  SoX3DUrl::Context readcontext;
};

#endif // !COIN_SOX3DCONTEXTP_H
