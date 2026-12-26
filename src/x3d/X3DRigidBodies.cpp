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

#include "x3d/SoX3DRigidBodiesP.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <memory>

#include <Inventor/X3Dnodes/SoX3DBallJoint.h>
#include <Inventor/X3Dnodes/SoX3DBox.h>
#include <Inventor/X3Dnodes/SoX3DCollisionCollection.h>
#include <Inventor/X3Dnodes/SoX3DCone.h>
#include <Inventor/X3Dnodes/SoX3DContact.h>
#include <Inventor/X3Dnodes/SoX3DDoubleAxisHingeJoint.h>
#include <Inventor/X3Dnodes/SoX3DMotorJoint.h>
#include <Inventor/X3Dnodes/SoX3DNBodyCollidableNode.h>
#include <Inventor/X3Dnodes/SoX3DRigidBody.h>
#include <Inventor/X3Dnodes/SoX3DRigidBodyCollection.h>
#include <Inventor/X3Dnodes/SoX3DSingleAxisHingeJoint.h>
#include <Inventor/X3Dnodes/SoX3DSliderJoint.h>
#include <Inventor/X3Dnodes/SoX3DSphere.h>
#include <Inventor/X3Dnodes/SoX3DUniversalJoint.h>
#include <Inventor/errors/SoDebugError.h>

#include "coindefs.h"
#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DODEP.h"

void
SoX3DContactValues::set(SoX3DContact * contact, const SoX3DCollisionCollection * collection, const SoX3DTouch & touch,
                        SoX3DRigidBody * body1, SoX3DRigidBody * body2)
{
  contact->appliedParameters = collection->appliedParameters;
  contact->bounce = collection->bounce.getValue();
  contact->frictionCoefficients = collection->frictionCoefficients.getValue();
  contact->minBounceSpeed = collection->minBounceSpeed.getValue();
  contact->slipCoefficients = collection->slipFactors.getValue();
  contact->softnessConstantForceMix = collection->softnessConstantForceMix.getValue();
  contact->softnessErrorCorrection = collection->softnessErrorCorrection.getValue();
  contact->surfaceSpeed = collection->surfaceSpeed.getValue();
  contact->body1 = body1;
  contact->body2 = body2;
  contact->geometry1 = touch.nodes[0];
  contact->geometry2 = touch.nodes[1];
  contact->position = SbVec3f(touch.position);
  contact->contactNormal = SbVec3f(touch.normal);
  contact->depth = float(touch.depth);
  // Any direction along the surface.
  const SbVec3d other = std::fabs(touch.normal[0]) < 0.7 ? SbVec3d(1.0, 0.0, 0.0) : SbVec3d(0.0, 1.0, 0.0);
  SbVec3d direction = touch.normal.cross(other);
  (void) direction.normalize();
  contact->frictionDirection = SbVec3f(direction);
}

#ifdef HAVE_X3D_PHYSICS

static const double STEP = 1.0 / 120.0;
static const double LONGEST = 0.25;
static const double LARGEST = 1e9;   // for places
static const double FASTEST = 1e6;
static const double STRONGEST = 1e15;

// All which exist, to find the bodies of collidable objects.
static std::vector<SoX3DRigidBodyCollection *> * collections = NULL;

static SbVec3d
to_vector(const dReal * v)
{
  return SbVec3d(v[0], v[1], v[2]);
}

static SbVec3d
rotate(const SbDPRotation & rotation, const SbVec3d & v)
{
  SbVec3d result;
  rotation.multVec(v, result);
  return result;
}

static SbDPRotation
to_rotation(const SbRotation & rotation)
{
  const float * q = rotation.getValue();
  return so_x3d_limit(SbDPRotation(q[0], q[1], q[2], q[3]));
}

static SbVec3d
get_axis(const SbVec3f & value, const SbVec3d & otherwise)
{
  SbVec3d axis = so_x3d_limit(SbVec3d(value), LARGEST);
  if (!(axis.length() > 1e-9)) return otherwise;
  (void) axis.normalize();
  return axis;
}

// Removes the part along the other axis.
static SbVec3d
make_perpendicular(const SbVec3d & axis, const SbVec3d & other)
{
  SbVec3d result = axis - other * axis.dot(other);
  if (result.length() < 1e-3) {
    result = other.cross(std::fabs(other[0]) < 0.7 ? SbVec3d(1.0, 0.0, 0.0) : SbVec3d(0.0, 1.0, 0.0));
  }
  (void) result.normalize();
  return result;
}

// How two surfaces behave.
struct Surface {
  template <class Node> void set(const Node * node, const SbVec2f & slip) {
    this->values = dSurfaceParameters();
    this->values.mode = dContactApprox1;
    this->userdirection = FALSE;
    const SbVec2f friction = node->frictionCoefficients.getValue(), speed = node->surfaceSpeed.getValue();
    for (int i = 0; i < node->appliedParameters.getNum(); i++) {
      std::string name = node->appliedParameters[i].getString();
      std::replace(name.begin(), name.end(), '_', '-'); // both are common
      if (name == "BOUNCE") {
        this->values.mode |= dContactBounce;
        this->values.bounce = dReal(so_x3d_limit(node->bounce.getValue(), 0.0, 1.0, 0.0));
        this->values.bounce_vel = dReal(so_x3d_limit(node->minBounceSpeed.getValue(), 0.0, FASTEST, 0.0));
      }
      else if (name == "USER-FRICTION") this->userdirection = TRUE;
      else if (name == "FRICTION-COEFFICIENT-2") {
        this->values.mode |= dContactMu2;
        this->values.mu = dReal(so_x3d_limit(friction[0], 0.0, LARGEST, 0.0));
        this->values.mu2 = dReal(so_x3d_limit(friction[1], 0.0, LARGEST, 0.0));
      }
      else if (name == "ERROR-REDUCTION") {
        this->values.mode |= dContactSoftERP;
        this->values.soft_erp = dReal(so_x3d_limit(node->softnessErrorCorrection.getValue(), 0.0, 1.0, 0.0));
      }
      else if (name == "CONSTANT-FORCE") {
        this->values.mode |= dContactSoftCFM;
        this->values.soft_cfm = dReal(so_x3d_limit(node->softnessConstantForceMix.getValue(), 0.0, 1.0, 0.0));
      }
      else if (name == "SPEED-1") {
        this->values.mode |= dContactMotion1;
        this->values.motion1 = dReal(so_x3d_limit(speed[0], -FASTEST, FASTEST, 0.0));
      }
      else if (name == "SPEED-2") {
        this->values.mode |= dContactMotion2;
        this->values.motion2 = dReal(so_x3d_limit(speed[1], -FASTEST, FASTEST, 0.0));
      }
      else if (name == "SLIP-1") {
        this->values.mode |= dContactSlip1;
        this->values.slip1 = dReal(so_x3d_limit(slip[0], 0.0, LARGEST, 0.0));
      }
      else if (name == "SLIP-2") {
        this->values.mode |= dContactSlip2;
        this->values.slip2 = dReal(so_x3d_limit(slip[1], 0.0, LARGEST, 0.0));
      }
    }
  }

  dSurfaceParameters values;
  SbBool userdirection;
};

struct Body {
  Body(SoX3DRigidBody * rigidbody)
    : node(rigidbody), id(0), index(-1), ode(NULL), dynamic(FALSE), moved(FALSE), center(0.0, 0.0, 0.0), damping(0.0),
        angulardamping(0.0), radius(1.0),
      rests(FALSE), restspeed(0.0), restangularspeed(0.0), resttime(0.0), slowtime(0.0) {
    this->node->ref();
  }
  ~Body() {
    if (this->ode) dBodyDestroy(this->ode);
    this->node->unref();
  }

  void setPlace(const SoX3DPlace & where) {
    this->place = where;
    if (!this->ode) return;
    const SbVec3d position = where.move(this->center);
    dQuaternion q;
    so_x3d_to_ode(where.rotation, q);
    dBodySetPosition(this->ode, dReal(position[0]), dReal(position[1]), dReal(position[2]));
    dBodySetQuaternion(this->ode, q);
  }
  void getPlace(void) {
    const dReal * q = dBodyGetQuaternion(this->ode);
    this->place.rotation = SbDPRotation(q[1], q[2], q[3], q[0]);
    this->place.position = to_vector(dBodyGetPosition(this->ode)) - rotate(this->place.rotation, this->center);
  }
  // Something which rests needs no body for its contacts.
  dBodyID getContactBody(void) const { return this->dynamic || this->moved ? this->ode : NULL; }
  SbBool isAwake(void) const { return this->dynamic && dBodyIsEnabled(this->ode); }

