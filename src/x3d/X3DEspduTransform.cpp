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
  \class SoX3DEspduTransform SoX3DEspduTransform.h Inventor/X3Dnodes/SoX3DEspduTransform.h
  \brief The SoX3DEspduTransform class is the X3D EspduTransform node.

  \ingroup coin_X3Dnodes

  A group for an entity of a distributed simulation, as defined by IEEE 1278 (DIS). See ISO/IEC 19775-1, 28.3.3.

  With \a networkMode "networkWriter", the fields are sent to others, and with "networkReader", they are set to what others send. This
  works for the messages Entity State, Fire, Detonation, Collision, Create Entity and Remove Entity. \a siteID, \a applicationID and
  \a entityID tell which entity it is.

  If \a geoCoords is (0, 0, 0), a place (x, y, z) in the scene is (x, -z, y) in messages. Otherwise, the group is placed there like
  SoX3DGeoLocation does it, and messages have geocentric coordinates, as other simulations expect. The x axis of the model
  is the front of the entity then, and the y axis is up.

  Coin must be compiled with \c HAVE_X3D_DIS. Otherwise, only "standAlone" is possible as \a networkMode.
*/

/*!
  \var SoSFString SoX3DEspduTransform::address
  The host name or IP address: a multicast group, the computer to send to, or "localhost" for programs on this computer. For
  others, the application must allow it, see SoX3DDB::setNetworkCallback().
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::applicationID
  The number of the program in its site.
*/

/*!
  \var SoMFFloat SoX3DEspduTransform::articulationParameterArray
  The values. Those which are not numbers of articulated parts are 0.
*/

/*!
  \var SoMFInt32 SoX3DEspduTransform::articulationParameterChangeIndicatorArray
  For each value, a number which is larger by one after each change.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::articulationParameterCount
  The number of values, up to 78.
*/

/*!
  \var SoMFInt32 SoX3DEspduTransform::articulationParameterDesignatorArray
  For each value, 0 for an articulated part, or 1 for an attached one.
*/

/*!
  \var SoMFInt32 SoX3DEspduTransform::articulationParameterIdPartAttachedToArray
  For each value, the number of the part to which this one is attached.
*/

/*!
  \var SoMFInt32 SoX3DEspduTransform::articulationParameterTypeArray
  For each value, the number of the part and what the value means.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::articulationParameterValue0_changed
  Event when the value with the index 0 in \a articulationParameterArray was changed.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::articulationParameterValue1_changed
  Event when the value with the index 1 in \a articulationParameterArray was changed.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::articulationParameterValue2_changed
  Event when the value with the index 2 in \a articulationParameterArray was changed.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::articulationParameterValue3_changed
  Event when the value with the index 3 in \a articulationParameterArray was changed.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::articulationParameterValue4_changed
  Event when the value with the index 4 in \a articulationParameterArray was changed.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::articulationParameterValue5_changed
  Event when the value with the index 5 in \a articulationParameterArray was changed.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::articulationParameterValue6_changed
  Event when the value with the index 6 in \a articulationParameterArray was changed.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::articulationParameterValue7_changed
  Event when the value with the index 7 in \a articulationParameterArray was changed.
*/

/*!
  \var SoSFVec3f SoX3DEspduTransform::center
  The center of rotation and scaling.
*/

/*!
  \var SoSFTime SoX3DEspduTransform::collideTime
  The time of the last collision.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::collisionType
  The kind of collision. An event for this field means that there is one.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::deadReckoning
  How others compute the movement between messages: 1 for none, 2 to 5 with \a linearVelocity in the coordinate system of the
  world, and 6 to 9 in that of the entity. 4, 5, 8 and 9 also use \a linearAcceleration, and 3, 4, 7 and 8 the rotation.
*/

/*!
  \var SoSFTime SoX3DEspduTransform::detonateTime
  The time of the last detonation.
*/

/*!
  \var SoSFVec3f SoX3DEspduTransform::detonationLocation
  The place of a detonation, in the same coordinates as \a translation.
*/

/*!
  \var SoSFVec3f SoX3DEspduTransform::detonationRelativeLocation
  The place of a detonation in the coordinates of the target.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::detonationResult
  The result of a detonation. An event for this field means that there is one.
*/

/*!
  \var SoSFBool SoX3DEspduTransform::enabled
  Whether messages are sent or received.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::entityCategory
  The main category of the entity.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::entityCountry
  The country which designed the entity.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::entityDomain
  Where the entity is used, like 1 for land.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::entityExtra
  Extra information about the type of the entity.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::entityID
  The number of the entity in its program.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::entityKind
  The kind of entity, like 1 for a platform.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::entitySpecific
  Specific information about the type of the entity.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::entitySubCategory
  The subcategory of the entity.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::eventApplicationID
  The program of the target, or of the entity which was hit.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::eventEntityID
  The target, or the entity which was hit.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::eventNumber
  The number of the last event. It becomes larger by one when an event is sent.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::eventSiteID
  The site of the target, or of the entity which was hit.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::fireMissionIndex
  The number of the mission.
*/

/*!
  \var SoSFBool SoX3DEspduTransform::fired1
  An event with \c TRUE means that the primary weapon is fired. When this is received, it is \c FALSE in the next frame.
*/

/*!
  \var SoSFBool SoX3DEspduTransform::fired2
  The same for the secondary weapon. As messages do not tell which one it was, receivers get \a fired1.
*/

