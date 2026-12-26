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

/*!
  \class SoX3DBrowser SoX3DBrowser.h Inventor/X3Dnodes/SoX3DBrowser.h
  \brief The SoX3DBrowser class shows X3D scenes, and is the Browser object of scripts.

  \ingroup coin_x3d

  An application which shows a scene that has scripts should have one of these for
  each window, and use getSceneGraph() as the scene graph of its viewer. This does not
  change when a script replaces the scene:

  \code
  SoX3DBrowser * browser = new SoX3DBrowser;
  SoMFString url;
  url.setValue("scene.x3dv");
  browser->loadURL(url, SoMFString());
  viewer->setSceneGraph(browser->getSceneGraph());
  \endcode

  Without this, scripts still work, but can not replace the scene. See ISO/IEC
  19775-2, 6.3, for the services.

  \since Coin 4.1
*/


#ifdef HAVE_CONFIG_H
#include <config.h>
#endif // HAVE_CONFIG_H

#ifdef HAVE_X3D

#include <Inventor/X3Dnodes/SoX3DBrowser.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include <Inventor/SbMatrix.h>
#include <Inventor/SbTime.h>
#include <Inventor/SbViewportRegion.h>
#include <Inventor/SoDB.h>
#include <Inventor/SoInput.h>
#include <Inventor/X3Dnodes/SoX3DDB.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/X3Dnodes/SoX3DScriptEngine.h>
#include <Inventor/X3Dnodes/SoX3DTypeInfo.h>
#include <Inventor/X3Dnodes/SoX3DViewpointGroup.h>
#include <Inventor/X3Dnodes/SoX3DViewpointNode.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/actions/SoSearchAction.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/nodes/SoCallback.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/sensors/SoOneShotSensor.h>

#include "coindefs.h"
#include "tidbitsp.h"
#include "x3d/SoX3DContextP.h"
#include "x3d/SoX3DLayersP.h"
#include "x3d/SoX3DUpdatesP.h"
#include "x3d/SoX3DUrlP.h"

class SoX3DBrowserP {
public:
  SoX3DBrowserP(SoX3DBrowser * browser)
    : master(browser), root(new SoSeparator), scene(NULL), next(NULL), haspending(FALSE), sensor(replaceCB, this),
      print(NULL), printclosure(NULL), load(NULL), loadclosure(NULL), numframes(0), framerate(0.0f), speed(0.0f) { }

  static void setCreated(SoX3DScene * scene) { scene->setCreated(); }
  void setScene(SoX3DScene * newscene);
  void send(const SoX3DBrowser::Event event);
  std::vector<SoX3DViewpointNode *> getViewpoints(void) const;
  SbBool isListed(SoFullPath * path) const;
  void moveViewpoint(const int offset);
  void bind(SoX3DViewpointNode * node);
  static void replaceCB(void * closure, SoSensor * sensor);
  static void frameCB(void * closure, SoAction * action);

  SoX3DBrowser * master;
  SoSeparator * root;
  SoX3DScene * scene;
  SoX3DScene * next;     // which replaces it
  SbBool haspending;
  std::string viewpoint; // to use in that
  SoOneShotSensor sensor;
  SbString description;
  typedef std::pair<SoX3DBrowser::EventCB *, void *> Listener;
  std::vector<Listener> listeners;
  SoX3DBrowser::PrintCB * print;
  void * printclosure;
  SoX3DBrowser::LoadURLCB * load;
  void * loadclosure;
  std::vector<std::unique_ptr<SoX3DUpdates> > updates;
  SbTime starttime;
  SbVec3d startposition;
  int numframes; // since then
  float framerate, speed;
};

#define PRIVATE(obj) ((obj)->pimpl)
#define PUBLIC(obj) ((obj)->master)

static std::vector<SoX3DBrowser *> * browsers = NULL;
// These are called for all of them.
static std::vector<SoX3DBrowserP::Listener> * globallisteners = NULL;

static void
cleanup(void)
{
  delete browsers;
  browsers = NULL;
  delete globallisteners;
  globallisteners = NULL;
}