  SoX3DRigidBody * node;
  SbUniqueId id; // when it was used last
  int index;
  dBodyID ode;   // or NULL if it is not enabled
  SbBool dynamic, moved;
  SbVec3d center; // of mass
  SoX3DPlace place, target; // the target is for those which are only moved by others
  SbVec3d force, torque;
  double damping, angulardamping;
  double radius; // the square of the one of a ring with this inertia

  // The library does not do this for bodies which touch nothing.
  SbBool rests;
  double restspeed, restangularspeed, resttime, slowtime;

  // The values of the fields which have been used or sent.
  SbVec3f position, velocity, angularvelocity;
  SbRotation orientation;
};

struct Joint {
  Joint(SoX3DRigidJointNode * joint) : node(joint), ode(NULL), body1(NULL), body2(NULL), hidden(NULL), used(FALSE) { this->node->ref(); }
  ~Joint() {
    this->clear();
    this->node->unref();
  }
  void clear(void) {
    if (this->ode) dJointDestroy(this->ode);
    if (this->hidden) dBodyDestroy(this->hidden);
    this->ode = NULL;
    this->hidden = NULL;
    this->used = FALSE;
  }

  SoX3DRigidJointNode * node;
  dJointID ode;
  Body * body1;    // or NULL
  Body * body2;
  dBodyID hidden;  // the world
  SbBool used;
  SbVec3f anchor, axis1, axis2, axis3; // from the fields
  SbVec3d local[3]; // the axes of a motor
  double angles[3];
};

class SoX3DRigidBodies::World {
public:
  World(void) : seed(0), rest(0.0) {
    dInitODE2(0);
    dAllocateODEDataForThread(dAllocateMaskAll);
    this->ode = dWorldCreate();
    this->group = dJointGroupCreate(0);
  }
  ~World() {
    this->joints.clear();
    this->bodies.clear();
    if (!this->ode) return;
    dJointGroupDestroy(this->group);
    dWorldDestroy(this->ode);
    dCloseODE();
  }

  // After a failure in the library.
  void abandon(void) {
    for (auto & joint : this->joints) if (joint.second) joint.second->ode = NULL, joint.second->hidden = NULL;
    for (auto & body : this->bodies) if (body.second) body.second->ode = NULL;
    this->ode = NULL;
  }
  SbBool advance(const SoX3DRigidBodyCollection * collection, const double time, const std::vector<SoNode *> & contacts);
  void setValues(const SoX3DRigidBodyCollection * collection);
  void updateBodies(const SoX3DRigidBodyCollection * collection);
  void updateBody(Body * body, const SoX3DRigidBodyCollection * collection);
  void setMass(Body * body);
  void updateJoints(const SoX3DRigidBodyCollection * collection);
  void updateJoint(Joint * joint, Body * body1, Body * body2);
  void createJoint(Joint * joint);
  void placeGeometry(void);
  void step(const SoX3DRigidBodyCollection * collection, const std::vector<SoNode *> & contacts, const SbBool collide);
  void addContact(const Surface & surface, const SbVec3d & position, const SbVec3d & normal, const double depth,
                  const SbVec3d & direction, Body * body1, Body * body2);
  double getLeastCorrection(void) const {
    dVector3 gravity;
    dWorldGetGravity(this->ode, gravity);
    return SbMax(0.1, 0.05 * to_vector(gravity).length());
  }
  double limitDepth(const Surface & surface, const SbVec3d & position, const SbVec3d & normal, const double depth, const Body * body1,
                    const Body * body2) const;
  void sendBodies(void);
  void sendJoints(void);

  Body * find(SoNode * node) const {
    const auto it = this->bodies.find(node);
    return it == this->bodies.end() ? NULL : it->second.get();
  }

  dWorldID ode;
  dJointGroupID group;
  unsigned long seed;
  double rest; // the time for which there was no step yet
  int numcontacts;
  std::map<SoNode *, std::unique_ptr<Body> > bodies;
  std::map<SoNode *, std::unique_ptr<Joint> > joints;
  std::vector<Body *> order;
  std::vector<Joint *> jointorder;
  SoX3DCollisionDetector detector;
  SoX3DCollisionDetector::Pairs connected;
  Surface surface;
  std::vector<SoX3DTouch> touches;

  // A contact from a node, in the coordinate systems of the bodies.
  struct Given {
    Body * bodies[2];
    SbVec3d points[2];
    SbVec3d position, normal, direction;
    double depth;
    Surface surface;
  };
  std::vector<Given> given;
};

void
SoX3DRigidBodies::World::setValues(const SoX3DRigidBodyCollection * collection)
{
  const SbVec3d gravity = so_x3d_limit(SbVec3d(collection->gravity.getValue()), FASTEST);
  dVector3 previous;
  dWorldGetGravity(this->ode, previous);
  if (gravity != to_vector(previous)) {
    dWorldSetGravity(this->ode, dReal(gravity[0]), dReal(gravity[1]), dReal(gravity[2]));
    for (Body * body : this->order) if (body->ode) dBodyEnable(body->ode);
  }
  dWorldSetERP(this->ode, dReal(so_x3d_limit(collection->errorCorrection.getValue(), 0.0, 1.0, 0.8)));
  // Without any, there can be a division by zero.
  dWorldSetCFM(this->ode, dReal(so_x3d_limit(collection->constantForceMix.getValue(), 1e-10, 1.0, 1e-4)));
  const float speed = collection->maxCorrectionSpeed.getValue();
  dWorldSetContactMaxCorrectingVel(this->ode, speed >= 0.0f ? dReal(speed) : dInfinity);
  dWorldSetContactSurfaceLayer(this->ode, dReal(so_x3d_limit(collection->contactSurfaceThickness.getValue(), 0.0, LARGEST, 0.0)));
  dWorldSetQuickStepNumIterations(this->ode, SbClamp(int(collection->iterations.getValue()), 1, 1000));
}

void
SoX3DRigidBodies::World::setMass(Body * body)
{
  const SoX3DRigidBody * node = body->node;
  const double m = so_x3d_limit(node->mass.getValue(), 1e-9, 1e12, 1.0);
  double t[6] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 }; // 11 22 33 12 13 23
  const SoNode * model = node->massDensityModel.getValue();
  if (model && model->isOfType(SoX3DSphere::getClassTypeId())) {
    const double r = so_x3d_limit(static_cast<const SoX3DSphere *>(model)->radius.getValue(), 1e-4, LARGEST, 1.0);
    t[0] = t[1] = t[2] = 0.4 * m * r * r;
  }
  else if (model && model->isOfType(SoX3DBox::getClassTypeId())) {
    const SbVec3f size = static_cast<const SoX3DBox *>(model)->size.getValue();
    double s[3];
    for (int i = 0; i < 3; i++) s[i] = std::pow(so_x3d_limit(size[i], 1e-4, LARGEST, 1.0), 2.0);
    for (int i = 0; i < 3; i++) t[i] = m / 12.0 * (s[(i + 1) % 3] + s[(i + 2) % 3]);
  }
  else if (model && model->isOfType(SoX3DCone::getClassTypeId())) {
    const SoX3DCone * cone = static_cast<const SoX3DCone *>(model);
    const double r = so_x3d_limit(cone->bottomRadius.getValue(), 1e-4, LARGEST, 1.0), h = so_x3d_limit(cone->height.getValue(), 1e-4,
                                                            LARGEST, 1.0);
    t[0] = t[2] = m * (0.15 * r * r + 0.0375 * h * h);
    t[1] = 0.3 * m * r * r;
  }
  else {
    const SbMatrix3f & inertia = node->inertia.getValue();
    for (int i = 0; i < 3; i++) t[i] = so_x3d_limit(inertia[i][i], 0.0, STRONGEST, 0.0);
    t[3] = so_x3d_limit(inertia[0][1], -STRONGEST, STRONGEST, 0.0);
    t[4] = so_x3d_limit(inertia[0][2], -STRONGEST, STRONGEST, 0.0);
    t[5] = so_x3d_limit(inertia[1][2], -STRONGEST, STRONGEST, 0.0);
  }
  // It must be positive definite.
  const double minor = t[0] * t[1] - t[3] * t[3];
  const double determinant = t[2] * minor - t[0] * t[5] * t[5] - t[1] * t[4] * t[4] + 2.0 * t[3] * t[4] * t[5];
  const double smallest = 1e-9;
  if (!(t[0] > 0.0 && t[1] > 0.0 && t[2] > 0.0 && minor > smallest * t[0] * t[1] && determinant > smallest * t[0] * t[1] * t[2])) {
    t[0] = t[1] = t[2] = 0.4 * m;
    t[3] = t[4] = t[5] = 0.0;
  }
  dMass mass;
  dMassSetParameters(&mass, dReal(m), 0, 0, 0, dReal(t[0]), dReal(t[1]), dReal(t[2]), dReal(t[3]), dReal(t[4]), dReal(t[5]));
  dBodySetMass(body->ode, &mass);

  // Damping must not turn the motion around.
  const SbBool damp = node->autoDamp.getValue();
  body->damping = damp ? so_x3d_limit(node->linearDampingFactor.getValue(), 0.0, m / STEP, 0.0) : 0.0;
  const double least = SbMin(t[0], SbMin(t[1], t[2]));
  body->radius = least / m;
  body->angulardamping = damp ? so_x3d_limit(node->angularDampingFactor.getValue(), 0.0, 0.5 * least / STEP, 0.0) : 0.0;
}

