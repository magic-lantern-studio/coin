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

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif // HAVE_CONFIG_H

#ifdef HAVE_X3D

/*!
  \class SoX3DInline SoX3DInline.h Inventor/X3Dnodes/SoX3DInline.h
  \brief The SoX3DInline class is the X3D Inline node.

  \ingroup coin_X3Dnodes

  A group with the root nodes of another file. See ISO/IEC 19775-1, 9.4.2.

  It can be X3D, or something else which SoDB can read. When a scene is read from a
  file, the files for these nodes are read too, with the same limits. Files which are
  not local are for the application, see setFetchURLCallBack().

  The standard has an error if the file uses other components than the one it is
  used by. That is not checked, as many files do not follow it.
*/

/*!
  \var SoSFNode SoX3DInline::metadata
  Information about the node.
*/

/*!
  \var SoSFVec3f SoX3DInline::bboxCenter
  The center of the bounding box. Not used.
*/

/*!
  \var SoSFVec3f SoX3DInline::bboxSize
  The size of the bounding box. Not used.
*/

/*!
  \var SoSFBool SoX3DInline::load
  Whether the file should be read. If this is set to \c FALSE, the nodes are
  removed. Default value is \c TRUE.
*/

/*!
  \var SoMFString SoX3DInline::url
  Where the file is, with the preferred one first.
*/

#include <Inventor/X3Dnodes/SoX3DInline.h>

#include <algorithm>
#include <string>
#include <vector>

#include <Inventor/SoDB.h>
#include <Inventor/SoInput.h>
#include <Inventor/X3Dnodes/SoX3DDB.h>
#include <Inventor/X3Dnodes/SoX3DScene.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/lists/SoNodeList.h>
#include <Inventor/sensors/SoFieldSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DUrlP.h"

// For files which use each other, so that small files can not become a scene
// which is too large.
static const size_t MAXNESTED = 50;
static const int MAXFILES = 10000;

class SoX3DInlineP {
public:
  SoX3DInlineP(SoX3DInline * node)
    : fetching(FALSE), scene(NULL), loadsensor(changedCB, node), urlsensor(changedCB, node) { }

  static void changedCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    static_cast<SoX3DInline *>(closure)->update();
  }

  SoX3DUrl::Context context;
  SoMFString urls; // which were used the last time
  SbBool fetching; // the application has been asked for the file
  SoX3DScene * scene;
  std::vector<SoX3DScene *> importers;
  SoFieldSensor loadsensor;
  SoFieldSensor urlsensor;
};

#define PRIVATE(obj) ((obj)->pimpl)

static SoX3DInline::FetchURLCB * fetch_callback = NULL;
static void * fetch_closure = NULL;

SO_NODE_SOURCE(SoX3DInline);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DInline::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DInline);
}

/*!
  Constructor.
*/
SoX3DInline::SoX3DInline(void)
{
  PRIVATE(this) = new SoX3DInlineP(this);
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DInline);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_Inline();
  if (const SoX3DUrl::Context * context = SoX3DUrl::getContext()) PRIVATE(this)->context = *context;
  PRIVATE(this)->loadsensor.attach(&this->load);
  PRIVATE(this)->urlsensor.attach(&this->url);
}

/*!
  Destructor.
*/
SoX3DInline::~SoX3DInline()
{
  if (PRIVATE(this)->scene) PRIVATE(this)->scene->unref();
  delete PRIVATE(this);
}

/*!
  Reads the file, or removes the nodes, if the fields have changed. This is also
  done when Coin is idle, and when the SoX3DScene it is in is rendered.
*/
void
SoX3DInline::update(void)
{
  if (!this->load.getValue() || this->url.getNum() == 0) {
    PRIVATE(this)->urls.setNum(0);
    if (PRIVATE(this)->scene) this->setScene(NULL);
    return;
  }
  if (PRIVATE(this)->urls == this->url) return;
  PRIVATE(this)->urls = this->url;
  this->setScene(NULL);

  const SoX3DUrl::Context & context = PRIVATE(this)->context;
  for (int i = 0; i < this->url.getNum(); i++) {
    const std::string url = this->url[i].getString();
    const std::string file =
      SoX3DUrl::findFile(url.substr(0, url.find('#')).c_str(), context.directories).getString();
    if (file.empty()) continue;
    if (std::find(context.files.begin(), context.files.end(), file) != context.files.end() ||
        context.files.size() >= MAXNESTED) {
      SoDebugError::postWarning("SoX3DInline", "The file \"%s\" is not read, as it is inside itself.", file.c_str());
      return;
    }
    if (context.numfiles && ++*context.numfiles > MAXFILES) {
      if (*context.numfiles == MAXFILES + 1) {
        SoDebugError::postWarning("SoX3DInline", "There are more than %d files, and the rest are not read.", MAXFILES);
      }
      return;
    }
    SoInput in;
    if (!in.openFile(file.c_str())) continue;
    const SoX3DUrl::ReadScope scope(context);
    SoX3DScene * scene = NULL;
    if (SoX3DDB::isX3DFile(&in)) scene = SoX3DDB::readAll(&in);
    else if (SoSeparator * other = SoDB::readAll(&in)) {
      scene = new SoX3DScene;
      scene->addChild(other);
    }
    if (!scene) continue;
    this->setScene(scene);
    return;
  }
  if (fetch_callback) {
    PRIVATE(this)->fetching = TRUE;
    fetch_callback(this->url[0], fetch_closure, this);
  }
  else SoDebugError::postWarning("SoX3DInline", "Could not read the file \"%s\".", this->url[0].getString());
}