/*!
  \var SoSFTime SoX3DEspduTransform::firedTime
  The time when a weapon was fired last.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::firingRange
  The range which was assumed for the target, in meters.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::firingRate
  The number of rounds in a minute.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::forceID
  The side, like 1 for friendly or 2 for opposing.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::fuse
  The type of the fuse.
*/

/*!
  \var SoSFVec3d SoX3DEspduTransform::geoCoords
  The place of the node, in the coordinate system \a geoSystem. With (0, 0, 0), the default, it is not used. See
  SoX3DGeoCoordinate.
*/

/*!
  \var SoMFString SoX3DEspduTransform::geoSystem
  The spatial reference frame of \a geoCoords. See SoX3DGeoCoordinate.
*/

/*!
  \var SoSFBool SoX3DEspduTransform::isActive
  Whether messages were received recently. It becomes \c FALSE after 12 seconds without one.
*/

/*!
  \var SoSFBool SoX3DEspduTransform::isCollided
  \c TRUE when a collision happens, and \c FALSE in the next frame.
*/

/*!
  \var SoSFBool SoX3DEspduTransform::isDetonated
  \c TRUE when a detonation happens, and \c FALSE in the next frame.
*/

/*!
  \var SoSFBool SoX3DEspduTransform::isNetworkReader
  Event for \a networkMode "networkReader".
*/

/*!
  \var SoSFBool SoX3DEspduTransform::isNetworkWriter
  Event for \a networkMode "networkWriter".
*/

/*!
  \var SoSFBool SoX3DEspduTransform::isRtpHeaderHeard
  Whether the last message had an RTP header.
*/

/*!
  \var SoSFBool SoX3DEspduTransform::isStandAlone
  Event for \a networkMode "standAlone".
*/

/*!
  \var SoSFVec3f SoX3DEspduTransform::linearAcceleration
  The acceleration for \a deadReckoning.
*/

/*!
  \var SoSFVec3f SoX3DEspduTransform::linearVelocity
  The velocity for \a deadReckoning.
*/

/*!
  \var SoSFString SoX3DEspduTransform::marking
  A name with up to 11 ASCII characters.
*/

/*!
  \var SoSFString SoX3DEspduTransform::multicastRelayHost
  The computer which is used instead of \a address if multicast is not possible, or an empty string.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::multicastRelayPort
  The port for \a multicastRelayHost.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::munitionApplicationID
  The program of the munition.
*/

/*!
  \var SoSFVec3f SoX3DEspduTransform::munitionEndPoint
  The place of the detonation, in the same coordinates as \a translation. It is not sent.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::munitionEntityID
  The munition.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::munitionQuantity
  The number of rounds.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::munitionSiteID
  The site of the munition.
*/

/*!
  \var SoSFVec3f SoX3DEspduTransform::munitionStartPoint
  The place from which something is fired, in the same coordinates as \a translation.
*/

/*!
  \var SoSFString SoX3DEspduTransform::networkMode
  "standAlone" for no messages, "networkReader" to receive them, or "networkWriter" to send them.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::port
  The UDP port.
*/

/*!
  \var SoSFTime SoX3DEspduTransform::readInterval
  The time between updates of the fields, in seconds. With 0, nothing is received. The movement between messages is done in each frame.
*/

/*!
  \var SoSFRotation SoX3DEspduTransform::rotation
  The rotation, done after scaling.
*/

/*!
  \var SoSFBool SoX3DEspduTransform::rtpHeaderExpected
  Whether messages are sent with an RTP header. When they are received, both kinds are used.
*/

/*!
  \var SoSFVec3f SoX3DEspduTransform::scale
  The scale factors.
*/

/*!
  \var SoSFRotation SoX3DEspduTransform::scaleOrientation
  A rotation of the coordinate system in which scaling is done.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::set_articulationParameterValue0
  Changes the value with the index 0 in \a articulationParameterArray, and its change indicator.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::set_articulationParameterValue1
  Changes the value with the index 1 in \a articulationParameterArray, and its change indicator.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::set_articulationParameterValue2
  Changes the value with the index 2 in \a articulationParameterArray, and its change indicator.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::set_articulationParameterValue3
  Changes the value with the index 3 in \a articulationParameterArray, and its change indicator.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::set_articulationParameterValue4
  Changes the value with the index 4 in \a articulationParameterArray, and its change indicator.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::set_articulationParameterValue5
  Changes the value with the index 5 in \a articulationParameterArray, and its change indicator.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::set_articulationParameterValue6
  Changes the value with the index 6 in \a articulationParameterArray, and its change indicator.
*/

/*!
  \var SoSFFloat SoX3DEspduTransform::set_articulationParameterValue7
  Changes the value with the index 7 in \a articulationParameterArray, and its change indicator.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::siteID
  The number of the site.
*/

/*!
  \var SoSFTime SoX3DEspduTransform::timestamp
  The time when the last message arrived.
*/

/*!
  \var SoSFVec3f SoX3DEspduTransform::translation
  The place of the entity. If \a geoCoords is used, this is relative to it, with x to the east, y up and z to the south.
*/

/*!
  \var SoSFInt32 SoX3DEspduTransform::warhead
  The type of the warhead.
*/

/*!
  \var SoSFTime SoX3DEspduTransform::writeInterval
  The time between messages, in seconds. With 0, the state is not sent.
*/