static SbVec3d
get_sum(const SoMFVec3f & field)
{
  SbVec3d sum(0.0, 0.0, 0.0);
  for (int i = 0; i < field.getNum(); i++) sum += so_x3d_limit(SbVec3d(field[i]), STRONGEST);
  return so_x3d_limit(sum, STRONGEST);
}

void
SoX3DRigidBodies::World::updateBody(Body * body, const SoX3DRigidBodyCollection * collection)
{
  SoX3DRigidBody * node = body->node;
  const SbVec3f position = node->position.getValue(), velocity = node->linearVelocity.getValue(),
      angularvelocity = node->angularVelocity.getValue();
  const SbRotation orientation = node->orientation.getValue();
  const SbBool first = body->id == 0;
  const SbBool changed = first || node->getNodeId() != body->id;

  if (changed) {
    const SbBool enabled = node->enabled.getValue(), dynamic = enabled && !node->fixed.getValue();
    SbBool created = FALSE;
    if (!enabled && body->ode) {
      for (Joint * joint : this->jointorder) if (joint->body1 == body || joint->body2 == body) joint->clear();
      dBodyDestroy(body->ode);
      body->ode = NULL;
    }
    else if (enabled && !body->ode) {
      body->ode = dBodyCreate(this->ode);
      created = TRUE;
    }
    const SbVec3d center = so_x3d_limit(SbVec3d(node->centerOfMass.getValue()), LARGEST);
    const SbBool newplace = first || position != body->position || orientation != body->orientation;
    SoX3DPlace place = body->place;
    if (first || position != body->position) place.position = so_x3d_limit(SbVec3d(position), LARGEST);
    if (first || orientation != body->orientation) place.rotation = to_rotation(orientation);
    if (body->ode) {
      if (dynamic) {
        this->setMass(body);
        if (!body->dynamic || created || first) dBodySetDynamic(body->ode);
      }
      else dBodySetKinematic(body->ode);
    }
    if (body->ode && !dynamic && !created && !first && !body->dynamic) {
      // It gets there during the next steps, and takes others with it.
      if (newplace) body->target = place;
      body->moved = body->moved || newplace;
      if (center != body->center) {
        body->center = center;
        body->setPlace(body->place);
      }
    }
    else {
      if (created || newplace || center != body->center || dynamic != body->dynamic) {
        body->center = center;
        body->setPlace(place);
      }
      body->target = place;
      body->moved = FALSE;
    }
    if (dynamic) {
      if (created || !body->dynamic || velocity != body->velocity) {
        const SbVec3d v = so_x3d_limit(SbVec3d(velocity), FASTEST);
        dBodySetLinearVel(body->ode, dReal(v[0]), dReal(v[1]), dReal(v[2]));
      }
      if (created || !body->dynamic || angularvelocity != body->angularvelocity) {
        const SbVec3d v = so_x3d_limit(SbVec3d(angularvelocity), FASTEST);
        dBodySetAngularVel(body->ode, dReal(v[0]), dReal(v[1]), dReal(v[2]));
      }
      dBodySetGravityMode(body->ode, node->useGlobalGravity.getValue());
      const SbVec3d axis = get_axis(node->finiteRotationAxis.getValue(), SbVec3d(0.0, 0.0, 0.0));
      dBodySetFiniteRotationMode(body->ode, node->useFiniteRotation.getValue() ? 1 : 0);
      dBodySetFiniteRotationAxis(body->ode, dReal(axis[0]), dReal(axis[1]), dReal(axis[2]));
      dBodySetMaxAngularSpeed(body->ode, dReal(FASTEST));
      dBodyEnable(body->ode);
      body->slowtime = 0.0;
    }
    else if (body->ode) {
      dBodySetLinearVel(body->ode, 0, 0, 0);
      dBodySetAngularVel(body->ode, 0, 0, 0);
    }
    body->dynamic = dynamic;
    body->force = get_sum(node->forces);
    body->torque = get_sum(node->torques);
    body->position = position;
    body->orientation = orientation;
    body->velocity = velocity;
    body->angularvelocity = angularvelocity;
  }

  if (body->dynamic) {
    const SbBool own = node->autoDisable.getValue();
    const float speed = own ? node->disableLinearSpeed.getValue() : collection->disableLinearSpeed.getValue();
    const float angularspeed = own ? node->disableAngularSpeed.getValue() : collection->disableAngularSpeed.getValue();
    const float time = own ? node->disableTime.getValue() : collection->disableTime.getValue();
    body->rests = (own || collection->autoDisable.getValue()) && (speed > 0.0f || angularspeed > 0.0f);
    body->restspeed = speed > 0.0f ? speed : LARGEST;
    body->restangularspeed = angularspeed > 0.0f ? angularspeed : LARGEST;
    // With a time of 0, it would never start to fall.
    body->resttime = so_x3d_limit(time, 10.0 * STEP, LARGEST, 0.0);
    if (!body->rests) dBodyEnable(body->ode);
  }
}

void
SoX3DRigidBodies::World::updateBodies(const SoX3DRigidBodyCollection * collection)
{
  this->order.clear();
  for (auto & body : this->bodies) body.second->index = -1;
  for (int i = 0; i < collection->bodies.getNum(); i++) {
    SoNode * node = collection->bodies[i];
    if (!node || !node->isOfType(SoX3DRigidBody::getClassTypeId())) continue;
    std::unique_ptr<Body> & body = this->bodies[node];
    if (!body) body.reset(new Body(static_cast<SoX3DRigidBody *>(node)));
    if (body->index >= 0) continue;
    body->index = int(this->order.size());
    this->order.push_back(body.get());
  }
  SbBool removed = FALSE;
  for (auto it = this->bodies.begin(); it != this->bodies.end(); ) {
    Body * body = it->second.get();
    if (body->index >= 0) ++it;
    else {
      for (Joint * joint : this->jointorder) if (joint->body1 == body || joint->body2 == body) joint->clear();
      this->bodies.erase(it++);
      removed = TRUE;
    }
  }
  for (Body * body : this->order) {
    this->updateBody(body, collection);
    if (body->moved) removed = TRUE;
  }
  // Something may have rested on it.
  if (removed) for (Body * body : this->order) if (body->ode) dBodyEnable(body->ode);
}

