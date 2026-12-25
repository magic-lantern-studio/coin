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
  \class SoX3DGeoLOD SoX3DGeoLOD.h Inventor/X3Dnodes/SoX3DGeoLOD.h
  \brief The SoX3DGeoLOD class is the X3D GeoLOD node.

  \ingroup coin_X3Dnodes

  A part of a terrain, which is replaced by up to four files with more detail when the viewer is near. See
  ISO/IEC 19775-1, 25.3.4, and SoX3DGeoCoordinate for the coordinates.

  The files are read when the viewer comes into the range, and removed when the viewer leaves it. This is not
  done while the scene is rendered, but when Coin is idle after that. The root stays until all of the files have
  been read, and also if one of them does not exist.

  Each file is an SoX3DInline node in \a children, so files which are not local are for the application. See
  SoX3DInline::setFetchURLCallBack().
*/

/*!
  \var SoSFVec3f SoX3DGeoLOD::bboxCenter
  The center of the bounding box. Not used.
*/

/*!
  \var SoSFVec3f SoX3DGeoLOD::bboxSize
  The size of the bounding box. Not used.
*/

/*!
  \var SoSFVec3d SoX3DGeoLOD::center
  The place which the distance to the viewer is measured from.
*/

/*!
  \var SoMFString SoX3DGeoLOD::child1Url
  Where the file with the part in the south-west is.
*/

/*!
  \var SoMFString SoX3DGeoLOD::child2Url
  Where the second file is.
*/

/*!
  \var SoMFString SoX3DGeoLOD::child3Url
  Where the third file is.
*/

/*!
  \var SoMFString SoX3DGeoLOD::child4Url
  Where the fourth file is.
*/

/*!
  \var SoSFNode SoX3DGeoLOD::geoOrigin
  An SoX3DGeoOrigin node, or \c NULL. Deprecated, see SoX3DGeoOrigin.
*/

/*!
  \var SoMFString SoX3DGeoLOD::geoSystem
  The spatial reference frame of the geographic coordinates. See SoX3DGeoCoordinate.
*/

/*!
  \var SoSFInt32 SoX3DGeoLOD::level_changed
  Event with 0 when the root is used, and 1 when the four files are.
*/

/*!
  \var SoSFFloat SoX3DGeoLOD::range
  The distance, in meters.
*/

/*!
  \var SoMFNode SoX3DGeoLOD::rootNode
  The nodes for a viewer which is far away.
*/

/*!
  \var SoMFString SoX3DGeoLOD::rootUrl
  A file with those nodes. It is only used if \a rootNode is empty.
*/

#include <Inventor/X3Dnodes/SoX3DGeoLOD.h>

#include <atomic>
#include <memory>
#include <vector>

#include <Inventor/SbMatrix.h>
#include <Inventor/X3Dnodes/SoX3DInline.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/elements/SoViewingMatrixElement.h>
#include <Inventor/misc/SoState.h>
#include <Inventor/sensors/SoFieldSensor.h>
#include <Inventor/sensors/SoNodeSensor.h>
#include <Inventor/sensors/SoOneShotSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DGeoP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DUrlP.h"

class SoX3DGeoLODP {
public:
  SoX3DGeoLODP(SoX3DGeoLOD * node)
    : isnear(FALSE), master(node), dirty(TRUE), updating(FALSE), sent(-1), sensor(updateCB, this) { }
  ~SoX3DGeoLODP() {
    this->root.clear();
    this->parts.clear();
  }

  // Nothing can be changed while the scene is being rendered.
  void setNear(const SbBool value) {
    if (this->isnear.exchange(value) != value) this->sensor.schedule();
  }
  void attach(SoField * field) {
    this->fieldsensors.push_back(std::unique_ptr<SoFieldSensor>(new SoFieldSensor(changedCB, this)));
    this->fieldsensors.back()->setPriority(0);
    this->fieldsensors.back()->attach(field);
  }
  void changed(void) {
    this->dirty = TRUE;
    this->sensor.schedule();
  }
  void update(void);

  SoX3DUrl::Context context;

private:
  // The nodes for some files.
  class Files {
  public:
    ~Files() { this->clear(); }
    void clear(void) {
      this->sensors.clear();
      for (size_t i = 0; i < this->nodes.size(); i++) this->nodes[i]->unref();
      this->nodes.clear();
    }
    void read(const SoMFString * const * urls, const int num, SoX3DGeoLODP * owner) {
      const SoX3DUrl::ReadScope scope(owner->context);
      for (int i = 0; i < num; i++) {
        if (urls[i]->getNum() == 0) continue;
        SoX3DInline * node = new SoX3DInline;
        node->ref();
        this->nodes.push_back(node);
        node->url = *urls[i];
        node->update();
        // The application can add what is in the file later.
        this->sensors.push_back(std::unique_ptr<SoNodeSensor>(new SoNodeSensor(partCB, owner)));
        this->sensors.back()->attach(node);
      }
    }
    SbBool isReady(void) const {
      for (size_t i = 0; i < this->nodes.size(); i++) if (!this->nodes[i]->getScene()) return FALSE;
      return !this->nodes.empty();
    }
    std::vector<SoX3DInline *> nodes; // these have a reference
  private:
    std::vector<std::unique_ptr<SoNodeSensor> > sensors;
  };