#include <Inventor/X3Dnodes/SoX3DEspduTransform.h>

#include <cmath>
#include <cstdint>
#include <memory>
#include <set>
#include <type_traits>
#include <vector>

#include <Inventor/SbDPMatrix.h>
#include <Inventor/SbMatrix.h>
#include <Inventor/SbRotation.h>
#include <Inventor/SbString.h>
#include <Inventor/SbTime.h>
#include <Inventor/SbVec3d.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetMatrixAction.h>
#include <Inventor/fields/SoSFNode.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DGeoP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DPduClientP.h"

namespace {

// Columns are the axes, so this is for vectors on the right side.
struct Matrix3 {
  double m[3][3];
};

Matrix3
multiply(const Matrix3 & a, const Matrix3 & b)
{
  Matrix3 result;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) result.m[i][j] = a.m[i][0] * b.m[0][j] + a.m[i][1] * b.m[1][j] + a.m[i][2] * b.m[2][j];
  }
  return result;
}

Matrix3
transpose(const Matrix3 & a)
{
  Matrix3 result;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) result.m[i][j] = a.m[j][i];
  }
  return result;
}

SbVec3d
multiply(const Matrix3 & a, const SbVec3d & v)
{
  SbVec3d result;
  for (int i = 0; i < 3; i++) result[i] = a.m[i][0] * v[0] + a.m[i][1] * v[1] + a.m[i][2] * v[2];
  return result;
}

// a * I + b * w * w^T + c * [w]x
Matrix3
combine(const double a, const double b, const double c, const SbVec3d & w)
{
  Matrix3 result;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) result.m[i][j] = b * w[i] * w[j] + (i == j ? a : 0.0);
  }
  result.m[0][1] -= c * w[2];
  result.m[0][2] += c * w[1];
  result.m[1][0] += c * w[2];
  result.m[1][2] -= c * w[0];
  result.m[2][0] -= c * w[1];
  result.m[2][1] += c * w[0];
  return result;
}

Matrix3
from_rotation(const SbRotation & rotation)
{
  SbMatrix matrix;
  matrix.setRotate(rotation);
  Matrix3 result;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) result.m[i][j] = matrix[j][i];
  }
  return result;
}

SbRotation
to_rotation(const Matrix3 & rotation)
{
  SbMatrix matrix = SbMatrix::identity();
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) matrix[j][i] = float(rotation.m[i][j]);
  }
  return SbRotation(matrix);
}

// About z, then y, then x, each one in the rotated coordinate system.
Matrix3
from_angles(const double (& angles)[3])
{
  const double cz = cos(angles[0]), sz = sin(angles[0]), cy = cos(angles[1]), sy = sin(angles[1]);
  const double cx = cos(angles[2]), sx = sin(angles[2]);
  const Matrix3 result = { {
    { cz * cy, cz * sy * sx - sz * cx, cz * sy * cx + sz * sx },
    { sz * cy, sz * sy * sx + cz * cx, sz * sy * cx - cz * sx },
    { -sy, cy * sx, cy * cx }
  } };
  return result;
}

void
to_angles(const Matrix3 & r, double (& angles)[3])
{
  const double cy = sqrt(r.m[0][0] * r.m[0][0] + r.m[1][0] * r.m[1][0]);
  angles[1] = atan2(-r.m[2][0], cy);
  if (cy > 1e-6) {
    angles[0] = atan2(r.m[1][0], r.m[0][0]);
    angles[2] = atan2(r.m[2][1], r.m[2][2]);
  }
  else {
    // Both are about the same axis.
    angles[0] = atan2(-r.m[0][1], r.m[1][1]);
    angles[2] = 0.0;
  }
}

SbVec3f
to_float(const SbVec3d & v)
{
  const double MOST = 1e18; // so that there is no overflow in other places
  SbVec3f result;
  for (int i = 0; i < 3; i++) result[i] = v[i] == v[i] ? float(SbClamp(v[i], -MOST, MOST)) : 0.0f;
  return result;
}

void
copy(const SbVec3d & v, double (& result)[3])
{
  for (int i = 0; i < 3; i++) result[i] = v[i];
}

// The value at the index, or 0.
template <class Field> auto
get_value(const Field & field, const int index) -> typename std::decay<decltype(field[0])>::type
{
  return index < field.getNum() ? field[index] : 0;
}

} // namespace

class SoX3DEspduTransformP : public SoX3DPduClient {
public:
  SoX3DEspduTransformP(SoX3DEspduTransform * owner);
  ~SoX3DEspduTransformP();

  SbBool accepts(const SoX3DPdu & pdu) const override;
  void apply(const SoX3DPdu & pdu, const double time) override;
  void send(void) override;
  void start(void) override;
  void stop(void) override;
  void advance(const double now) override;

  void applyState(const SoX3DPdu & pdu, const double time);
  void applyParameters(const std::vector<SoX3DPdu::Parameter> & parameters);
  void sendEvent(void);
  void move(const double seconds);
  void setParameter(const int index, const float value);

  SbBool isGeo(void) const { return this->master->geoCoords.getValue() != SbVec3d(0.0, 0.0, 0.0); }
  // The matrices for directions, from the scene to messages.
  Matrix3 getWorld(void) const;
  Matrix3 getBody(void) const;
  Matrix3 getOrientation(void) const;
  SbVec3d toWorld(const SbVec3f & point) const;
  SbVec3f fromWorld(const double (& point)[3]) const;
  static SbBool isBodyAlgorithm(const int algorithm) { return algorithm >= 6 && algorithm <= 9; }

