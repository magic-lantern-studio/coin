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

#ifndef COIN_SOX3DSCENE_H
#define COIN_SOX3DSCENE_H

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