/*!
  Returns what was read, or \c NULL. It has the names, but not the nodes, as those
  are children of this node.
*/
SoX3DScene *
SoX3DInline::getScene(void) const
{
  return PRIVATE(this)->scene;
}

/*!
  Moves the nodes of \a scene to this node, instead of those which are here. This
  is for applications which get the files in another way.
*/
void
SoX3DInline::setScene(SoX3DScene * scene)
{
  PRIVATE(this)->fetching = FALSE;
  if (scene == PRIVATE(this)->scene) return;
  if (scene) scene->ref();
  SoX3DScene * old = PRIVATE(this)->scene;
  PRIVATE(this)->scene = scene;
  this->removeAllChildren();
  if (old) old->unref();
  if (!scene) return;

  SoNodeList nodes;
  for (int i = 0; i < scene->getNumChildren(); i++) nodes.append(scene->getChild(i));
  scene->removeAllChildren(); // one scene has everything, also what is bound
  for (int i = 0; i < nodes.getLength(); i++) this->addChild(nodes[i]);
  const std::vector<SoX3DScene *> importers = PRIVATE(this)->importers;
  for (size_t i = 0; i < importers.size(); i++) importers[i]->connectImports();
}

/*!
  Sets a function which is called when no file is found. It gets the first URL, and
  can call setScene(), also later.
*/
void
SoX3DInline::setFetchURLCallBack(FetchURLCB * callback, void * closure)
{
  fetch_callback = callback;
  fetch_closure = closure;
}

// Whether setScene() is expected to be called.
SbBool
SoX3DInline::isFetching(void) const
{
  return PRIVATE(this)->fetching;
}

// The scene has routes to nodes in this one, and removes itself again before it is
// destroyed.
void
SoX3DInline::addImporter(SoX3DScene * scene)
{
  std::vector<SoX3DScene *> & importers = PRIVATE(this)->importers;
  if (std::find(importers.begin(), importers.end(), scene) == importers.end()) importers.push_back(scene);
}

void
SoX3DInline::removeImporter(SoX3DScene * scene)
{
  std::vector<SoX3DScene *> & importers = PRIVATE(this)->importers;
  importers.erase(std::remove(importers.begin(), importers.end(), scene), importers.end());
}

// The children are not written, as they are in the other file.

// Doc in parent
void
SoX3DInline::write(SoWriteAction * action)
{
  SoNode::write(action);
}

// Doc in parent
void
SoX3DInline::addWriteReference(SoOutput * out, SbBool isfromfield)
{
  SoNode::addWriteReference(out, isfromfield);
}

// Doc in parent
SbBool
SoX3DInline::readInstance(SoInput * in, unsigned short flags)
{
  PRIVATE(this)->context.directories = SoX3DUrl::getInputDirectories();
  return SoNode::readInstance(in, flags);
}

// Doc in parent
// The children are not copied, as copyContents() makes the file be read again.
SoNode *
SoX3DInline::addToCopyDict(void) const
{
  SoFieldContainer * copy = SoFieldContainer::checkCopy(this);
  if (!copy) {
    copy = static_cast<SoFieldContainer *>(this->getTypeId().createInstance());
    SoFieldContainer::addCopy(this, copy);
  }
  return static_cast<SoNode *>(copy);
}

void
SoX3DInline::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  // The file is read again, so that the copy has its own nodes.
  SoNode::copyContents(from, copyconnections);
  PRIVATE(this)->context = PRIVATE(static_cast<const SoX3DInline *>(from))->context;
}

#undef PRIVATE

#endif // HAVE_X3D