  SbDPMatrix getGeoMatrix(void) const {
    const SoSFNode origin;
    return SoX3DGeo(this->master->geoSystem, origin).getPlacement(this->master->geoCoords.getValue());
  }
  SbDPMatrix getPlacement(void) const;

  static void eventCB(void * closure, SoSensor * sensor);
  static void parameterCB(void * closure, SoSensor * sensor);
  template <class Field, class Value> static void setValues(Field & field, const std::vector<Value> & values);

  SoX3DEspduTransform * master;
  SbBool managed; // by an SoX3DDISEntityManager

  // The state in the last message, with the coordinates of messages.
  SbBool moved;
  double movetime;
  int algorithm;
  SbVec3d position, velocity, acceleration, angularvelocity;
  Matrix3 orientation;

  // Events which were sent by others are done in the next frame, when all fields for them are set. The index is from Event.
  enum Event { FIRE1, FIRE2, DETONATE, COLLIDE, NUMEVENTS };
  struct EventInput {
    EventInput(SoField * field) : pending(FALSE), time(0.0), sensor(field, eventCB, this) { }
    SoX3DEspduTransformP * owner;
    SbBool pending;
    double time;
    SoX3DEventInput sensor;
  };
  std::unique_ptr<EventInput> events[NUMEVENTS];
  SbBool heard[NUMEVENTS]; // in the message which was applied last

  enum { NUMVALUES = 8 };
  struct ParameterInput {
    ParameterInput(SoField * field) : sensor(field, parameterCB, this) { }
    SoX3DEspduTransformP * owner;
    int index;
    SoX3DEventInput sensor;
  };
  std::unique_ptr<ParameterInput> parameters[NUMVALUES];
  SoSFFloat * inputs[NUMVALUES];
  SoSFFloat * outputs[NUMVALUES];

  static std::set<const SoX3DEspduTransformP *> * instances; // never deleted
};

std::set<const SoX3DEspduTransformP *> * SoX3DEspduTransformP::instances = NULL;

#define PRIVATE(obj) ((obj)->pimpl)
#define PUBLIC(obj) ((obj)->master)

SoX3DEspduTransformP::SoX3DEspduTransformP(SoX3DEspduTransform * owner)
  : SoX3DPduClient(owner), master(owner), managed(FALSE), moved(FALSE), movetime(0.0), algorithm(0), position(0.0, 0.0, 0.0),
    velocity(0.0, 0.0, 0.0), acceleration(0.0, 0.0, 0.0), angularvelocity(0.0, 0.0, 0.0),
    orientation(combine(1.0, 0.0, 0.0, SbVec3d(0.0, 0.0, 0.0)))
{
  SoField * const eventfields[NUMEVENTS] = { &owner->fired1, &owner->fired2, &owner->detonationResult, &owner->collisionType };
  for (int i = 0; i < NUMEVENTS; i++) {
    this->events[i].reset(new EventInput(eventfields[i]));
    this->events[i]->owner = this;
    this->heard[i] = FALSE;
  }
  this->inputs[0] = &owner->set_articulationParameterValue0;
  this->outputs[0] = &owner->articulationParameterValue0_changed;
  this->inputs[1] = &owner->set_articulationParameterValue1;
  this->outputs[1] = &owner->articulationParameterValue1_changed;
  this->inputs[2] = &owner->set_articulationParameterValue2;
  this->outputs[2] = &owner->articulationParameterValue2_changed;
  this->inputs[3] = &owner->set_articulationParameterValue3;
  this->outputs[3] = &owner->articulationParameterValue3_changed;
  this->inputs[4] = &owner->set_articulationParameterValue4;
  this->outputs[4] = &owner->articulationParameterValue4_changed;
  this->inputs[5] = &owner->set_articulationParameterValue5;
  this->outputs[5] = &owner->articulationParameterValue5_changed;
  this->inputs[6] = &owner->set_articulationParameterValue6;
  this->outputs[6] = &owner->articulationParameterValue6_changed;
  this->inputs[7] = &owner->set_articulationParameterValue7;
  this->outputs[7] = &owner->articulationParameterValue7_changed;
  for (int i = 0; i < NUMVALUES; i++) {
    this->parameters[i].reset(new ParameterInput(this->inputs[i]));
    this->parameters[i]->owner = this;
    this->parameters[i]->index = i;
  }
  if (!instances) instances = new std::set<const SoX3DEspduTransformP *>;
  instances->insert(this);
}

SoX3DEspduTransformP::~SoX3DEspduTransformP()
{
  instances->erase(this);
}

// Sends one event for the whole field, but only if there is another value.
template <class Field, class Value> void
SoX3DEspduTransformP::setValues(Field & field, const std::vector<Value> & values)
{
  SbBool same = field.getNum() == int(values.size());
  for (size_t i = 0; same && i < values.size(); i++) same = field[int(i)] == values[i];
  // Inputs for single values can come more than once in a cascade.
  if (same || !SoX3DEvents::canSet(&field)) return;
  const SbBool notifying = field.enableNotify(FALSE);
  field.setNum(int(values.size()));
  if (!values.empty()) field.setValues(0, int(values.size()), values.data());
  field.enableNotify(notifying);
  field.touch();
}

