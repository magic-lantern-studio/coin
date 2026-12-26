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
  \class SoX3DParticleSystem SoX3DParticleSystem.h Inventor/X3Dnodes/SoX3DParticleSystem.h
  \brief The SoX3DParticleSystem class is the X3D ParticleSystem node.

  \ingroup coin_X3Dnodes

  Many small objects which are created by an \a emitter, and move for some time. See ISO/IEC 19775-1, 40.4.5.

  The particles are in the coordinate system of this node, so they move with it. They are drawn from the back to the front, so that
  transparent ones look right. A system starts when the time of the "realTime" global field changes for the first time after there
  is an \a emitter. Copies start again.

  The \a emitter creates new ones all the time, so that there are \a maxParticles of them after \a particleLifetime. Only an
  SoX3DExplosionEmitter creates all of them at the start. It can be started again by setting \a enabled to \c TRUE when \a isActive
  has become \c FALSE.

  Each particle has the whole texture unless there is a \a texCoordRamp. Those with the type "LINE" only have a texture with it.
*/

/*!
  \var SoMFFloat SoX3DParticleSystem::colorKey
  The age of a particle in seconds for each color in \a colorRamp.
*/

/*!
  \var SoSFNode SoX3DParticleSystem::colorRamp
  An SoX3DColor or SoX3DColorRGBA node with colors for the age of the particles. It is not used if \a appearance has a
  material. A texture with colors replaces it, as for other geometry.
*/

/*!
  \var SoSFBool SoX3DParticleSystem::createParticles
  Whether there are new particles. If not, those which exist still move.
*/

/*!
  \var SoSFNode SoX3DParticleSystem::emitter
  The SoX3DParticleEmitterNode which creates the particles.
*/

/*!
  \var SoSFBool SoX3DParticleSystem::enabled
  If this is \c FALSE, there are no particles. The system starts from the beginning when it becomes \c TRUE.
*/

/*!
  \var SoSFString SoX3DParticleSystem::geometryType
  How a particle is drawn. "QUAD" and "TRIANGLE" are a rectangle in the direction of the z axis, which is seen from both sides. "SPRITE"
  is a rectangle parallel to the screen, "LINE" is a line in the direction in which it moves, "POINT" is a point, and "GEOMETRY" is
  the node in \a geometry. Each particle keeps the one it was created with. Only "QUAD", "TRIANGLE" and "GEOMETRY" can be picked.
*/

/*!
  \var SoSFBool SoX3DParticleSystem::isActive
  Whether there are particles, or can be. This becomes \c FALSE when all particles of an explosion are gone.
*/

/*!
  \var SoSFFloat SoX3DParticleSystem::lifetimeVariation
  How much the time a particle exists varies, as a proportion of \a particleLifetime.
*/

/*!
  \var SoSFInt32 SoX3DParticleSystem::maxParticles
  How many particles there can be. Coin does not have more than 100,000 in a system.
*/

/*!
  \var SoSFFloat SoX3DParticleSystem::particleLifetime
  How many seconds a particle exists.
*/

/*!
  \var SoSFVec2f SoX3DParticleSystem::particleSize
  The width and height of new particles. The height is the length of lines. This is not used for "POINT" and "GEOMETRY".
*/

/*!
  \var SoMFNode SoX3DParticleSystem::physics
  SoX3DParticlePhysicsModelNode nodes, which change how the particles move.
*/

/*!
  \var SoMFFloat SoX3DParticleSystem::texCoordKey
  The age of a particle in seconds for each group of coordinates in \a texCoordRamp.
*/

/*!
  \var SoSFNode SoX3DParticleSystem::texCoordRamp
  An SoX3DTextureCoordinate node with two points in each group for "LINE", and four for "QUAD" and "TRIANGLE". It is not used
  for the other types. The first point is that where a line came from, or the lower left one, and the others follow counterclockwise.
*/

#include <Inventor/X3Dnodes/SoX3DParticleSystem.h>

#include <Inventor/SoDB.h>
#include <Inventor/X3Dnodes/SoX3DAppearance.h>
#include <Inventor/X3Dnodes/SoX3DParticleEmitterNode.h>
#include <Inventor/X3Dnodes/SoX3DParticlePhysicsModelNode.h>
#include <Inventor/errors/SoDebugError.h>
#include <Inventor/fields/SoSFTime.h>
#include <Inventor/sensors/SoFieldSensor.h>

#include "coindefs.h"
#include "x3d/SoX3DChildListP.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DParticleGeometryP.h"

class SoX3DParticleSystemP {
public:
  SoX3DParticleSystemP(SoX3DParticleSystem * node);
  ~SoX3DParticleSystemP();