static void
get_axes(const SoX3DRigidJointNode * node, SbVec3f & anchor, SbVec3f & axis1, SbVec3f & axis2, SbVec3f & axis3)
{
  const SbVec3f zero(0.0f, 0.0f, 0.0f);
  anchor = axis1 = axis2 = axis3 = zero;
  if (node->isOfType(SoX3DBallJoint::getClassTypeId())) anchor = static_cast<const SoX3DBallJoint *>(node)->anchorPoint.getValue();
  else if (node->isOfType(SoX3DSingleAxisHingeJoint::getClassTypeId())) {
    const SoX3DSingleAxisHingeJoint * joint = static_cast<const SoX3DSingleAxisHingeJoint *>(node);
    anchor = joint->anchorPoint.getValue();
    axis1 = joint->axis.getValue();
  }
  else if (node->isOfType(SoX3DDoubleAxisHingeJoint::getClassTypeId())) {
    const SoX3DDoubleAxisHingeJoint * joint = static_cast<const SoX3DDoubleAxisHingeJoint *>(node);
    anchor = joint->anchorPoint.getValue();
    axis1 = joint->axis1.getValue();
    axis2 = joint->axis2.getValue();
  }
  else if (node->isOfType(SoX3DUniversalJoint::getClassTypeId())) {
    const SoX3DUniversalJoint * joint = static_cast<const SoX3DUniversalJoint *>(node);
    anchor = joint->anchorPoint.getValue();
    axis1 = joint->axis1.getValue();
    axis2 = joint->axis2.getValue();
  }
  else if (node->isOfType(SoX3DSliderJoint::getClassTypeId())) axis1 = static_cast<const SoX3DSliderJoint *>(node)->axis.getValue();
  else if (node->isOfType(SoX3DMotorJoint::getClassTypeId())) {
    const SoX3DMotorJoint * joint = static_cast<const SoX3DMotorJoint *>(node);
    axis1 = joint->motor1Axis.getValue();
    axis2 = joint->motor2Axis.getValue();
    axis3 = joint->motor3Axis.getValue();
  }
}

void
SoX3DRigidBodies::World::createJoint(Joint * joint)
{
  const SoX3DRigidJointNode * node = joint->node;
  joint->used = TRUE;
  const SbVec3d zero(0.0, 0.0, 0.0);
  if (node->isOfType(SoX3DMotorJoint::getClassTypeId())) {
    const SbVec3f * const axes[3] = { &joint->axis1, &joint->axis2, &joint->axis3 };
    const Body * const frames[3] = { NULL, joint->body1, joint->body2 };
    for (int i = 0; i < 3; i++) {
      const SbVec3d axis = get_axis(*axes[i], zero);
      joint->local[i] = frames[i] ? rotate(frames[i]->place.rotation.inverse(), axis) : axis;
      joint->angles[i] = 0.0;
    }
    return;
  }

  // Some joints of the library need two bodies.
  dBodyID bodies[2] = { joint->body1 ? joint->body1->ode : NULL, joint->body2 ? joint->body2->ode : NULL };
  for (int i = 0; i < 2; i++) {
    if (bodies[i]) continue;
    joint->hidden = bodies[i] = dBodyCreate(this->ode);
    dBodySetKinematic(bodies[i]);
  }
  const SbVec3d anchor = so_x3d_limit(SbVec3d(joint->anchor), LARGEST);
  const SbVec3d axis1 = get_axis(joint->axis1, SbVec3d(1.0, 0.0, 0.0));
  if (node->isOfType(SoX3DBallJoint::getClassTypeId())) {
    joint->ode = dJointCreateBall(this->ode, 0);
    dJointAttach(joint->ode, bodies[0], bodies[1]);
    dJointSetBallAnchor(joint->ode, dReal(anchor[0]), dReal(anchor[1]), dReal(anchor[2]));
  }
  else if (node->isOfType(SoX3DSingleAxisHingeJoint::getClassTypeId())) {
    joint->ode = dJointCreateHinge(this->ode, 0);
    dJointAttach(joint->ode, bodies[0], bodies[1]);
    dJointSetHingeAnchor(joint->ode, dReal(anchor[0]), dReal(anchor[1]), dReal(anchor[2]));
    dJointSetHingeAxis(joint->ode, dReal(axis1[0]), dReal(axis1[1]), dReal(axis1[2]));
  }
  else if (node->isOfType(SoX3DDoubleAxisHingeJoint::getClassTypeId())) {
    SbVec3d axis2 = get_axis(joint->axis2, make_perpendicular(SbVec3d(0.0, 1.0, 0.0), axis1));
    if (axis1.cross(axis2).length() < 1e-3) axis2 = make_perpendicular(axis2, axis1);
    joint->ode = dJointCreateHinge2(this->ode, 0);
    dJointAttach(joint->ode, bodies[0], bodies[1]);
    dJointSetHinge2Anchor(joint->ode, dReal(anchor[0]), dReal(anchor[1]), dReal(anchor[2]));
    const dVector3 a1 = { dReal(axis1[0]), dReal(axis1[1]), dReal(axis1[2]), 0 }, a2 = { dReal(axis2[0]), dReal(axis2[1]),
                                                            dReal(axis2[2]), 0 };
    dJointSetHinge2Axes(joint->ode, a1, a2);
  }
  else if (node->isOfType(SoX3DUniversalJoint::getClassTypeId())) {
    const SbVec3d axis2 = make_perpendicular(get_axis(joint->axis2, SbVec3d(0.0, 1.0, 0.0)), axis1);
    joint->ode = dJointCreateUniversal(this->ode, 0);
    dJointAttach(joint->ode, bodies[0], bodies[1]);
    dJointSetUniversalAnchor(joint->ode, dReal(anchor[0]), dReal(anchor[1]), dReal(anchor[2]));
    dJointSetUniversalAxis1(joint->ode, dReal(axis1[0]), dReal(axis1[1]), dReal(axis1[2]));
    dJointSetUniversalAxis2(joint->ode, dReal(axis2[0]), dReal(axis2[1]), dReal(axis2[2]));
  }
  else if (node->isOfType(SoX3DSliderJoint::getClassTypeId())) {
    // The position is that of the first body along the axis, relative to the second one.
    // Use the direction in which this means that they are farther from each other.
    double side = joint->body1 ? 1.0 : -1.0;
    if (joint->body1 && joint->body2) side = (joint->body1->place.position - joint->body2->place.position).dot(axis1) > 1e-6 ? 1.0 : -1.0;
    joint->ode = dJointCreateSlider(this->ode, 0);
    dJointAttach(joint->ode, bodies[0], bodies[1]);
    dJointSetSliderAxis(joint->ode, dReal(side * axis1[0]), dReal(side * axis1[1]), dReal(side * axis1[2]));
  }
}