void
SoX3DBrowserP::setScene(SoX3DScene * newscene)
{
  if (newscene) newscene->ref();
  if (this->scene) {
    this->send(SoX3DBrowser::SHUTDOWN);
    this->root->removeChild(this->scene);
    this->scene->unref();
  }
  this->scene = newscene;
  this->numframes = 0;
  if (!newscene) return;
  this->root->addChild(newscene);
  this->send(SoX3DBrowser::INITIALIZED);
}

void
SoX3DBrowserP::send(const SoX3DBrowser::Event event)
{
  const std::vector<Listener> current = this->listeners;
  for (size_t i = 0; i < current.size(); i++) current[i].first(PUBLIC(this), event, current[i].second);
  if (!globallisteners) return;
  const std::vector<Listener> global = *globallisteners;
  for (size_t i = 0; i < global.size(); i++) {
    // The one before can have removed it.
    if (std::find(globallisteners->begin(), globallisteners->end(), global[i]) == globallisteners->end()) continue;
    global[i].first(PUBLIC(this), event, global[i].second);
  }
}

void
SoX3DBrowserP::replaceCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DBrowserP * thisp = static_cast<SoX3DBrowserP *>(closure);
  SoX3DScene * scene = thisp->next;
  const std::string viewpoint = thisp->viewpoint;
  thisp->next = NULL;
  thisp->haspending = FALSE;
  thisp->viewpoint.clear();
  thisp->setScene(scene);
  if (scene) scene->unref();
  if (!viewpoint.empty()) (void) PUBLIC(thisp)->changeViewpoint(viewpoint.c_str());
}

// Measures the frame rate and the speed.
void
SoX3DBrowserP::frameCB(void * closure, SoAction * action)
{
  SoX3DBrowserP * thisp = static_cast<SoX3DBrowserP *>(closure);
  if (!action->isOfType(SoGLRenderAction::getClassTypeId()) || !thisp->scene) return;
  if (SoX3DLayers::get().scene) return; // a layer is drawn, which is a part of the frame
  const SbTime now = SbTime::getTimeOfDay();
  // The origin can move.
  const SbVec3f & camera = thisp->scene->getCamera()->position.getValue();
  const SbVec3d position = thisp->scene->getGeoOrigin() + SbVec3d(camera[0], camera[1], camera[2]);
  if (thisp->numframes++ > 0) {
    const double seconds = (now - thisp->starttime).getValue();
    if (seconds < 0.25) return;
    thisp->framerate = float((thisp->numframes - 1) / seconds);
    thisp->speed = float((position - thisp->startposition).length() / seconds);
    thisp->numframes = 1;
  }
  thisp->starttime = now;
  thisp->startposition = position;
}

// Whether the groups which a viewpoint is in are displayed, and can be used from here. It must be in
// the active layer.
SbBool
SoX3DBrowserP::isListed(SoFullPath * path) const
{
  if (!this->scene->isActiveLayer(path)) return FALSE;
  for (int i = 0; i < path->getLength(); i++) {
    if (!path->getNode(i)->isOfType(SoX3DViewpointGroup::getClassTypeId())) continue;
    const SoX3DViewpointGroup * group = static_cast<SoX3DViewpointGroup *>(path->getNode(i));
    if (!group->displayed.getValue()) return FALSE;
    SoPath * part = path->copy(0, i + 1);
    part->ref();
    SoGetMatrixAction action(SbViewportRegion(100, 100));
    action.apply(part);
    part->unref();
    SbVec3f position;
    if (action.getMatrix().det4() == 0.0f) return FALSE;
    action.getMatrix().inverse().multVecMatrix(this->scene->getCamera()->position.getValue(), position);
    if (!group->isUsable(position)) return FALSE;
  }
  return TRUE;
}

std::vector<SoX3DViewpointNode *>
SoX3DBrowserP::getViewpoints(void) const
{
  std::vector<SoX3DViewpointNode *> result;
  if (!this->scene) return result;
  SoSearchAction action;
  action.setType(SoX3DViewpointNode::getClassTypeId());
  action.setInterest(SoSearchAction::ALL);
  action.apply(this->scene);
  const SoPathList & paths = action.getPaths();
  for (int i = 0; i < paths.getLength(); i++) {
    SoFullPath * path = static_cast<SoFullPath *>(paths[i]);
    if (this->isListed(path)) result.push_back(static_cast<SoX3DViewpointNode *>(path->getTail()));
  }
  return result;
}