Matrix3
SoX3DEspduTransformP::getWorld(void) const
{
  if (!this->isGeo()) {
    const Matrix3 result = { { { 1.0, 0.0, 0.0 }, { 0.0, 0.0, -1.0 }, { 0.0, 1.0, 0.0 } } };
    return result;
  }
  const SbDPMatrix placement = this->getGeoMatrix();
  Matrix3 result;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) result.m[i][j] = placement[j][i];
  }
  return result;
}

// In messages, x is the front, y the right side and z the bottom. Without geographic coordinates, nothing should be upside
// down if the rotation is not set, so the axes are those of the world.
Matrix3
SoX3DEspduTransformP::getBody(void) const
{
  if (!this->isGeo()) return this->getWorld();
  const Matrix3 result = { { { 1.0, 0.0, 0.0 }, { 0.0, 0.0, 1.0 }, { 0.0, -1.0, 0.0 } } };
  return result;
}

Matrix3
SoX3DEspduTransformP::getOrientation(void) const
{
  return multiply(multiply(this->getWorld(), from_rotation(PUBLIC(this)->rotation.getValue())), transpose(this->getBody()));
}

SbVec3d
SoX3DEspduTransformP::toWorld(const SbVec3f & point) const
{
  const SbVec3d local(point[0], point[1], point[2]);
  if (!this->isGeo()) return multiply(this->getWorld(), local);
  SbVec3d result;
  this->getGeoMatrix().multVecMatrix(local, result);
  return result;
}

SbVec3f
SoX3DEspduTransformP::fromWorld(const double (& point)[3]) const
{
  SbVec3d local(point[0], point[1], point[2]);
  if (this->isGeo()) {
    const SbDPMatrix placement = this->getGeoMatrix();
    local -= SbVec3d(placement[3][0], placement[3][1], placement[3][2]);
  }
  return to_float(multiply(transpose(this->getWorld()), local));
}

SbDPMatrix
SoX3DEspduTransformP::getPlacement(void) const
{
  SbDPMatrix matrix = SoX3DGeo::toDouble(PUBLIC(this)->makeLocalMatrix());
  if (this->isGeo()) matrix.multRight(this->getGeoMatrix());
  return matrix;
}

SbBool
SoX3DEspduTransformP::accepts(const SoX3DPdu & pdu) const
{
  return pdu.type != SoX3DPdu::TRANSMITTER && pdu.type != SoX3DPdu::SIGNAL && pdu.type != SoX3DPdu::RECEIVER;
}

void
SoX3DEspduTransformP::applyParameters(const std::vector<SoX3DPdu::Parameter> & received)
{
  std::vector<int32_t> designators, changes, attached, types;
  std::vector<float> values;
  for (const SoX3DPdu::Parameter & parameter : received) {
    designators.push_back(parameter.designator);
    changes.push_back(parameter.change);
    attached.push_back(parameter.attached);
    types.push_back(parameter.type);
    values.push_back(parameter.value);
  }
  SoX3DEspduTransform * node = PUBLIC(this);
  for (int i = 0; i < NUMVALUES && i < int(values.size()); i++) {
    set(*this->outputs[i], values[i], i >= node->articulationParameterArray.getNum());
  }
  set(node->articulationParameterCount, int32_t(values.size()));
  setValues(node->articulationParameterDesignatorArray, designators);
  setValues(node->articulationParameterChangeIndicatorArray, changes);
  setValues(node->articulationParameterIdPartAttachedToArray, attached);
  setValues(node->articulationParameterTypeArray, types);
  setValues(node->articulationParameterArray, values);
}

void
SoX3DEspduTransformP::applyState(const SoX3DPdu & pdu, const double time)
{
  SoX3DEspduTransform * node = PUBLIC(this);
  set(node->forceID, int32_t(pdu.force));
  set(node->entityKind, int32_t(pdu.entitytype.kind));
  set(node->entityDomain, int32_t(pdu.entitytype.domain));
  set(node->entityCountry, int32_t(pdu.entitytype.country));
  set(node->entityCategory, int32_t(pdu.entitytype.category));
  set(node->entitySubCategory, int32_t(pdu.entitytype.subcategory));
  set(node->entitySpecific, int32_t(pdu.entitytype.specific));
  set(node->entityExtra, int32_t(pdu.entitytype.extra));
  set(node->marking, SbString(pdu.marking.c_str()));
  set(node->deadReckoning, int32_t(pdu.algorithm));
  this->applyParameters(pdu.parameters);

  this->movetime = time;
  this->algorithm = pdu.algorithm;
  this->position.setValue(pdu.location);
  this->velocity.setValue(pdu.velocity);
  this->acceleration.setValue(pdu.acceleration);
  this->angularvelocity.setValue(pdu.angularvelocity);
  this->orientation = from_angles(pdu.orientation);
  this->moved = TRUE;
  const Matrix3 axes = transpose(isBodyAlgorithm(pdu.algorithm) ? this->getBody() : this->getWorld());
  set(node->linearVelocity, to_float(multiply(axes, this->velocity)));
  set(node->linearAcceleration, to_float(multiply(axes, this->acceleration)));
}

