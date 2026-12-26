// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2026 Wizzer Works
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  For information concerning this source file, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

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