// Binds the viewpoint which is after or before the current one.
void
SoX3DBrowserP::moveViewpoint(const int offset)
{
  const std::vector<SoX3DViewpointNode *> viewpoints = this->getViewpoints();
  if (viewpoints.empty()) return;
  const int num = int(viewpoints.size());
  const SoX3DViewpointNode * bound = this->scene->getBoundViewpoint();
  int index = offset > 0 ? -1 : num;
  for (int i = 0; i < num; i++) {
    if (viewpoints[i] == bound) index = i;
  }
  this->bind(viewpoints[(index + offset + num) % num]);
}

void
SoX3DBrowserP::bind(SoX3DViewpointNode * node)
{
  // A new scene has to find its viewpoints before one can be bound.
  (void) this->scene->getBoundViewpoint();
  node->set_bind.setValue(TRUE);
}

/*!
  Constructor. There is no scene yet.
*/
SoX3DBrowser::SoX3DBrowser(void)
{
  PRIVATE(this) = new SoX3DBrowserP(this);
  PRIVATE(this)->root->ref();
  SoCallback * callback = new SoCallback;
  callback->setCallback(SoX3DBrowserP::frameCB, PRIVATE(this));
  PRIVATE(this)->root->addChild(callback);
  if (!browsers) {
    browsers = new std::vector<SoX3DBrowser *>;
    coin_atexit(static_cast<coin_atexit_f *>(cleanup), CC_ATEXIT_NORMAL);
  }
  browsers->push_back(this);
}

/*!
  Destructor. The scene is destroyed if there are no other references to it.
*/
SoX3DBrowser::~SoX3DBrowser()
{
  PRIVATE(this)->updates.clear();
  PRIVATE(this)->setScene(NULL);
  if (PRIVATE(this)->next) PRIVATE(this)->next->unref();
  for (size_t i = browsers ? browsers->size() : 0; i > 0; i--) {
    if ((*browsers)[i - 1] == this) browsers->erase(browsers->begin() + (i - 1));
  }
  // The viewer can still have the scene graph.
  static_cast<SoCallback *>(PRIVATE(this)->root->getChild(0))->setCallback(NULL);
  PRIVATE(this)->root->unref();
  delete PRIVATE(this);
}

/*!
  Returns the object which shows a \a scene, also if that is in an SoX3DInline, or
  \c NULL if there is none.
*/
SoX3DBrowser *
SoX3DBrowser::find(SoX3DScene * scene)
{
  if (!browsers || !scene) return NULL;
  SoX3DBrowser * result = NULL;
  (void) SoX3DContext::findAbove(scene, [&](const SoBase * node) -> SbBool {
    for (size_t i = 0; i < browsers->size() && !result; i++) {
      const SoX3DBrowserP * browser = PRIVATE((*browsers)[i]);
      if (browser->root == node || browser->scene == node || browser->next == node) result = (*browsers)[i];
    }
    return result != NULL;
  });
  return result;
}

/*!
  Returns the node which has the scene as a child. It is the same for all scenes.
*/
SoSeparator *
SoX3DBrowser::getSceneGraph(void) const
{
  return PRIVATE(this)->root;
}

/*!
  Returns the scene, or \c NULL if there is none.
*/
SoX3DScene *
SoX3DBrowser::getCurrentScene(void) const
{
  return PRIVATE(this)->scene;
}

/*!
  Shows another \a scene, which can be \c NULL. If a script does this, it is done later
  by a sensor, since the script is a part of the old scene.
*/
void
SoX3DBrowser::replaceWorld(SoX3DScene * scene)
{
  if (scene) scene->ref();
  if (PRIVATE(this)->next) PRIVATE(this)->next->unref();
  PRIVATE(this)->next = scene;
  PRIVATE(this)->haspending = TRUE;
  PRIVATE(this)->viewpoint.clear();
  if (SoX3DUpdates::isActive()) PRIVATE(this)->sensor.schedule();
  else {
    if (PRIVATE(this)->sensor.isScheduled()) PRIVATE(this)->sensor.unschedule();
    SoX3DBrowserP::replaceCB(PRIVATE(this), NULL);
  }
}