void
SoX3DEspduTransformP::apply(const SoX3DPdu & pdu, const double time)
{
  SoX3DEspduTransform * node = PUBLIC(this);
  if (pdu.type == SoX3DPdu::ENTITY_STATE) {
    this->applyState(pdu, time);
    return;
  }
  if (pdu.type != SoX3DPdu::FIRE && pdu.type != SoX3DPdu::DETONATION && pdu.type != SoX3DPdu::COLLISION) return;
  set(node->eventSiteID, int32_t(pdu.other.site));
  set(node->eventApplicationID, int32_t(pdu.other.application));
  set(node->eventEntityID, int32_t(pdu.other.entity));
  set(node->eventNumber, int32_t(pdu.eventnumber));
  if (pdu.type == SoX3DPdu::COLLISION) {
    set(node->collisionType, int32_t(pdu.collisiontype));
    set(node->collideTime, SbTime(time), TRUE);
    this->heard[COLLIDE] = TRUE;
    return;
  }
  set(node->munitionSiteID, int32_t(pdu.munition.site));
  set(node->munitionApplicationID, int32_t(pdu.munition.application));
  set(node->munitionEntityID, int32_t(pdu.munition.entity));
  set(node->warhead, int32_t(pdu.warhead));
  set(node->fuse, int32_t(pdu.fuse));
  set(node->munitionQuantity, int32_t(pdu.quantity));
  set(node->firingRate, int32_t(pdu.rate));
  const SbVec3f place = this->fromWorld(pdu.location);
  if (pdu.type == SoX3DPdu::FIRE) {
    set(node->munitionStartPoint, place);
    set(node->fireMissionIndex, int32_t(pdu.mission));
    set(node->firingRange, pdu.range);
    set(node->firedTime, SbTime(time), TRUE);
    this->heard[FIRE1] = TRUE;
  }
  else {
    set(node->munitionEndPoint, place);
    set(node->detonationLocation, place);
    const SbVec3d relative(pdu.relativelocation);
    set(node->detonationRelativeLocation, to_float(multiply(transpose(this->getBody()), relative)));
    set(node->detonationResult, int32_t(pdu.result));
    set(node->detonateTime, SbTime(time), TRUE);
    this->heard[DETONATE] = TRUE;
  }
}

// Sets the place and the rotation to those which are some seconds after the last message.
void
SoX3DEspduTransformP::move(const double seconds)
{
  SbVec3d place = this->position;
  Matrix3 rotation = this->orientation;
  const int a = this->algorithm;
  if (a >= 2 && a <= 9 && seconds > 0.0) {
    const double t = seconds;
    const SbBool turning = a == 3 || a == 4 || a == 7 || a == 8;
    const SbBool accelerating = a == 4 || a == 5 || a == 8 || a == 9;
    const SbVec3d w = this->angularvelocity;
    const double speed = turning ? w.length() : 0.0;
    // The integrals of the rotation, and of the rotation multiplied with the time.
    Matrix3 first = combine(t, 0.0, 0.0, w), second = combine(t * t / 2.0, 0.0, 0.0, w);
    if (speed * t > 1e-4) {
      const double s = sin(speed * t), c = cos(speed * t), square = speed * speed;
      if (isBodyAlgorithm(a)) {
        first = combine(s / speed, (t - s / speed) / square, (1.0 - c) / square, w);
        const double part = (c + speed * t * s - 1.0) / square;
        second = combine(part, (t * t / 2.0 - part) / square, (s - speed * t * c) / (square * speed), w);
      }
      rotation = multiply(rotation, combine(c, (1.0 - c) / square, s / speed, w));
    }
    SbVec3d way = multiply(first, this->velocity);
    if (accelerating) way += multiply(second, this->acceleration);
    place += isBodyAlgorithm(a) ? multiply(this->orientation, way) : way;
  }
  double point[3];
  copy(place, point);
  set(PUBLIC(this)->translation, this->fromWorld(point));
  set(PUBLIC(this)->rotation, to_rotation(multiply(multiply(transpose(this->getWorld()), rotation), this->getBody())));
}

void
SoX3DEspduTransformP::advance(const double now)
{
  SoX3DEspduTransform * node = PUBLIC(this);
  if (this->getMode() == READER) {
    if (this->moved || (this->algorithm > 1 && node->isActive.getValue())) {
      this->move(SbClamp(now - this->movetime, 0.0, SoX3DPduClient::getTimeout()));
    }
    this->moved = FALSE;
    set(node->fired1, this->heard[FIRE1], this->heard[FIRE1]);
    set(node->isDetonated, this->heard[DETONATE], this->heard[DETONATE]);
    set(node->isCollided, this->heard[COLLIDE], this->heard[COLLIDE]);
    for (SbBool & event : this->heard) event = FALSE;
    for (const std::unique_ptr<EventInput> & event : this->events) event->pending = FALSE;
    return;
  }
  this->sendEvent();
}