void
SoX3DRigidBodies::World::updateJoint(Joint * joint, Body * body1, Body * body2)
{
  const SoX3DRigidJointNode * node = joint->node;
  SbVec3f anchor, axis1, axis2, axis3;
  get_axes(node, anchor, axis1, axis2, axis3);
  if (joint->used && (body1 != joint->body1 || body2 != joint->body2 || anchor != joint->anchor || axis1 != joint->axis1 || axis2 != joint->axis2 ||
                      axis3 != joint->axis3)) joint->clear();
  if (!joint->used) {
    joint->body1 = body1;
    joint->body2 = body2;
    joint->anchor = anchor;
    joint->axis1 = axis1;
    joint->axis2 = axis2;
    joint->axis3 = axis3;
    this->createJoint(joint);
    if (body1) dBodyEnable(body1->ode);
    if (body2) dBodyEnable(body2->ode);
  }
  if (!joint->ode) return;

  const auto erp = [](const float value) { return dReal(so_x3d_limit(value, 0.0, 1.0, 0.8)); };
  const auto bounce = [](const float value) { return dReal(so_x3d_limit(value, 0.0, 1.0, 0.0)); };
  // The largest and smallest values in files are often not exact.
  const auto low = [](const float value) { return value > -3.1415f ? dReal(so_x3d_limit(value, -M_PI, M_PI, 0.0)) : -dInfinity; };
  const auto high = [](const float value) { return value < 3.1415f ? dReal(so_x3d_limit(value, -M_PI, M_PI, 0.0)) : dInfinity; };
  if (node->isOfType(SoX3DSingleAxisHingeJoint::getClassTypeId())) {
    const SoX3DSingleAxisHingeJoint * hinge = static_cast<const SoX3DSingleAxisHingeJoint *>(node);
    dJointSetHingeParam(joint->ode, dParamLoStop, low(hinge->minAngle.getValue()));
    dJointSetHingeParam(joint->ode, dParamHiStop, high(hinge->maxAngle.getValue()));
    dJointSetHingeParam(joint->ode, dParamBounce, bounce(hinge->stopBounce.getValue()));
  }
  else if (node->isOfType(SoX3DDoubleAxisHingeJoint::getClassTypeId())) {
    const SoX3DDoubleAxisHingeJoint * hinge = static_cast<const SoX3DDoubleAxisHingeJoint *>(node);
    dJointSetHinge2Param(joint->ode, dParamLoStop, low(hinge->minAngle1.getValue()));
    dJointSetHinge2Param(joint->ode, dParamHiStop, high(hinge->maxAngle1.getValue()));
    dJointSetHinge2Param(joint->ode, dParamBounce, bounce(hinge->stopBounce1.getValue()));
    dJointSetHinge2Param(joint->ode, dParamStopCFM, dReal(so_x3d_limit(hinge->stopConstantForceMix1.getValue(), 0.0, LARGEST, 0.0)));
    dJointSetHinge2Param(joint->ode, dParamSuspensionERP, erp(hinge->suspensionErrorCorrection.getValue()));
    dJointSetHinge2Param(joint->ode, dParamSuspensionCFM, dReal(so_x3d_limit(hinge->suspensionForce.getValue(), 0.0, LARGEST, 0.0)));
    dJointSetHinge2Param(joint->ode, dParamVel, dReal(so_x3d_limit(hinge->desiredAngularVelocity1.getValue(), -FASTEST, FASTEST, 0.0)));
    dJointSetHinge2Param(joint->ode, dParamFMax, dReal(so_x3d_limit(std::fabs(hinge->maxTorque1.getValue()), 0.0, STRONGEST, 0.0)));
    dJointSetHinge2Param(joint->ode, dParamVel2, dReal(so_x3d_limit(hinge->desiredAngularVelocity2.getValue(), -FASTEST, FASTEST, 0.0)));
    dJointSetHinge2Param(joint->ode, dParamFMax2, dReal(so_x3d_limit(std::fabs(hinge->maxTorque2.getValue()), 0.0, STRONGEST, 0.0)));
  }
  else if (node->isOfType(SoX3DSliderJoint::getClassTypeId())) {
    const SoX3DSliderJoint * slider = static_cast<const SoX3DSliderJoint *>(node);
    const float least = slider->minSeparation.getValue(), most = slider->maxSeparation.getValue();
    const SbBool stops = least <= most;
    dJointSetSliderParam(joint->ode, dParamLoStop, stops ? dReal(so_x3d_limit(least, -LARGEST, LARGEST, 0.0)) : -dInfinity);
    dJointSetSliderParam(joint->ode, dParamHiStop, stops ? dReal(so_x3d_limit(most, -LARGEST, LARGEST, 0.0)) : dInfinity);
    dJointSetSliderParam(joint->ode, dParamBounce, bounce(slider->stopBounce.getValue()));
  }
}

void
SoX3DRigidBodies::World::updateJoints(const SoX3DRigidBodyCollection * collection)
{
  std::set<SoNode *> found;
  this->jointorder.clear();
  this->connected.clear();
  for (int i = 0; i < collection->joints.getNum(); i++) {
    SoNode * node = collection->joints[i];
    if (!node || !node->isOfType(SoX3DRigidJointNode::getClassTypeId()) || !found.insert(node).second) continue;
    SoX3DRigidJointNode * jointnode = static_cast<SoX3DRigidJointNode *>(node);
    std::unique_ptr<Joint> & joint = this->joints[node];
    if (!joint) joint.reset(new Joint(jointnode));
    this->jointorder.push_back(joint.get());

    // The bodies must be in the collection too, and one of them must be able to move.
    SoNode * nodes[2] = { jointnode->body1.getValue(), jointnode->body2.getValue() };
    Body * two[2] = { NULL, NULL };
    SbBool ok = nodes[0] != nodes[1], moving = FALSE;
    for (int j = 0; j < 2 && ok; j++) {
      if (!nodes[j]) continue;
      two[j] = this->find(nodes[j]);
      ok = two[j] && two[j]->ode;
      if (ok && two[j]->dynamic) moving = TRUE;
    }
    if (!ok || !moving) {
      joint->clear();
      continue;
    }
    this->updateJoint(joint.get(), two[0], two[1]);
    if (two[0] && two[1] && !node->isOfType(SoX3DMotorJoint::getClassTypeId())) this->connected.insert(std::minmax(two[0]->index,
                                                            two[1]->index));
  }
  for (auto it = this->joints.begin(); it != this->joints.end(); ) {
    if (found.count(it->first)) ++it;
    else {
      const Joint * joint = it->second.get();
      if (joint->used && joint->body1) dBodyEnable(joint->body1->ode);
      if (joint->used && joint->body2) dBodyEnable(joint->body2->ode);
      this->joints.erase(it++);
    }
  }
}

// The objects get the places of the bodies.
void
SoX3DRigidBodies::World::placeGeometry(void)
{
  for (Body * body : this->order) {
    const SbVec3f position = body->node->position.getValue();
    const SbRotation orientation = body->node->orientation.getValue();
    const SoMFNode & geometry = body->node->geometry;
    for (int i = 0; i < geometry.getNum(); i++) {
      SoNode * node = geometry[i];
      if (!node || !node->isOfType(SoX3DNBodyCollidableNode::getClassTypeId())) continue;
      SoX3DNBodyCollidableNode * collidable = static_cast<SoX3DNBodyCollidableNode *>(node);
      if (collidable->translation.getValue() != position &&
          SoX3DEvents::canSend(&collidable->translation)) collidable->translation = position;
      if (collidable->rotation.getValue() != orientation && SoX3DEvents::canSend(&collidable->rotation)) collidable->rotation = orientation;
    }
  }
}

// The library moves bodies apart by changing their speeds, and they keep these afterwards. Without a limit, a
// body jumps after it has hit something, even if it should not bounce at all.
double
SoX3DRigidBodies::World::limitDepth(const Surface & how, const SbVec3d & position, const SbVec3d & normal, const double depth,
                                    const Body * body1, const Body * body2) const
{
  if (dWorldGetContactMaxCorrectingVel(this->ode) < dInfinity) return depth; // the author has set one
  const double correction = (how.values.mode & dContactSoftERP) ? how.values.soft_erp : dWorldGetERP(this->ode);
  if (!(correction > 0.0)) return depth;
  SbVec3d speed(0.0, 0.0, 0.0);
  const Body * const bodies[2] = { body1, body2 };
  for (int i = 0; i < 2; i++) {
    const dBodyID body = bodies[i] ? bodies[i]->getContactBody() : NULL;
    if (!body) continue;
    dVector3 v;
    dBodyGetPointVel(body, dReal(position[0]), dReal(position[1]), dReal(position[2]), v);
    speed += to_vector(v) * (i == 0 ? -1.0 : 1.0);
  }
  const double apart = speed.dot(normal);
  double most = SbMin(this->getLeastCorrection(), 10.0 * depth);
  if (apart > 0.0) most = SbMax(most, apart);
  else if ((how.values.mode & dContactBounce) && -apart > how.values.bounce_vel) most = SbMax(most, -apart * how.values.bounce);
  return SbMin(depth, dWorldGetContactSurfaceLayer(this->ode) + most * STEP / correction);
}

// The normal is from the first body to the second one.
void
SoX3DRigidBodies::World::addContact(const Surface & how, const SbVec3d & position, const SbVec3d & normal, const double depth,
                                    const SbVec3d & direction,
                                    Body * body1, Body * body2)
{
  if ((!body1 || !body1->dynamic) && (!body2 || !body2->dynamic)) return;
  if (this->numcontacts >= SoX3DCollisionDetector::MAXIMUM) return;
  this->numcontacts++;
  dContact contact = dContact();
  contact.surface = how.values;
  for (int i = 0; i < 3; i++) {
    contact.geom.pos[i] = dReal(position[i]);
    contact.geom.normal[i] = dReal(-normal[i]);
  }
  contact.geom.depth = dReal(this->limitDepth(how, position, normal, depth, body1, body2));
  if (how.userdirection) {
    const SbVec3d along = direction - normal * direction.dot(normal);
    const double length = along.length();
    if (length > 1e-6) {
      contact.surface.mode |= dContactFDir1;
      for (int i = 0; i < 3; i++) contact.fdir1[i] = dReal(along[i] / length);
    }
  }
  dJointAttach(dJointCreateContact(this->ode, this->group, &contact), body1 ? body1->getContactBody() : NULL,
               body2 ? body2->getContactBody() : NULL);
}