/*!
  Shows the scene from the first \a url which can be read. This can end with "#" and
  the name of a viewpoint. If there is only that, the scene is not changed.

  The \a parameter list is only for the function from setLoadURLCallBack(). File names
  are for the directory of the file in the \a context.
*/
SbBool
SoX3DBrowser::loadURL(const SoMFString & url, const SoMFString & parameter, const SoX3DExecutionContext & context)
{
  if (url.getNum() == 0) return FALSE;
  if (PRIVATE(this)->load && PRIVATE(this)->load(this, url, parameter, PRIVATE(this)->loadclosure)) return TRUE;
  for (int i = 0; i < url.getNum(); i++) {
    const std::string text = url[i].getString();
    const size_t end = text.find('#');
    const std::string viewpoint = end == std::string::npos ? "" : text.substr(end + 1);
    if (end == 0) return this->changeViewpoint(viewpoint.c_str());
    SoMFString single;
    single.setValue(url[i]);
    SoX3DScene * scene = this->createX3DFromURL(single, context);
    if (!scene) continue;
    scene->ref();
    this->replaceWorld(scene);
    if (PRIVATE(this)->haspending) PRIVATE(this)->viewpoint = viewpoint;
    else if (!viewpoint.empty()) (void) this->changeViewpoint(viewpoint.c_str());
    scene->unref();
    return TRUE;
  }
  return FALSE;
}

/*!
  Returns a new scene without nodes. It has no references.
*/
SoX3DScene *
SoX3DBrowser::createScene(const char * profile)
{
  SoX3DScene * scene = new SoX3DScene;
  scene->setProfile(profile);
  return scene;
}

/*!
  Returns a new scene from \a text, which is in the Classic VRML or XML encoding, or
  \c NULL if it has errors. The first line of the Classic VRML encoding can be missing,
  and also the profile.
*/
SoX3DScene *
SoX3DBrowser::createX3DFromString(const SbString & text)
{
  std::string data = text.getString();
  const size_t start = data.find_first_not_of(" \t\r\n");
  data.erase(0, start == std::string::npos ? data.length() : start);
  if (data.compare(0, 1, "<") != 0 && data.compare(0, 4, "#X3D") != 0) {
    // There can be comments before the profile.
    size_t pos = 0;
    while (pos < data.length() && data[pos] == '#') pos = data.find_first_not_of(" \t\r\n", data.find('\n', pos));
    const SbBool hasprofile = pos < data.length() && data.compare(pos, 7, "PROFILE") == 0;
    data = std::string("#X3D V3.3 utf8\n") + (hasprofile ? "" : "PROFILE Immersive\n") + data;
  }
  SoInput in;
  in.setBuffer(data.data(), data.length());
  return createX3DFromStream(&in);
}

/*!
  Returns a new scene from a file or buffer, or \c NULL if it has errors.
*/
SoX3DScene *
SoX3DBrowser::createX3DFromStream(SoInput * in)
{
  SoX3DScene * scene = SoX3DDB::isX3DFile(in) ? SoX3DDB::readAll(in) : NULL;
  if (scene) SoX3DBrowserP::setCreated(scene);
  return scene;
}

/*!
  Returns a new scene from the first \a url which can be read. If there is none, this
  returns \c NULL, and listeners get \c URL_ERROR.
*/
SoX3DScene *
SoX3DBrowser::createX3DFromURL(const SoMFString & url, const SoX3DExecutionContext & context)
{
  SoX3DUrl::Directories directories;
  if (context.getScene()) directories = context.pimpl->getTop()->readcontext.directories;
  for (int i = 0; i < url.getNum(); i++) {
    const std::string text = url[i].getString();
    const SbString file = SoX3DUrl::findFile(text.substr(0, text.find('#')).c_str(), directories);
    SoInput in;
    if (file.getLength() == 0 || !in.openFile(file.getString(), TRUE)) continue;
    if (SoX3DScene * scene = createX3DFromStream(&in)) return scene;
  }
  if (url.getNum() > 0) SoDebugError::postWarning("SoX3DBrowser", "Could not read the file \"%s\".", url[0].getString());
  PRIVATE(this)->send(URL_ERROR);
  return NULL;
}

