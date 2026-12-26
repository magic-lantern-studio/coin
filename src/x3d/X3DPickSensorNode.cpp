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

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif // HAVE_CONFIG_H

#ifdef HAVE_X3D

/*!
  \class SoX3DPickSensorNode SoX3DPickSensorNode.h Inventor/X3Dnodes/SoX3DPickSensorNode.h
  \brief The SoX3DPickSensorNode class is the base class for X3D nodes which find what their geometry touches.

  \ingroup coin_X3Dnodes

  They have a geometry, which is not drawn, and find the shapes in \a pickTarget which touch it.
  These are the shapes as they are in the scene, with all transformations above them. So the
  sensor and the targets have to be in the same SoX3DScene. If a target is there several times,
  all of these places are used. If the sensor is, it is active if it finds something at one of
  them, and sends the events for the first of those.

  The sensors are updated after something in the scene has changed, when the delay queue of
  SoDB::getSensorManager() is processed. Events are only sent for what is not the same as
  before. When nothing is found any more, the fields with the results become empty. See ISO/IEC
  19775-1, 38.3.2.
*/

/*!
  \var SoSFNode SoX3DPickSensorNode::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DPickSensorNode::enabled
  Whether the sensor is used.
*/

/*!
  \var SoSFString SoX3DPickSensorNode::intersectionType
  How exact the result is: "GEOMETRY" for the actual shapes, or "BOUNDS" for their bounding
  boxes.
*/

/*!
  \var SoSFBool SoX3DPickSensorNode::isActive
  Whether something has been found. This is sent when it changes.
*/

/*!
  \var SoSFString SoX3DPickSensorNode::matchCriterion
  How \a objectType is compared with that of an SoX3DPickableGroup. With "MATCH_ANY", one name must
  be the same, with "MATCH_EVERY", the group must have all names of the sensor, and with
  "MATCH_ONLY_ONE", exactly one name must be the same.
*/

/*!
  \var SoMFString SoX3DPickSensorNode::objectType
  Names for the kind of objects to find. "ALL" is for all of them, and with "NONE" nothing is
  found. Shapes which are not in an SoX3DPickableGroup are found with any other name.
*/

/*!
  \var SoMFNode SoX3DPickSensorNode::pickTarget
  The groups and shapes to find something in.
*/

/*!
  \var SoMFNode SoX3DPickSensorNode::pickedGeometry
  Event with the shapes which have been found. For what is in another file or in an instance of a
  prototype, this is the Inline node, or the first node of the instance.
*/

/*!
  \var SoSFNode SoX3DPickSensorNode::pickingGeometry
  The geometry of the sensor. Which nodes are possible depends on the subclass.
*/

/*!
  \var SoSFString SoX3DPickSensorNode::sortOrder
  Which results are sent: "CLOSEST" for the nearest, "ANY" for one of them, "ALL" for all, and
  "ALL_SORTED" for all, with the nearest first.
*/

#include <Inventor/X3Dnodes/SoX3DPickSensorNode.h>

#include <algorithm>
#include <string>

#include <Inventor/X3Dnodes/SoX3DPickableGroup.h>
#include <Inventor/errors/SoDebugError.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DPickQueryP.h"

class SoX3DPickSensorNodeP {
public:
  // Warns about a value, but only once until there is another one.
  void warn(const SoX3DPickSensorNode * node, const std::string & text) {
    if (text == this->warning) return;
    this->warning = text;
    SoDebugError::postWarning("SoX3DPickSensorNode::update", "%s: %s", node->getTypeId().getName().getString(), text.c_str());
  }
  static SbBool has(const SoMFString & names, const char * name) {
    for (int i = 0; i < names.getNum(); i++) {
      if (names[i] == name) return TRUE;
    }
    return FALSE;
  }
  std::string warning;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_ABSTRACT_SOURCE(SoX3DPickSensorNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DPickSensorNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DPickSensorNode);
}

/*!
  Constructor.
*/
SoX3DPickSensorNode::SoX3DPickSensorNode(void)
{
  PRIVATE(this) = new SoX3DPickSensorNodeP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DPickSensorNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DSensorNode();
  SO_X3D_ADD_FIELDS_X3DPickSensorNode();
}

/*!
  Destructor.
*/
SoX3DPickSensorNode::~SoX3DPickSensorNode()
{
  delete PRIVATE(this);
}