  static void updateCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    static_cast<SoX3DGeoLODP *>(closure)->update();
  }
  static void changedCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    static_cast<SoX3DGeoLODP *>(closure)->changed();
  }
  static void partCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor)) {
    static_cast<SoX3DGeoLODP *>(closure)->sensor.schedule();
  }

  std::atomic<SbBool> isnear;
  SoX3DGeoLOD * master;
  SbBool dirty; // the fields have changed
  SbBool updating;
  int sent;
  Files root, parts;
  SoOneShotSensor sensor;
  std::vector<std::unique_ptr<SoFieldSensor> > fieldsensors;
};

#define PRIVATE(obj) ((obj)->pimpl)
#define PUBLIC(obj) ((obj)->master)

void
SoX3DGeoLODP::update(void)
{
  if (this->updating) return; // a file can have another node which is updated now
  this->updating = TRUE;
  SoX3DGeoLOD * node = PUBLIC(this);
  if (this->dirty) {
    this->dirty = FALSE;
    this->root.clear();
    this->parts.clear();
    const SoMFString * const urls[] = { &node->rootUrl };
    if (node->rootNode.getNum() == 0) this->root.read(urls, 1, this);
  }
  const SbBool wanted = this->isnear;
  if (!wanted) this->parts.clear();
  else if (this->parts.nodes.empty()) {
    const SoMFString * const urls[] = { &node->child1Url, &node->child2Url, &node->child3Url, &node->child4Url };
    this->parts.read(urls, 4, this);
  }
  const int level = wanted && this->parts.isReady() ? 1 : 0;

  std::vector<SoNode *> nodes;
  const std::vector<SoX3DInline *> & files = level ? this->parts.nodes : this->root.nodes;
  nodes.assign(files.begin(), files.end());
  if (!level && this->root.nodes.empty()) {
    for (int i = 0; i < node->rootNode.getNum(); i++) if (node->rootNode[i]) nodes.push_back(node->rootNode[i]);
  }
  SbBool same = node->children.getNum() == int(nodes.size());
  for (size_t i = 0; i < nodes.size() && same; i++) same = node->children[int(i)] == nodes[i];
  if (!same || level != this->sent) {
    const SbBool first = this->sent < 0;
    this->sent = level;
    const SoX3DEvents::Scope scope(SbTime::getTimeOfDay());
    if (!same) {
      node->children.setNum(int(nodes.size()));
      if (!nodes.empty()) node->children.setValues(0, int(nodes.size()), const_cast<const SoNode **>(&nodes[0]));
    }
    if (!first || level) node->level_changed = level;
  }
  this->updating = FALSE;
}

SO_NODE_SOURCE(SoX3DGeoLOD);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGeoLOD::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DGeoLOD);
}

/*!
  Constructor.
*/
SoX3DGeoLOD::SoX3DGeoLOD(void)
{
  PRIVATE(this) = new SoX3DGeoLODP(this);
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGeoLOD);
  SO_X3D_ADD_FIELDS_GeoLOD();
  if (const SoX3DUrl::Context * context = SoX3DUrl::getContext()) PRIVATE(this)->context = *context;
  SoField * const fields[] = { &this->rootNode, &this->rootUrl, &this->child1Url, &this->child2Url, &this->child3Url, &this->child4Url };
  for (SoField * field : fields) PRIVATE(this)->attach(field);
}

/*!
  Destructor.
*/
SoX3DGeoLOD::~SoX3DGeoLOD()
{
  delete PRIVATE(this);
}

/*!
  Changes the children to those for the distance of the viewer when it was last rendered, and reads the files for that. This is also done
  when Coin is idle, and when the SoX3DScene it is in is rendered the first time.
*/
void
SoX3DGeoLOD::update(void)
{
  PRIVATE(this)->update();
}

void
SoX3DGeoLOD::chooseLevel(SoGLRenderAction * action)
{
  SoState * state = action->getState();
  SbVec3d point;
  SoX3DGeo::getModelMatrix(state).multVecMatrix(SoX3DGeo(this->geoSystem, this->geoOrigin).toLocal(this->center.getValue()), point);
  SbVec3f eye;
  SoViewingMatrixElement::get(state).multVecMatrix(SbVec3f(point), eye);
  PRIVATE(this)->setNear(eye.length() <= this->range.getValue());
}

// Doc in parent
void
SoX3DGeoLOD::GLRenderBelowPath(SoGLRenderAction * action)
{
  this->chooseLevel(action);
  inherited::GLRenderBelowPath(action);
}

// Doc in parent
void
SoX3DGeoLOD::GLRenderInPath(SoGLRenderAction * action)
{
  if (action->getCurPathCode() == SoAction::IN_PATH) this->chooseLevel(action);
  inherited::GLRenderInPath(action);
}

// Doc in parent
SbBool
SoX3DGeoLOD::readInstance(SoInput * in, unsigned short flags)
{
  PRIVATE(this)->context.directories = SoX3DUrl::getInputDirectories();
  return inherited::readInstance(in, flags);
}

// Doc in parent
void
SoX3DGeoLOD::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  // The copy reads the files again.
  this->children.setNum(0);
  PRIVATE(this)->context = PRIVATE(static_cast<const SoX3DGeoLOD *>(from))->context;
  PRIVATE(this)->changed();
}

#undef PRIVATE

#endif // HAVE_X3D