/*!
  Returns the name of this software.
*/
SbString
SoX3DBrowser::getName(void)
{
  return "Coin";
}

/*!
  Returns the version of this software.
*/
SbString
SoX3DBrowser::getVersion(void)
{
  return COIN_VERSION;
}

/*!
  Returns whether scenes with this \a profile can be shown completely. This includes
  Immersive only if there is an SoX3DScriptEngine for ECMAScript, and Full only if Coin
  was also compiled with \c HAVE_X3D_PHYSICS and \c HAVE_X3D_DIS.
*/
SbBool
SoX3DBrowser::isProfileSupported(const char * profile)
{
  if (strcmp(profile, "Immersive") == 0) return SoX3DScriptEngine::isSupported("ecmascript:");
  if (strcmp(profile, "Full") == 0) {
    return SoX3DScriptEngine::isSupported("ecmascript:") && SoX3DBrowser::getComponentLevel("RigidBodyPhysics") > 0 &&
      SoX3DBrowser::getComponentLevel("DIS") > 0;
  }
  const char * const others[] = { "Core", "Interchange", "CADInterchange", "MedicalInterchange", "Interactive", "MPEG4Interactive" };
  for (size_t i = 0; i < sizeof(others) / sizeof(others[0]); i++) {
    if (strcmp(profile, others[i]) == 0) return TRUE;
  }
  return FALSE;
}

/*!
  Returns the highest level for which all nodes of a \a component are supported, and 0
  if there is none. This is also 0 if Coin was compiled without what the component needs.
  Its nodes can still be read, drawn and written then.
*/
int
SoX3DBrowser::getComponentLevel(const char * component)
{
  if (strcmp(component, "Core") == 0) return 2;
  if (strcmp(component, "Scripting") == 0) return SoX3DScriptEngine::isSupported("ecmascript:") ? 1 : 0;
#ifndef HAVE_X3D_PHYSICS
  if (strcmp(component, "RigidBodyPhysics") == 0) return 0;
#endif // !HAVE_X3D_PHYSICS
#ifndef HAVE_X3D_DIS
  if (strcmp(component, "DIS") == 0) return 0;
#endif // !HAVE_X3D_DIS
  int highest = 0, missing = 1000;
  for (int i = 0; i < SoX3DTypeInfo::getNumNodes(); i++) {
    const SoX3DTypeInfo::NodeInfo * info = SoX3DTypeInfo::getNode(i);
    if (strcmp(info->component, component) != 0) continue;
    if (info->level > highest) highest = info->level;
    const SoType type = SoType::fromName(SbName((SbString("SoX3D") + info->name).getString()));
    if ((type.isBad() || !type.canCreateInstance()) && info->level < missing) missing = info->level;
  }
  return missing <= highest ? missing - 1 : highest;
}

/*!
  Returns how fast the viewer moves, in meters per second.
*/
float
SoX3DBrowser::getCurrentSpeed(void) const
{
  return PRIVATE(this)->speed;
}

/*!
  Returns how many frames are rendered per second.
*/
float
SoX3DBrowser::getCurrentFrameRate(void) const
{
  return PRIVATE(this)->framerate;
}

/*!
  Sets a text which the application can show, for example as the title of its window.
*/
void
SoX3DBrowser::setDescription(const SbString & description)
{
  PRIVATE(this)->description = description;
}

/*!
  Returns the text from setDescription().
*/
const SbString &
SoX3DBrowser::getDescription(void) const
{
  return PRIVATE(this)->description;
}

/*!
  Binds the viewpoint after the current one, or the first after the last.
*/
void
SoX3DBrowser::nextViewpoint(void)
{
  PRIVATE(this)->moveViewpoint(1);
}

/*!
  Binds the viewpoint before the current one, or the last before the first.
*/
void
SoX3DBrowser::previousViewpoint(void)
{
  PRIVATE(this)->moveViewpoint(-1);
}