void
SoX3DEspduTransformP::sendEvent(void)
{
  SoX3DEspduTransform * node = PUBLIC(this);
  // Each one has another number, so there can only be one at a time.
  int which = 0;
  while (which < NUMEVENTS && !this->events[which]->pending) which++;
  set(node->isDetonated, which == DETONATE, which == DETONATE);
  set(node->isCollided, which == COLLIDE, which == COLLIDE);
  if (which == NUMEVENTS) return;
  this->events[which]->pending = FALSE;
  const SbTime time(this->events[which]->time);
  set(node->eventNumber, int32_t((node->eventNumber.getValue() & 0xffff) % 0xffff + 1));

  SoX3DPdu pdu(which == COLLIDE ? SoX3DPdu::COLLISION : which == DETONATE ? SoX3DPdu::DETONATION : SoX3DPdu::FIRE);
  pdu.other = SoX3DPdu::Id(node->eventSiteID.getValue(), node->eventApplicationID.getValue(), node->eventEntityID.getValue());
  pdu.munition = SoX3DPdu::Id(node->munitionSiteID.getValue(), node->munitionApplicationID.getValue(), node->munitionEntityID.getValue());
  pdu.eventnumber = node->eventNumber.getValue();
  pdu.warhead = node->warhead.getValue();
  pdu.fuse = node->fuse.getValue();
  pdu.quantity = node->munitionQuantity.getValue();
  pdu.rate = node->firingRate.getValue();
  if (which == COLLIDE) {
    set(node->collideTime, time, TRUE);
    pdu.collisiontype = node->collisionType.getValue();
    const SbVec3f v = node->linearVelocity.getValue();
    SbVec3d speed = SbVec3d(v[0], v[1], v[2]);
    if (isBodyAlgorithm(node->deadReckoning.getValue())) speed = multiply(from_rotation(node->rotation.getValue()), speed);
    copy(multiply(this->getWorld(), speed), pdu.velocity);
  }
  else if (which == DETONATE) {
    set(node->detonateTime, time, TRUE);
    copy(this->toWorld(node->detonationLocation.getValue()), pdu.location);
    const SbVec3f relative = node->detonationRelativeLocation.getValue();
    copy(multiply(this->getBody(), SbVec3d(relative[0], relative[1], relative[2])), pdu.relativelocation);
    pdu.result = node->detonationResult.getValue();
  }
  else {
    set(node->firedTime, time, TRUE);
    copy(this->toWorld(node->munitionStartPoint.getValue()), pdu.location);
    pdu.mission = node->fireMissionIndex.getValue();
    pdu.range = node->firingRange.getValue();
  }
  this->write(pdu);
}

void
SoX3DEspduTransformP::send(void)
{
  const SoX3DEspduTransform * node = PUBLIC(this);
  SoX3DPdu pdu(SoX3DPdu::ENTITY_STATE);
  pdu.force = node->forceID.getValue();
  pdu.entitytype.kind = node->entityKind.getValue();
  pdu.entitytype.domain = node->entityDomain.getValue();
  pdu.entitytype.country = node->entityCountry.getValue();
  pdu.entitytype.category = node->entityCategory.getValue();
  pdu.entitytype.subcategory = node->entitySubCategory.getValue();
  pdu.entitytype.specific = node->entitySpecific.getValue();
  pdu.entitytype.extra = node->entityExtra.getValue();
  const SbString name = node->marking.getValue();
  for (int i = 0; i < name.getLength() && i < 11; i++) pdu.marking += name[i] >= 32 && name[i] < 127 ? name[i] : '?';
  pdu.algorithm = node->deadReckoning.getValue();
  const Matrix3 axes = isBodyAlgorithm(pdu.algorithm) ? this->getBody() : this->getWorld();
  const SbVec3f v = node->linearVelocity.getValue(), a = node->linearAcceleration.getValue();
  copy(multiply(axes, SbVec3d(v[0], v[1], v[2])), pdu.velocity);
  copy(multiply(axes, SbVec3d(a[0], a[1], a[2])), pdu.acceleration);
  copy(this->toWorld(node->translation.getValue()), pdu.location);
  to_angles(this->getOrientation(), pdu.orientation);
  const int num = SbClamp(int(node->articulationParameterCount.getValue()), 0, int(SoX3DPdu::MAXPARAMETERS));
  for (int i = 0; i < num; i++) {
    SoX3DPdu::Parameter parameter;
    parameter.designator = get_value(node->articulationParameterDesignatorArray, i);
    parameter.change = get_value(node->articulationParameterChangeIndicatorArray, i);
    parameter.attached = get_value(node->articulationParameterIdPartAttachedToArray, i);
    parameter.type = get_value(node->articulationParameterTypeArray, i);
    parameter.value = get_value(node->articulationParameterArray, i);
    pdu.parameters.push_back(parameter);
  }
  this->write(pdu);
}

void
SoX3DEspduTransformP::start(void)
{
  SoX3DPdu pdu(SoX3DPdu::CREATE_ENTITY);
  this->write(pdu);
}

void
SoX3DEspduTransformP::stop(void)
{
  SoX3DPdu pdu(SoX3DPdu::REMOVE_ENTITY);
  this->write(pdu);
}

void
SoX3DEspduTransformP::setParameter(const int index, const float value)
{
  SoX3DEspduTransform * node = PUBLIC(this);
  std::vector<float> values;
  std::vector<int32_t> changes;
  const int num = SbMin(SbMax(node->articulationParameterArray.getNum(), index + 1), int(SoX3DPdu::MAXPARAMETERS));
  for (int i = 0; i < num; i++) {
    values.push_back(get_value(node->articulationParameterArray, i));
    changes.push_back(get_value(node->articulationParameterChangeIndicatorArray, i));
  }
  values[index] = value;
  changes[index] = (changes[index] + 1) & 0xff;
  if (node->articulationParameterCount.getValue() <= index && SoX3DEvents::canSet(&node->articulationParameterCount)) {
    node->articulationParameterCount = index + 1;
  }
  setValues(node->articulationParameterChangeIndicatorArray, changes);
  setValues(node->articulationParameterArray, values);
  set(*this->outputs[index], value, TRUE);
}

