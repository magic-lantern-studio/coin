#ifndef COIN_SOX3DSCENE_H
#define COIN_SOX3DSCENE_H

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

#include <map>
#include <memory>
#include <string>
#include <vector>

#include <Inventor/X3Dnodes/SoX3DExecutionContext.h>
#include <Inventor/nodes/SoSubNode.h>
#include <Inventor/nodes/SoSeparator.h>

class SbLine;
class SbName;
class SbVec3d;
class SoPath;
class SbString;
class SoPerspectiveCamera;
class SoX3DBackgroundNode;
class SoX3DContext;
class SoX3DFog;
class SoX3DNavigationInfo;
class SoX3DBrowserP;
class SoX3DPointer;
class SoX3DSceneP;
class SoX3DScript;
struct SoX3DImportRoute;
struct SoX3DNodeRef;
class SoX3DViewpointNode;

class COIN_DLL_API SoX3DScene : public SoSeparator {
  typedef SoSeparator inherited;
  SO_NODE_HEADER(SoX3DScene);

public:
  static void initClass(void);
  SoX3DScene(void);

  void setVersion(const SbString & version);
  const SbString & getVersion(void) const;
  void setProfile(const SbString & profile);
  const SbString & getProfile(void) const;

  void addComponent(const SbString & name, int level);
  int getNumComponents(void) const;
  const SbString & getComponentName(int index) const;
  int getComponentLevel(int index) const;

  void addMeta(const SbString & name, const SbString & content);
  void setMeta(const SbString & name, const SbString & content);
  void removeMeta(const SbString & name);
  int getNumMeta(void) const;
  const SbString & getMetaName(int index) const;
  const SbString & getMetaContent(int index) const;

  void addUnit(const SbString & category, const SbString & name, double factor);
  int getNumUnits(void) const;
  const SbString & getUnitCategory(int index) const;
  const SbString & getUnitName(int index) const;
  double getUnitFactor(int index) const;

  SoX3DExecutionContext getExecutionContext(void) const;

  void setNamedNode(const SbName & name, SoNode * node);
  SoNode * getNamedNode(const SbName & name) const;

  SoNode * getExportedNode(const char * name) const;
  void updateExportedNode(const char * name, SoNode * node);
  void removeExportedNode(const char * name);

  SoX3DViewpointNode * getBoundViewpoint(void);
  SoX3DNavigationInfo * getBoundNavigationInfo(void);
  SoX3DBackgroundNode * getBoundBackground(void);
  SoX3DFog * getBoundFog(void);
  SoPerspectiveCamera * getCamera(void);
  SbVec3d getGeoOrigin(void);
  float getNavigationSpeed(void);

  void callback(SoCallbackAction * action) override;
  void getBoundingBox(SoGetBoundingBoxAction * action) override;
  void GLRenderBelowPath(SoGLRenderAction * action) override;
  void GLRenderInPath(SoGLRenderAction * action) override;
  void handleEvent(SoHandleEventAction * action) override;
  void rayPick(SoRayPickAction * action) override;
  void getMatrix(SoGetMatrixAction * action) override;
  void getPrimitiveCount(SoGetPrimitiveCountAction * action) override;
  void audioRender(SoAudioRenderAction * action) override;
  void notify(SoNotList * list) override;

protected:
  virtual ~SoX3DScene();
  SoNode * addToCopyDict(void) const override;
  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  friend class SoX3DBrowserP;
  friend class SoX3DInline;
  friend class SoX3DPointer;
  friend class SoX3DPointer;
  friend class SoX3DSceneBuilder;
  friend class SoX3DSceneP;
  friend class SoX3DSceneWriter;
  friend class SoX3DScript;
  const std::shared_ptr<SoX3DContext> & getContext(void) const;
  void setNamedNode(const std::string & name, const SoX3DNodeRef & node);
  void addScript(SoX3DScript * script, const std::shared_ptr<SoX3DContext> & context);
  void removeScript(SoX3DScript * script);
  void keepNode(SoNode * node);
  void setCreated(void);
  void setExport(const std::string & name, const SoX3DNodeRef & node);
  void addImportRoute(const SoX3DImportRoute & route);
  void connectImports(void);
  int getPickedLayer(const SoPath * path, const int first) const;
  SbBool isActiveLayer(const SoPath * path) const;
  SbLine getEventRay(SoHandleEventAction * action, const int layer);
  const std::map<std::string, SoX3DNodeRef> & getExports(void) const;
  const std::vector<SoX3DImportRoute> & getImportRoutes(void) const;

  SoX3DSceneP * pimpl;
};

#endif // !COIN_SOX3DSCENE_H