/*!
  Binds the first viewpoint.
*/
void
SoX3DBrowser::firstViewpoint(void)
{
  const std::vector<SoX3DViewpointNode *> viewpoints = PRIVATE(this)->getViewpoints();
  if (!viewpoints.empty()) PRIVATE(this)->bind(viewpoints.front());
}

/*!
  Binds the last viewpoint.
*/
void
SoX3DBrowser::lastViewpoint(void)
{
  const std::vector<SoX3DViewpointNode *> viewpoints = PRIVATE(this)->getViewpoints();
  if (!viewpoints.empty()) PRIVATE(this)->bind(viewpoints.back());
}

/*!
  Binds the viewpoint with a \a name from DEF. Returns \c FALSE if there is none.
*/
SbBool
SoX3DBrowser::changeViewpoint(const char * name)
{
  SoNode * node = PRIVATE(this)->scene ? PRIVATE(this)->scene->getNamedNode(name) : NULL;
  if (!node || !node->isOfType(SoX3DViewpointNode::getClassTypeId())) return FALSE;
  PRIVATE(this)->bind(static_cast<SoX3DViewpointNode *>(node));
  return TRUE;
}

/*!
  Collects what is set with SoX3DFieldRef, until endUpdate() is called. All of it is sent
  with the same time then.
*/
void
SoX3DBrowser::beginUpdate(void)
{
  PRIVATE(this)->updates.push_back(std::unique_ptr<SoX3DUpdates>(new SoX3DUpdates));
}

/*!
  Sends what has been set since beginUpdate().
*/
void
SoX3DBrowser::endUpdate(void)
{
  if (PRIVATE(this)->updates.empty()) return;
  const std::unique_ptr<SoX3DUpdates> last = std::move(PRIVATE(this)->updates.back());
  PRIVATE(this)->updates.pop_back();
}

/*!
  Sets a function which is called when the scene has been replaced, before that, and
  when a file can not be read.
*/
void
SoX3DBrowser::addBrowserListener(EventCB * callback, void * closure)
{
  PRIVATE(this)->listeners.push_back(std::make_pair(callback, closure));
}

/*!
  Removes a function from addBrowserListener().
*/
void
SoX3DBrowser::removeBrowserListener(EventCB * callback, void * closure)
{
  std::vector<SoX3DBrowserP::Listener> & listeners = PRIVATE(this)->listeners;
  for (size_t i = listeners.size(); i > 0; i--) {
    if (listeners[i - 1].first == callback && listeners[i - 1].second == closure) {
      listeners.erase(listeners.begin() + (i - 1));
    }
  }
}

void
SoX3DBrowser::addGlobalListener(EventCB * callback, void * closure)
{
  if (!globallisteners) globallisteners = new std::vector<SoX3DBrowserP::Listener>;
  globallisteners->push_back(std::make_pair(callback, closure));
}

void
SoX3DBrowser::removeGlobalListener(EventCB * callback, void * closure)
{
  if (!globallisteners) return;
  const std::vector<SoX3DBrowserP::Listener>::iterator it =
    std::find(globallisteners->begin(), globallisteners->end(), std::make_pair(callback, closure));
  if (it != globallisteners->end()) globallisteners->erase(it);
}

/*!
  Sets the function which gets the text from the print functions of scripts. Without
  one, it is written to the standard output.
*/
void
SoX3DBrowser::setPrintCallBack(PrintCB * callback, void * closure)
{
  PRIVATE(this)->print = callback;
  PRIVATE(this)->printclosure = closure;
}

/*!
  Prints a \a text for the user.
*/
void
SoX3DBrowser::print(const SbString & text)
{
  if (PRIVATE(this)->print) PRIVATE(this)->print(text, PRIVATE(this)->printclosure);
  else {
    (void) fputs(text.getString(), stdout);
    (void) fflush(stdout);
  }
}

/*!
  Sets a function which is called first by loadURL(), for example to show other files
  than X3D scenes, or in another window. It returns whether it has done this.
*/
void
SoX3DBrowser::setLoadURLCallBack(LoadURLCB * callback, void * closure)
{
  PRIVATE(this)->load = callback;
  PRIVATE(this)->loadclosure = closure;
}

#undef PRIVATE
#undef PUBLIC

#endif // HAVE_X3D