/*!
  \fn SbBool SoX3DPickSensorNode::pick(SoX3DPickQuery & query) const
  Implemented in subclasses to find what the geometry touches. Returns \c FALSE if they
  can not use this type of geometry.
*/

/*!
  Called to send the results. Subclasses which have more than the nodes also send those.
*/
void
SoX3DPickSensorNode::sendPicked(const SoX3DPickQuery & query)
{
  const int num = int(query.hits.size());
  SbBool same = this->pickedGeometry.getNum() == num;
  for (int i = 0; i < num && same; i++) same = this->pickedGeometry[i] == query.hits[i].node;
  if (same) return;
  const SbBool notify = this->pickedGeometry.enableNotify(FALSE);
  this->pickedGeometry.setNum(num);
  for (int i = 0; i < num; i++) this->pickedGeometry.set1Value(i, query.hits[i].node);
  (void) this->pickedGeometry.enableNotify(notify);
  this->pickedGeometry.touch();
}

// Whether the sensor can find what is in the group.
SbBool
SoX3DPickSensorNode::canPick(const SoX3DPickableGroup * group) const
{
  if (!group->pickable.getValue() || SoX3DPickSensorNodeP::has(group->objectType, "NONE")) return FALSE;
  if (SoX3DPickSensorNodeP::has(group->objectType, "ALL") || SoX3DPickSensorNodeP::has(this->objectType, "ALL")) return TRUE;
  int same = 0;
  const int num = this->objectType.getNum();
  for (int i = 0; i < num; i++) {
    if (SoX3DPickSensorNodeP::has(group->objectType, this->objectType[i].getString())) same++;
  }
  const SbString & criterion = this->matchCriterion.getValue();
  if (criterion == "MATCH_EVERY") return num > 0 && same == num;
  if (criterion == "MATCH_ONLY_ONE") return same == 1;
  return same > 0;
}

// Finds the shapes, without sending events.
void
SoX3DPickSensorNode::compute(SoX3DPickQuery & query, const SbMatrix * instances, const int numinstances)
{
  const SbString & precision = this->intersectionType.getValue(), & order = this->sortOrder.getValue();
  const SbString & criterion = this->matchCriterion.getValue();
  if (precision != "GEOMETRY" && precision != "BOUNDS") {
    PRIVATE(this)->warn(this, std::string("intersectionType \"") + precision.getString() + "\" is not supported, \"BOUNDS\" is used");
  }
  else if (order != "ANY" && order != "CLOSEST" && order != "ALL" && order != "ALL_SORTED") {
    PRIVATE(this)->warn(this, std::string("sortOrder \"") + order.getString() + "\" is not supported, \"CLOSEST\" is used");
  }
  else if (criterion != "MATCH_ANY" && criterion != "MATCH_EVERY" && criterion != "MATCH_ONLY_ONE") {
    PRIVATE(this)->warn(this, std::string("matchCriterion \"") + criterion.getString() + "\" is not supported, \"MATCH_ANY\" is used");
  }
  query.bounds = precision != "GEOMETRY";
  if (!this->enabled.getValue() || !this->pickingGeometry.getValue() || SoX3DPickSensorNodeP::has(this->objectType, "NONE")) return;
  for (int i = 0; i < numinstances && query.hits.empty(); i++) {
    query.matrix = instances[i];
    if (this->pick(query)) continue;
    PRIVATE(this)->warn(this, std::string("pickingGeometry can not be a ") + this->pickingGeometry.getValue()->getTypeId().getName().getString());
    return;
  }
  if (query.hits.empty() || order == "ALL") return;
  std::stable_sort(query.hits.begin(), query.hits.end(), [](const SoX3DPicker::Hit & a, const SoX3DPicker::Hit & b) { return a.distance < b.distance; });
  if (order != "ALL_SORTED") query.hits.erase(query.hits.begin() + 1, query.hits.end());
}

// Sends the events for what has been found.
void
SoX3DPickSensorNode::update(const SoX3DPickQuery & query)
{
  const SbBool active = !query.hits.empty();
  if (active != this->isActive.getValue()) this->isActive = active;
  this->sendPicked(query);
}

// Doc in parent
void
SoX3DPickSensorNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  inherited::copyContents(from, copyconnections);
  // The copy has not found anything yet.
  this->isActive = FALSE;
  this->pickedGeometry.setNum(0);
}

#undef PRIVATE

#endif // HAVE_X3D
