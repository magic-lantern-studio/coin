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

#ifndef COIN_SOX3DEXECUTIONCONTEXT_H
#define COIN_SOX3DEXECUTIONCONTEXT_H

#include <memory>

#include <Inventor/SbString.h>
#include <Inventor/X3Dnodes/SoX3DFieldRef.h>
#include <Inventor/X3Dnodes/SoX3DProtoDeclaration.h>
#include <Inventor/X3Dnodes/SoX3DRoute.h>

class SoNode;
class SoX3DContext;
class SoX3DScene;

class COIN_DLL_API SoX3DExecutionContext {
public:
  SoX3DExecutionContext(void);
  ~SoX3DExecutionContext();

  SbBool isValid(void) const;
  SbBool isPrototype(void) const;
  SbBool operator==(const SoX3DExecutionContext & other) const;
  SoX3DScene * getScene(void) const;

  SbString getEncoding(void) const;
  SbString getWorldURL(void) const;

  int getNumRootNodes(void) const;
  SoNode * getRootNode(const int index) const;

  SoNode * createNode(const char * type) const;
  SoNode * createProto(const char * name) const;
  SoNode * createProto(const SoX3DProtoDeclaration & declaration) const;

  SoNode * getNamedNode(const char * name) const;
  void updateNamedNode(const char * name, SoNode * node) const;
  void removeNamedNode(const char * name) const;
  SbString getNodeName(const SoNode * node) const;

  SoNode * getImportedNode(const char * name) const;
  SbBool updateImportedNode(SoNode * inlinenode, const char * exported, const char * name) const;
  void removeImportedNode(const char * name) const;

  int getNumRoutes(void) const;
  SoX3DRoute getRoute(const int index) const;
  SoX3DRoute addRoute(SoNode * from, const char * fromfield, SoNode * to, const char * tofield,
                      SbString * problem = NULL) const;
  SbBool deleteRoute(const SoX3DRoute & route) const;

  int getNumProtoDeclarations(const SbBool external) const;
  SoX3DProtoDeclaration getProtoDeclaration(const int index, const SbBool external) const;
  SoX3DProtoDeclaration getProtoDeclaration(const char * name) const;
  SoX3DProtoDeclaration getExternProtoDeclaration(const char * name) const;
  void updateProtoDeclaration(const char * name, const SoX3DProtoDeclaration & declaration) const;
  void removeProtoDeclaration(const char * name, const SbBool external) const;
  SbBool loadProto(const SoX3DProtoDeclaration & declaration) const;

  SbString getNodeTypeName(SoNode * node) const;
  int getNumFields(SoNode * node) const;
  SoX3DFieldRef getField(SoNode * node, const int index) const;
  SoX3DFieldRef getField(SoNode * node, const char * name) const;

private:
  friend class SoX3DBrowser;
  friend class SoX3DScene;
  friend class SoX3DScript;
  SoX3DExecutionContext(const std::shared_ptr<SoX3DContext> & context);

  std::shared_ptr<SoX3DContext> pimpl;
};

#endif // !COIN_SOX3DEXECUTIONCONTEXT_H