static void
add_torque(const Body * body, const SbVec3d & torque)
{
  if (body && body->isAwake()) dBodyAddTorque(body->ode, dReal(torque[0]), dReal(torque[1]), dReal(torque[2]));
}

static SbVec3d
get_motor_axis(const Joint * joint, const int index)
{
  const Body * frame = index == 0 ? NULL : (index == 1 ? joint->body1 : joint->body2);
  return frame ? rotate(frame->place.rotation, joint->local[index]) : joint->local[index];
}

static double
get_motor_rate(const Joint * joint, const int index)
{
  SbVec3d speed(0.0, 0.0, 0.0);
  if (joint->body1) speed += to_vector(dBodyGetAngularVel(joint->body1->ode));
  if (joint->body2) speed -= to_vector(dBodyGetAngularVel(joint->body2->ode));
  return speed.dot(get_motor_axis(joint, index));
}

// The same as limitDepth(), for the limits of joints.
static dReal
limit_stop(const double value, const double rate, const float low, const float high, const float correction, const float bounce,
           const double least)
{
  const double erp = so_x3d_limit(correction, 0.0, 1.0, 0.8);
  const double beyond = value > high ? value - high : (value < low ? low - value : 0.0);
  if (!(beyond > 0.0) || low > high) return dReal(erp);
  const double apart = value > high ? -rate : rate;
  const double most = SbMax(SbMin(least, 2.0 * beyond), apart > 0.0 ? apart : -apart * so_x3d_limit(bounce, 0.0, 1.0, 0.0));
  return dReal(SbMin(erp, most * STEP / beyond));
}

static void
limit_stops(const Joint * joint, const double least)
{
  const SoX3DRigidJointNode * node = joint->node;
  if (node->isOfType(SoX3DSingleAxisHingeJoint::getClassTypeId())) {
    const SoX3DSingleAxisHingeJoint * hinge = static_cast<const SoX3DSingleAxisHingeJoint *>(node);
    const dReal erp = limit_stop(dJointGetHingeAngle(joint->ode), dJointGetHingeAngleRate(joint->ode), hinge->minAngle.getValue(), hinge->maxAngle.getValue(),
                                 hinge->stopErrorCorrection.getValue(), hinge->stopBounce.getValue(), 0.05);
    dJointSetHingeParam(joint->ode, dParamStopERP, erp);
  }
  else if (node->isOfType(SoX3DDoubleAxisHingeJoint::getClassTypeId())) {
    const SoX3DDoubleAxisHingeJoint * hinge = static_cast<const SoX3DDoubleAxisHingeJoint *>(node);
    const dReal erp = limit_stop(dJointGetHinge2Angle1(joint->ode), dJointGetHinge2Angle1Rate(joint->ode), hinge->minAngle1.getValue(), hinge->maxAngle1.getValue(),
                                 hinge->stopErrorCorrection1.getValue(), hinge->stopBounce1.getValue(), 0.05);
    dJointSetHinge2Param(joint->ode, dParamStopERP, erp);
  }
  else if (node->isOfType(SoX3DSliderJoint::getClassTypeId())) {
    const SoX3DSliderJoint * slider = static_cast<const SoX3DSliderJoint *>(node);
    const dReal erp = limit_stop(dJointGetSliderPosition(joint->ode), dJointGetSliderPositionRate(joint->ode), slider->minSeparation.getValue(), slider->maxSeparation.getValue(),
                                 slider->stopErrorCorrection.getValue(), slider->stopBounce.getValue(), least);
    dJointSetSliderParam(joint->ode, dParamStopERP, erp);
  }
}

void
SoX3DRigidBodies::World::step(const SoX3DRigidBodyCollection * collection, const std::vector<SoNode *> & contacts, const SbBool collide)
{
  this->numcontacts = 0;
  if (collide) {
    for (SoX3DCollisionDetector::Item & item : this->detector.items) if (item.body >= 0) item.place = this->order[item.body]->place;
    this->detector.find(this->touches, TRUE, this->connected);
    for (const SoX3DTouch & touch : this->touches) {
      this->addContact(this->surface, touch.position, touch.normal, touch.depth, SbVec3d(0.0, 0.0, 0.0),
                       touch.bodies[0] < 0 ? NULL : this->order[touch.bodies[0]],
                       touch.bodies[1] < 0 ? NULL : this->order[touch.bodies[1]]);
    }
  }
  if (!contacts.empty()) {
    for (const Given & contact : this->given) {
      // The bodies may have moved apart in an earlier step.
      SbVec3d points[2];
      for (int i = 0; i < 2; i++) points[i] = contact.bodies[i] ? contact.bodies[i]->place.move(contact.points[i]) : contact.position;
      const double depth = contact.depth - (points[1] - points[0]).dot(contact.normal);
      if (depth >= 0.0) {
        this->addContact(contact.surface, (points[0] + points[1]) * 0.5, contact.normal, depth, contact.direction, contact.bodies[0],
                         contact.bodies[1]);
      }
    }
  }

  for (Body * body : this->order) {
    if (!body->isAwake()) continue;
    const SbVec3d force = body->force - to_vector(dBodyGetLinearVel(body->ode)) * body->damping;
    dBodyAddForce(body->ode, dReal(force[0]), dReal(force[1]), dReal(force[2]));
    add_torque(body, body->torque - to_vector(dBodyGetAngularVel(body->ode)) * body->angulardamping);
  }
  int numjoints = 0;
  SbBool possible = TRUE;
  for (Joint * joint : this->jointorder) {
    if (!joint->used) continue;
    if (joint->ode) {
      numjoints++;
      limit_stops(joint, this->getLeastCorrection());
      // Something very far away can not be calculated exactly.
      const Body * const bodies[2] = { joint->body1, joint->body2 };
      for (const Body * body : bodies) {
        if (!body || !body->dynamic) continue;
        const double distance = (body->place.move(body->center) - so_x3d_limit(SbVec3d(joint->anchor), LARGEST)).length();
        if (distance * distance > 1e6 * body->radius) possible = FALSE;
      }
    }
    if (joint->node->isOfType(SoX3DMotorJoint::getClassTypeId())) {
      const SoX3DMotorJoint * motor = static_cast<const SoX3DMotorJoint *>(joint->node);
      const float torques[3] = { motor->axis1Torque.getValue(), motor->axis2Torque.getValue(), motor->axis3Torque.getValue() };
      const int num = motor->autoCalc.getValue() ? 3 : SbClamp(int(motor->enabledAxes.getValue()), 0, 3);
      for (int i = 0; i < num; i++) {
        const SbVec3d torque = get_motor_axis(joint, i) * so_x3d_limit(torques[i], -STRONGEST, STRONGEST, 0.0);
        add_torque(joint->body1, torque);
        add_torque(joint->body2, -torque);
      }
    }
    else if (joint->node->isOfType(SoX3DSliderJoint::getClassTypeId())) {
      const double force = so_x3d_limit(static_cast<const SoX3DSliderJoint *>(joint->node)->sliderForce.getValue(), -STRONGEST,
                                        STRONGEST, 0.0);
      if (force != 0.0) dJointAddSliderForce(joint->ode, dReal(force));
    }
  }

  // The exact calculation is faster if there are only a few joints. Its time is proportional to the third
  // power of the number.
  const int size = this->numcontacts * 3 + numjoints * 6;
  const SbBool exact = possible && size <= (collection->preferAccuracy.getValue() ? 400 : (this->numcontacts ? 0 : 60));
  if (exact) (void) dWorldStep(this->ode, dReal(STEP));
  else (void) dWorldQuickStep(this->ode, dReal(STEP));
  dJointGroupEmpty(this->group);

  for (Body * body : this->order) {
    if (!body->ode || (!body->dynamic && !body->moved)) continue;
    const SoX3DPlace previous = body->place;
    body->getPlace();
    const double * q = body->place.rotation.getValue();
    const double sum = body->place.position.length() + to_vector(dBodyGetLinearVel(body->ode)).length() + to_vector(dBodyGetAngularVel(body->ode)).length();
    if (sum < 10.0 * LARGEST && std::isfinite(q[0] + q[1] + q[2] + q[3])) {
      if (!body->dynamic || !body->rests || !dBodyIsEnabled(body->ode)) continue;
      const SbBool slow = to_vector(dBodyGetLinearVel(body->ode)).length() <= body->restspeed &&
        to_vector(dBodyGetAngularVel(body->ode)).length() <= body->restangularspeed;
      body->slowtime = slow ? body->slowtime + STEP : 0.0;
      if (body->slowtime < body->resttime) continue;
      // The library enables it when one which moves touches it.
      dBodySetLinearVel(body->ode, 0, 0, 0);
      dBodySetAngularVel(body->ode, 0, 0, 0);
      dBodyDisable(body->ode);
      continue;
    }
    // It is not possible to continue from there.
    dBodySetLinearVel(body->ode, 0, 0, 0);
    dBodySetAngularVel(body->ode, 0, 0, 0);
    body->setPlace(previous);
  }
  for (Joint * joint : this->jointorder) {
    if (!joint->used || !joint->node->isOfType(SoX3DMotorJoint::getClassTypeId())) continue;
    for (int i = 0; i < 3; i++) joint->angles[i] = std::remainder(joint->angles[i] + STEP * get_motor_rate(joint, i), 2.0 * M_PI);
  }
}

