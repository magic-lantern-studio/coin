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
  \class SoX3DReceiverPdu SoX3DReceiverPdu.h Inventor/X3Dnodes/SoX3DReceiverPdu.h
  \brief The SoX3DReceiverPdu class is the X3D ReceiverPdu node.

  \ingroup coin_X3Dnodes

  The state of a radio receiver of an entity in a distributed simulation. See ISO/IEC 19775-1, 28.3.4 and SoX3DRadioPduNode.
*/

/*!
  \var SoSFFloat SoX3DReceiverPdu::receivedPower
  The power which is received, in dBm.
*/

/*!
  \var SoSFInt32 SoX3DReceiverPdu::receiverState
  0 if it is off, 1 if it is on, and 2 if it receives something.
*/

/*!
  \var SoSFInt32 SoX3DReceiverPdu::transmitterApplicationID
  The program of the entity which transmits.
*/

/*!
  \var SoSFInt32 SoX3DReceiverPdu::transmitterEntityID
  The entity which transmits.
*/

/*!
  \var SoSFInt32 SoX3DReceiverPdu::transmitterRadioID
  The radio which transmits.
*/

/*!
  \var SoSFInt32 SoX3DReceiverPdu::transmitterSiteID
  The site of the entity which transmits.
*/

#include <Inventor/X3Dnodes/SoX3DReceiverPdu.h>

#include <cmath>

#include <Inventor/SbColor.h>
#include <Inventor/SbString.h>
#include <Inventor/X3Dnodes/SoX3DAppearance.h>
#include <Inventor/X3Dnodes/SoX3DCone.h>
#include <Inventor/X3Dnodes/SoX3DCylinder.h>
#include <Inventor/X3Dnodes/SoX3DGroup.h>
#include <Inventor/X3Dnodes/SoX3DMaterial.h>
#include <Inventor/X3Dnodes/SoX3DShape.h>
#include <Inventor/X3Dnodes/SoX3DTransform.h>

#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DPduP.h"

SO_NODE_SOURCE(SoX3DReceiverPdu);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DReceiverPdu::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DReceiverPdu);
}

/*!
  Constructor.
*/
SoX3DReceiverPdu::SoX3DReceiverPdu(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DReceiverPdu);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DSensorNode();
  SO_X3D_ADD_FIELDS_ReceiverPdu();
}

/*!
  Destructor.
*/
SoX3DReceiverPdu::~SoX3DReceiverPdu()
{
}

// An event is only sent if it is another value.
template <class Field, class Value> static void
set_value(Field & field, const Value & value)
{
  if (field.getValue() != value && SoX3DEvents::canSend(&field)) field.setValue(value);
}

static SoX3DShape *
make_shape(SoNode * geometry, const SbColor & color)
{
  SoX3DMaterial * material = new SoX3DMaterial;
  material->diffuseColor = color;
  material->emissiveColor = SbColor(color[0] * 0.3f, color[1] * 0.3f, color[2] * 0.3f);
  SoX3DAppearance * appearance = new SoX3DAppearance;
  appearance->material = material;
  SoX3DShape * shape = new SoX3DShape;
  shape->appearance = appearance;
  shape->geometry = geometry;
  return shape;
}

// Doc in parent
int
SoX3DReceiverPdu::getPduType(void) const
{
  return SoX3DPdu::RECEIVER;
}

// Doc in parent
void
SoX3DReceiverPdu::fillPdu(SoX3DPdu & pdu) const
{
  pdu.power = this->receivedPower.getValue();
  pdu.state = this->receiverState.getValue();
  pdu.other.site = this->transmitterSiteID.getValue();
  pdu.other.application = this->transmitterApplicationID.getValue();
  pdu.other.entity = this->transmitterEntityID.getValue();
  pdu.otherradio = this->transmitterRadioID.getValue();
}

// Doc in parent
void
SoX3DReceiverPdu::applyPdu(const SoX3DPdu & pdu)
{
  set_value(this->receivedPower, float(pdu.power));
  set_value(this->receiverState, int32_t(pdu.state));
  set_value(this->transmitterSiteID, int32_t(pdu.other.site));
  set_value(this->transmitterApplicationID, int32_t(pdu.other.application));
  set_value(this->transmitterEntityID, int32_t(pdu.other.entity));
  set_value(this->transmitterRadioID, int32_t(pdu.otherradio));
}

// Doc in parent
SoNode *
SoX3DReceiverPdu::createSymbol(void) const
{
  // A dish.
  SoX3DCone * cone = new SoX3DCone;
  cone->bottomRadius = 0.5f;
  cone->height = 0.6f;
  cone->bottom = FALSE;
  cone->solid = FALSE;
  SoX3DTransform * dish = new SoX3DTransform;
  dish->rotation.setValue(SbVec3f(1.0f, 0.0f, 0.0f), float(M_PI));
  dish->translation.setValue(0.0f, 0.2f, 0.0f);
  dish->children = make_shape(cone, SbColor(0.2f, 0.6f, 0.9f));
  SoX3DCylinder * cylinder = new SoX3DCylinder;
  cylinder->radius = 0.05f;
  cylinder->height = 0.4f;
  SoX3DTransform * foot = new SoX3DTransform;
  foot->translation.setValue(0.0f, -0.3f, 0.0f);
  foot->children = make_shape(cylinder, SbColor(0.7f, 0.7f, 0.7f));
  SoX3DGroup * group = new SoX3DGroup;
  group->children.set1Value(0, dish);
  group->children.set1Value(1, foot);
  return group;
}

// Doc in parent
SbString
SoX3DReceiverPdu::getStateText(void) const
{
  SbString text;
  text.sprintf("state %d, %g dBm", this->receiverState.getValue(), this->receivedPower.getValue());
  return text;
}

#endif // HAVE_X3D
