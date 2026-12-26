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