template <class Field, class Value> static void
send(Field & field, const Value & value)
{
  if (field.getValue() != value && SoX3DEvents::canSend(&field)) field = value;
}

void
SoX3DRigidBodies::World::sendBodies(void)
{
  for (Body * body : this->order) {
    if (!body->dynamic) continue;
    SoX3DRigidBody * node = body->node;
    const double * q = body->place.rotation.getValue();
    send(node->position, SbVec3f(body->place.position));
    send(node->orientation, SbRotation(float(q[0]), float(q[1]), float(q[2]), float(q[3])));
    send(node->linearVelocity, SbVec3f(to_vector(dBodyGetLinearVel(body->ode))));
    send(node->angularVelocity, SbVec3f(to_vector(dBodyGetAngularVel(body->ode))));
  }
}

void
SoX3DRigidBodies::World::sendJoints(void)
{
  for (Joint * joint : this->jointorder) {
    if (!joint->used) continue;
    SoX3DRigidJointNode * node = joint->node;
    const SoMFString & names = node->forceOutput;
    const auto wanted = [&names](const char * name) {
      for (int i = 0; i < names.getNum(); i++) if (names[i] == name || names[i] == "ALL") return true;
      return false;
    };
    const auto sendvector = [&](SoSFVec3f & field, const char * name, void (*get)(dJointID, dReal *)) {
      if (!wanted(name)) return;
      dVector3 result;
      get(joint->ode, result);
      send(field, SbVec3f(to_vector(result)));
    };
    const auto sendfloat = [&](SoSFFloat & field, const char * name, const double value) { if (wanted(name)) send(field, float(value)); };
    if (node->isOfType(SoX3DBallJoint::getClassTypeId())) {
      SoX3DBallJoint * ball = static_cast<SoX3DBallJoint *>(node);
      sendvector(ball->body1AnchorPoint, "body1AnchorPoint", dJointGetBallAnchor);
      sendvector(ball->body2AnchorPoint, "body2AnchorPoint", dJointGetBallAnchor2);
    }
    else if (node->isOfType(SoX3DSingleAxisHingeJoint::getClassTypeId())) {
      SoX3DSingleAxisHingeJoint * hinge = static_cast<SoX3DSingleAxisHingeJoint *>(node);
      sendvector(hinge->body1AnchorPoint, "body1AnchorPoint", dJointGetHingeAnchor);
      sendvector(hinge->body2AnchorPoint, "body2AnchorPoint", dJointGetHingeAnchor2);
      sendfloat(hinge->angle, "angle", dJointGetHingeAngle(joint->ode));
      sendfloat(hinge->angleRate, "angleRate", dJointGetHingeAngleRate(joint->ode));
    }
    else if (node->isOfType(SoX3DDoubleAxisHingeJoint::getClassTypeId())) {
      SoX3DDoubleAxisHingeJoint * hinge = static_cast<SoX3DDoubleAxisHingeJoint *>(node);
      sendvector(hinge->body1AnchorPoint, "body1AnchorPoint", dJointGetHinge2Anchor);
      sendvector(hinge->body2AnchorPoint, "body2AnchorPoint", dJointGetHinge2Anchor2);
      sendvector(hinge->body1Axis, "body1Axis", dJointGetHinge2Axis1);
      sendvector(hinge->body2Axis, "body2Axis", dJointGetHinge2Axis2);
      sendfloat(hinge->hinge1Angle, "hinge1Angle", dJointGetHinge2Angle1(joint->ode));
      sendfloat(hinge->hinge1AngleRate, "hinge1AngleRate", dJointGetHinge2Angle1Rate(joint->ode));
      sendfloat(hinge->hinge2Angle, "hinge2Angle", dJointGetHinge2Angle2(joint->ode));
      sendfloat(hinge->hinge2AngleRate, "hinge2AngleRate", dJointGetHinge2Angle2Rate(joint->ode));
    }
    else if (node->isOfType(SoX3DUniversalJoint::getClassTypeId())) {
      SoX3DUniversalJoint * universal = static_cast<SoX3DUniversalJoint *>(node);
      sendvector(universal->body1AnchorPoint, "body1AnchorPoint", dJointGetUniversalAnchor);
      sendvector(universal->body2AnchorPoint, "body2AnchorPoint", dJointGetUniversalAnchor2);
      sendvector(universal->body1Axis, "body1Axis", dJointGetUniversalAxis1);
      sendvector(universal->body2Axis, "body2Axis", dJointGetUniversalAxis2);
    }
    else if (node->isOfType(SoX3DSliderJoint::getClassTypeId())) {
      SoX3DSliderJoint * slider = static_cast<SoX3DSliderJoint *>(node);
      sendfloat(slider->separation, "separation", dJointGetSliderPosition(joint->ode));
      sendfloat(slider->separationRate, "separationRate", dJointGetSliderPositionRate(joint->ode));
    }
    else if (node->isOfType(SoX3DMotorJoint::getClassTypeId())) {
      SoX3DMotorJoint * motor = static_cast<SoX3DMotorJoint *>(node);
      const SbBool automatic = motor->autoCalc.getValue();
      sendfloat(motor->motor1Angle, "motor1Angle", automatic ? joint->angles[0] : motor->axis1Angle.getValue());
      sendfloat(motor->motor2Angle, "motor2Angle", automatic ? joint->angles[1] : motor->axis2Angle.getValue());
      sendfloat(motor->motor3Angle, "motor3Angle", automatic ? joint->angles[2] : motor->axis3Angle.getValue());
      sendfloat(motor->motor1AngleRate, "motor1AngleRate", get_motor_rate(joint, 0));
      sendfloat(motor->motor2AngleRate, "motor2AngleRate", get_motor_rate(joint, 1));
      sendfloat(motor->motor3AngleRate, "motor3AngleRate", get_motor_rate(joint, 2));
    }
  }
}

SoX3DRigidBodies::SoX3DRigidBodies(SoX3DRigidBodyCollection * node)
  : world(NULL), collection(node), failed(FALSE)
{
  if (!collections) collections = new std::vector<SoX3DRigidBodyCollection *>;
  collections->push_back(node);
}

SoX3DRigidBodies::~SoX3DRigidBodies()
{
  collections->erase(std::find(collections->begin(), collections->end(), this->collection));
  if (collections->empty()) {
    delete collections;
    collections = NULL;
  }
  delete this->world;
}

SbBool
SoX3DRigidBodies::isAvailable(const char * COIN_UNUSED_ARG(where))
{
  return TRUE;
}

SbBool
SoX3DRigidBodies::advance(const double time, const std::vector<SoNode *> & contacts)
{
  if (this->failed) return TRUE;
  try {
    const SoX3DODEGuard guard;
    if (!this->world) this->world = new World;
    return this->world->advance(this->collection, time, contacts);
  }
  catch (const SoX3DODEGuard::Failure &) {
    SoDebugError::postWarning("SoX3DRigidBodyCollection",
                              "Something has a value for which the bodies can not be moved. They stay where they are now.");
    this->failed = TRUE;
    this->world->abandon();
    delete this->world;
    this->world = NULL;
    return TRUE;
  }
}