  static double getTime(void) {
    const SoField * field = SoDB::getGlobalField("realTime");
    return field ? static_cast<const SoSFTime *>(field)->getValue().getValue() : 0.0;
  }

  void stop(void);
  void advance(void);
  void send(const SbBool active);
  SoX3DParticleGeometry::Type getType(void);

  static void tickCB(void * closure, SoSensor * sensor);
  static void endCB(void * closure);
  static void enabledCB(void * closure, SoSensor * sensor);
  static void emitterCB(void * closure, SoSensor * sensor);

  SoX3DParticleSystem * master;
  SoX3DChildList children;
  SoX3DParticleGeometry * drawn;
  SbBool running;
  SbBool finished; // an explosion
  double last;     // time of the last update
  SbString badtype;
  SoFieldSensor ticksensor;
  SoFieldSensor enabledsensor;
  SoX3DFieldSensor emittersensor;
};

#define PRIVATE(obj) ((obj)->pimpl)
#define PUBLIC(obj) ((obj)->master)

SoX3DParticleSystemP::SoX3DParticleSystemP(SoX3DParticleSystem * node)
  : master(node), drawn(new SoX3DParticleGeometry), running(FALSE), finished(FALSE), last(0.0),
    ticksensor(tickCB, this), enabledsensor(enabledCB, this), emittersensor(emitterCB, this)
{
  this->drawn->ref();
  // Priority 0 means the events are processed immediately.
  this->ticksensor.setPriority(0);
  this->enabledsensor.setPriority(0);
  this->emittersensor.setPriority(0);
}

SoX3DParticleSystemP::~SoX3DParticleSystemP()
{
  SoX3DEvents::removeObject(this);
  this->drawn->unref();
}

SoX3DParticleGeometry::Type
SoX3DParticleSystemP::getType(void)
{
  static const struct { const char * name; SoX3DParticleGeometry::Type type; } types[] = {
    { "QUAD", SoX3DParticleGeometry::QUAD }, { "SPRITE", SoX3DParticleGeometry::SPRITE }, { "TRIANGLE", SoX3DParticleGeometry::TRIANGLE },
    { "LINE", SoX3DParticleGeometry::LINE }, { "POINT", SoX3DParticleGeometry::POINT }, { "GEOMETRY", SoX3DParticleGeometry::GEOMETRY }
  };
  const SbString & name = PUBLIC(this)->geometryType.getValue();
  for (const auto & type : types) if (name == type.name) return type.type;
  if (this->badtype != name) {
    this->badtype = name;
    SoDebugError::postWarning("SoX3DParticleSystem", "The geometryType \"%s\" is not supported. \"QUAD\" is used.", name.getString());
  }
  return SoX3DParticleGeometry::QUAD;
}

void
SoX3DParticleSystemP::send(const SbBool active)
{
  if (PUBLIC(this)->isActive.getValue() == active) return;
  // If not, this is done with the next update.
  if (SoX3DEvents::canSend(&PUBLIC(this)->isActive)) PUBLIC(this)->isActive = active;
}

void
SoX3DParticleSystemP::stop(void)
{
  this->running = this->finished = FALSE;
  const SbBool visible = !this->drawn->system.particles.empty();
  this->drawn->system.clear();
  this->drawn->updateChildren();
  if (!visible) return;
  this->drawn->touch();
  PUBLIC(this)->touch();
}