void
SoX3DEspduTransformP::parameterCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  const ParameterInput * input = static_cast<ParameterInput *>(closure);
  input->owner->setParameter(input->index, input->owner->inputs[input->index]->getValue());
}

void
SoX3DEspduTransformP::eventCB(void * closure, SoSensor * COIN_UNUSED_ARG(sensor))
{
  EventInput * input = static_cast<EventInput *>(closure);
  const SoX3DEspduTransformP * thisp = input->owner;
  // Values in the file are not events.
  if (!thisp->running || thisp->getMode() == READER || !PUBLIC(thisp)->enabled.getValue()) return;
  if (input == thisp->events[FIRE1].get() && !PUBLIC(thisp)->fired1.getValue()) return;
  if (input == thisp->events[FIRE2].get() && !PUBLIC(thisp)->fired2.getValue()) return;
  input->pending = TRUE;
  input->time = SoX3DPduClient::getNow();
}

SO_NODE_SOURCE(SoX3DEspduTransform);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DEspduTransform::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DEspduTransform);
}

/*!
  Constructor.
*/
SoX3DEspduTransform::SoX3DEspduTransform(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DEspduTransform);
  SO_X3D_ADD_FIELDS_EspduTransform();
  PRIVATE(this) = new SoX3DEspduTransformP(this);
}

/*!
  Destructor.
*/
SoX3DEspduTransform::~SoX3DEspduTransform()
{
  PRIVATE(this)->close();
  delete PRIVATE(this);
}

// For an SoX3DDISEntityManager. The message is the first one for this entity.
void
SoX3DEspduTransform::manage(const SoX3DPdu & pdu, SbBool rtp)
{
  PRIVATE(this)->managed = TRUE;
  PRIVATE(this)->begin(pdu, rtp);
}

// Whether there is a node for the entity which was not made by an SoX3DDISEntityManager.
SbBool
SoX3DEspduTransform::isKnown(const SoX3DPdu & pdu)
{
  if (!SoX3DEspduTransformP::instances) return FALSE;
  // There can be many entities, so this is only collected once for each time.
  static std::set<uint64_t> * known = NULL; // never deleted
  static double time = -1.0;
  if (!known) known = new std::set<uint64_t>;
  const double now = SoX3DPduClient::getNow();
  if (now != time) {
    time = now;
    known->clear();
    for (const SoX3DEspduTransformP * instance : *SoX3DEspduTransformP::instances) {
      const SoX3DEspduTransform * node = PUBLIC(instance);
      const SbString mode = node->networkMode.getValue();
      if (!instance->managed && node->enabled.getValue() && (mode == "networkReader" || mode == "networkWriter")) {
        const SoX3DPdu::Id id(node->siteID.getValue(), node->applicationID.getValue(), node->entityID.getValue());
        known->insert(id.getKey());
      }
    }
  }
  return known->count(pdu.id.getKey()) != 0;
}

SbMatrix
SoX3DEspduTransform::makeLocalMatrix(void) const
{
  SbMatrix matrix;
  matrix.setTransform(this->translation.getValue(), this->rotation.getValue(), this->scale.getValue(),
                      this->scaleOrientation.getValue(), this->center.getValue());
  return matrix;
}

// Doc in parent
SbMatrix
SoX3DEspduTransform::makeMatrix(SoState * COIN_UNUSED_ARG(state)) const
{
  if (!PRIVATE(this)->isGeo()) return this->makeLocalMatrix();
  return SoX3DGeo::toFloat(PRIVATE(this)->getPlacement());
}

// Doc in parent
void
SoX3DEspduTransform::applyMatrix(SoState * state)
{
  if (PRIVATE(this)->isGeo()) SoX3DGeo::apply(state, this, PRIVATE(this)->getPlacement());
  else inherited::applyMatrix(state);
}

// Doc in parent
void
SoX3DEspduTransform::getBoundingBox(SoGetBoundingBoxAction * action)
{
  if (PRIVATE(this)->isGeo()) SoX3DGeo::extendBox(action, [&]() { this->inherited::getBoundingBox(action); });
  else inherited::getBoundingBox(action);
}

// Doc in parent
void
SoX3DEspduTransform::getMatrix(SoGetMatrixAction * action)
{
  if (PRIVATE(this)->isGeo()) {
    SoX3DGeo::apply(action, PRIVATE(this)->getPlacement());
    SoX3DGroupingNode::getMatrix(action);
  }
  else inherited::getMatrix(action);
}

// Doc in parent
void
SoX3DEspduTransform::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  // Copying a value is not an event.
  for (const auto & input : PRIVATE(this)->events) input->sensor.detach();
  for (const auto & input : PRIVATE(this)->parameters) input->sensor.detach();
  inherited::copyContents(from, copyconnections);
  for (const auto & input : PRIVATE(this)->events) input->sensor.attach();
  for (const auto & input : PRIVATE(this)->parameters) input->sensor.attach();
}

#undef PRIVATE
#undef PUBLIC

#endif // HAVE_X3D