SbBool
SoX3DRigidBodies::World::advance(const SoX3DRigidBodyCollection * collection, const double time, const std::vector<SoNode *> & contacts)
{
  dAllocateODEDataForThread(dAllocateMaskAll);
  this->updateBodies(collection);
  this->setValues(collection);
  this->updateJoints(collection);

  // Steps of the same length give the same result for any number of frames.
  this->rest += SbMin(time, LONGEST);
  const int num = int(this->rest / STEP + 1e-6);
  this->rest = SbMax(this->rest - num * STEP, 0.0);
  if (num > 0) {
    for (Body * body : this->order) {
      if (!body->moved) continue;
      const SbVec3d position = body->target.move(body->center), start = body->place.move(body->center);
      const SbVec3d v = so_x3d_limit((position - start) / (num * STEP), FASTEST);
      dBodySetLinearVel(body->ode, dReal(v[0]), dReal(v[1]), dReal(v[2]));
      SbVec3d axis;
      double angle;
      (body->place.rotation.inverse() * body->target.rotation).getValue(axis, angle);
      if (angle > M_PI) angle -= 2.0 * M_PI;
      const SbVec3d a = so_x3d_limit(axis * (angle / (num * STEP)), FASTEST);
      dBodySetAngularVel(body->ode, dReal(a[0]), dReal(a[1]), dReal(a[2]));
    }

    SoNode * collider = collection->collider.getValue();
    const SbBool collide = collider && collider->isOfType(SoX3DCollisionCollection::getClassTypeId());
    if (collide) {
      const SoX3DCollisionCollection * parameters = static_cast<const SoX3DCollisionCollection *>(collider);
      this->surface.set(parameters, parameters->slipFactors.getValue());
      this->detector.update(parameters);
      std::map<const SoNode *, Body *> owners;
      for (Body * body : this->order) {
        for (int i = 0; i < body->node->geometry.getNum(); i++) owners.insert(std::make_pair(body->node->geometry[i], body));
      }
      for (SoX3DCollisionDetector::Item & item : this->detector.items) {
        const auto owner = owners.find(item.node);
        if (owner == owners.end()) continue;
        item.body = owner->second->index;
        item.moving = owner->second->dynamic;
      }
    }

    this->given.clear();
    for (SoNode * node : contacts) {
      if (!node->isOfType(SoX3DContact::getClassTypeId())) continue;
      const SoX3DContact * contact = static_cast<const SoX3DContact *>(node);
      Given given;
      SoNode * const nodes[2] = { contact->body1.getValue(), contact->body2.getValue() };
      given.position = so_x3d_limit(SbVec3d(contact->position.getValue()), LARGEST);
      SbBool ok = nodes[0] != nodes[1];
      for (int i = 0; i < 2; i++) {
        given.bodies[i] = nodes[i] ? this->find(nodes[i]) : NULL;
        if (nodes[i] && !given.bodies[i]) ok = FALSE;
        if (given.bodies[i]) {
          const SoX3DPlace & place = given.bodies[i]->place;
          given.points[i] = rotate(place.rotation.inverse(), given.position - place.position);
        }
      }
      given.normal = get_axis(contact->contactNormal.getValue(), SbVec3d(0.0, 0.0, 0.0));
      given.direction = so_x3d_limit(SbVec3d(contact->frictionDirection.getValue()), LARGEST);
      given.depth = so_x3d_limit(contact->depth.getValue(), 0.0, LARGEST, 0.0);
      given.surface.set(contact, contact->slipCoefficients.getValue());
      if (ok && given.normal.length() > 0.5) this->given.push_back(given);
    }

    // The library has one random generator for everything.
    const unsigned long previous = dRandGetSeed();
    dRandSetSeed(this->seed);
    for (int i = 0; i < num; i++) this->step(collection, contacts, collide);
    this->seed = dRandGetSeed();
    dRandSetSeed(previous);

    for (Body * body : this->order) {
      if (!body->moved) continue;
      dBodySetLinearVel(body->ode, 0, 0, 0);
      dBodySetAngularVel(body->ode, 0, 0, 0);
      body->setPlace(body->target);
      body->moved = FALSE;
    }
  }

  // Scripts get the events after this function.
  const SoX3DEvents::Scope scope(SoX3DEvents::getTime());
  if (num > 0) this->sendBodies();
  this->placeGeometry();
  if (num > 0) this->sendJoints();
  for (Body * body : this->order) {
    if (!body->dynamic) {
      body->id = body->node->getNodeId();
      continue;
    }
    if (num > 0) {
      const double * q = body->place.rotation.getValue();
      body->position = SbVec3f(body->place.position);
      body->orientation = SbRotation(float(q[0]), float(q[1]), float(q[2]), float(q[3]));
      body->velocity = SbVec3f(to_vector(dBodyGetLinearVel(body->ode)));
      body->angularvelocity = SbVec3f(to_vector(dBodyGetAngularVel(body->ode)));
    }
    const SoX3DRigidBody * node = body->node;
    // An output can be connected to another body.
    const SbBool same = body->force == get_sum(node->forces) && body->torque == get_sum(node->torques) &&
        node->position.getValue() == body->position && node->orientation.getValue() == body->orientation &&
      node->linearVelocity.getValue() == body->velocity && node->angularVelocity.getValue() == body->angularvelocity;
    body->id = same ? node->getNodeId() : 1;
  }
  return num > 0;
}

void
SoX3DRigidBodies::findOwners(std::vector<SoX3DCollisionDetector::Item> & items, std::vector<SoX3DRigidBody *> & bodies,
                             SoX3DCollisionDetector::Pairs & connected)
{
  bodies.clear();
  connected.clear();
  if (!collections || items.empty()) return;
  std::map<const SoNode *, SoX3DCollisionDetector::Item *> found;
  for (SoX3DCollisionDetector::Item & item : items) found[item.node] = &item;
  std::map<const SoNode *, int> indices;
  for (const SoX3DRigidBodyCollection * collection : *collections) {
    for (int i = 0; i < collection->bodies.getNum(); i++) {
      SoNode * node = collection->bodies[i];
      if (!node || !node->isOfType(SoX3DRigidBody::getClassTypeId()) || indices.count(node)) continue;
      SoX3DRigidBody * body = static_cast<SoX3DRigidBody *>(node);
      for (int j = 0; j < body->geometry.getNum(); j++) {
        const auto it = found.find(body->geometry[j]);
        if (it == found.end() || it->second->body >= 0) continue;
        const auto result = indices.insert(std::make_pair(node, int(bodies.size())));
        if (result.second) bodies.push_back(body);
        it->second->body = result.first->second;
        it->second->moving = TRUE;
      }
    }
    for (int i = 0; i < collection->joints.getNum(); i++) {
      const SoNode * node = collection->joints[i];
      if (!node || !node->isOfType(SoX3DRigidJointNode::getClassTypeId()) || node->isOfType(SoX3DMotorJoint::getClassTypeId())) continue;
      const SoX3DRigidJointNode * joint = static_cast<const SoX3DRigidJointNode *>(node);
      const auto first = indices.find(joint->body1.getValue()), second = indices.find(joint->body2.getValue());
      if (first != indices.end() && second != indices.end()) connected.insert(std::minmax(first->second, second->second));
    }
  }
}

#else // !HAVE_X3D_PHYSICS

SoX3DRigidBodies::SoX3DRigidBodies(SoX3DRigidBodyCollection * node)
  : world(NULL), collection(node), failed(FALSE)
{
}

SoX3DRigidBodies::~SoX3DRigidBodies()
{
}

SbBool
SoX3DRigidBodies::isAvailable(const char * where)
{
  static SbBool first = TRUE;
  if (first) {
    SoDebugError::postWarning(where,
                              "Coin was compiled without HAVE_X3D_PHYSICS, so rigid bodies are not moved, and collisions are not found.");
  }
  first = FALSE;
  return FALSE;
}

SbBool
SoX3DRigidBodies::advance(const double COIN_UNUSED_ARG(time), const std::vector<SoNode *> & COIN_UNUSED_ARG(contacts))
{
  return TRUE;
}

void
SoX3DRigidBodies::findOwners(std::vector<SoX3DCollisionDetector::Item> & COIN_UNUSED_ARG(items),
                             std::vector<SoX3DRigidBody *> & bodies, SoX3DCollisionDetector::Pairs & connected)
{
  bodies.clear();
  connected.clear();
}

#endif // !HAVE_X3D_PHYSICS

#endif // HAVE_X3D