void
SoX3DParticleSystemP::advance(void)
{
  const double now = SoX3DParticleSystemP::getTime();
  SoNode * emitter = PUBLIC(this)->emitter.getValue();
  if (!PUBLIC(this)->enabled.getValue() || !emitter || !emitter->isOfType(SoX3DParticleEmitterNode::getClassTypeId())) {
    if (this->running) this->stop();
    this->send(FALSE);
    return;
  }
  if (this->finished) {
    this->send(FALSE);
    return;
  }
  if (!this->running) {
    this->running = TRUE;
    this->last = now;
  }
  this->send(TRUE);

  SoX3DParticles::Setup setup;
  setup.emitter = static_cast<SoX3DParticleEmitterNode *>(emitter);
  for (int i = 0; i < PUBLIC(this)->physics.getNum(); i++) {
    SoNode * model = PUBLIC(this)->physics[i];
    if (model && model->isOfType(SoX3DParticlePhysicsModelNode::getClassTypeId())) setup.physics.push_back(static_cast<SoX3DParticlePhysicsModelNode *>(model));
  }
  const SoX3DParticleGeometry::Type type = this->getType();
  setup.geometry = type == SoX3DParticleGeometry::GEOMETRY ? PUBLIC(this)->geometry.getValue() : NULL;
  setup.size = PUBLIC(this)->particleSize.getValue();
  for (int i = 0; i < 2; i++) setup.size[i] = SbMax(setup.size[i], 0.0f);
  setup.lifetime = PUBLIC(this)->particleLifetime.getValue();
  setup.variation = SbClamp(PUBLIC(this)->lifetimeVariation.getValue(), 0.0f, 1.0f);
  setup.maximum = PUBLIC(this)->maxParticles.getValue();
  setup.create = PUBLIC(this)->createParticles.getValue();

  const SbBool visible = !this->drawn->system.particles.empty();
  this->finished = !this->drawn->system.advance(setup, SbMax(now - this->last, 0.0));
  this->last = now;

  // A material is used instead of the colors.
  SoNode * appearance = PUBLIC(this)->appearance.getValue();
  const SbBool material = appearance && appearance->isOfType(SoX3DAppearance::getClassTypeId()) &&
    static_cast<SoX3DAppearance *>(appearance)->material.getValue();
  this->drawn->update(type, material ? NULL : PUBLIC(this)->colorRamp.getValue(), PUBLIC(this)->colorKey,
                      PUBLIC(this)->texCoordRamp.getValue(), PUBLIC(this)->texCoordKey);
  if (visible || !this->drawn->system.particles.empty()) {
    this->drawn->touch();
    PUBLIC(this)->touch();
  }
  if (this->finished) this->send(FALSE);
}

void
SoX3DParticleSystemP::tickCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  // Other changes at this time are done first.
  SoX3DEvents::start(SbTime(getTime()));
  SoX3DEvents::callAtEnd(endCB, closure);
}

void
SoX3DParticleSystemP::endCB(void * closure)
{
  static_cast<SoX3DParticleSystemP *>(closure)->advance();
}

void
SoX3DParticleSystemP::enabledCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  SoX3DParticleSystemP * thisp = static_cast<SoX3DParticleSystemP *>(closure);
  if (!PUBLIC(thisp)->enabled.getValue()) {
    thisp->stop();
    thisp->send(FALSE);
  }
  else if (thisp->finished) thisp->stop();
}

void
SoX3DParticleSystemP::emitterCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  static_cast<SoX3DParticleSystemP *>(closure)->stop();
}

SO_NODE_SOURCE(SoX3DParticleSystem);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DParticleSystem::initClass(void)
{
  SoX3DParticleGeometry::initClass();
  SO_X3D_NODE_INIT_CLASS(SoX3DParticleSystem);
}

/*!
  Constructor.
*/
SoX3DParticleSystem::SoX3DParticleSystem(void)
{
  PRIVATE(this) = new SoX3DParticleSystemP(this);
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DParticleSystem);
  SO_X3D_ADD_FIELDS_ParticleSystem();
  PRIVATE(this)->ticksensor.attach(SoDB::getGlobalField("realTime"));
  PRIVATE(this)->enabledsensor.attach(&this->enabled);
  PRIVATE(this)->emittersensor.attach(&this->emitter);
}

/*!
  Destructor.
*/
SoX3DParticleSystem::~SoX3DParticleSystem()
{
  delete PRIVATE(this);
}

// Doc in parent
SoChildList *
SoX3DParticleSystem::getChildren(void) const
{
  if (!PRIVATE(this)->children.isValid()) {
    std::vector<SoNode *> nodes;
    if (this->appearance.getValue()) nodes.push_back(this->appearance.getValue());
    nodes.push_back(PRIVATE(this)->drawn);
    PRIVATE(this)->children.update(*SoGroup::children, nodes);
  }
  return SoGroup::children;
}

// Doc in parent
SbBool
SoX3DParticleSystem::readInstance(SoInput * in, unsigned short flags)
{
  const SbBool ok = inherited::readInstance(in, flags);
  PRIVATE(this)->children.invalidate();
  return ok;
}

// Doc in parent
void
SoX3DParticleSystem::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  PRIVATE(this)->children.invalidate();
  // The copy has not started yet.
  const SbBool notifying = this->isActive.enableNotify(FALSE);
  this->isActive = FALSE;
  this->isActive.enableNotify(notifying);
}

// Doc in parent
void
SoX3DParticleSystem::notify(SoNotList * list)
{
  if (PRIVATE(this)->children.isUpdating()) return;
  if (list->getLastRec()->getType() != SoNotRec::PARENT && list->getLastField() == &this->appearance) PRIVATE(this)->children.invalidate();
  inherited::notify(list);
}

#undef PRIVATE
#undef PUBLIC

#endif // HAVE_X3D
