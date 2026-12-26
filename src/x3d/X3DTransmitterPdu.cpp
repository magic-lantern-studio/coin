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
  \class SoX3DTransmitterPdu SoX3DTransmitterPdu.h Inventor/X3Dnodes/SoX3DTransmitterPdu.h
  \brief The SoX3DTransmitterPdu class is the X3D TransmitterPdu node.

  \ingroup coin_X3Dnodes

  The state of a radio transmitter of an entity in a distributed simulation. See ISO/IEC 19775-1, 28.3.6 and SoX3DRadioPduNode.
*/

/*!
  \var SoSFVec3f SoX3DTransmitterPdu::antennaLocation
  The place of the antenna. As in the specification, these are the coordinates of the message, and not those of the scene.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::antennaPatternLength
  The number of bytes with parameters of the antenna. They are sent as 0, as there is no field for them.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::antennaPatternType
  0 for all directions, 1 for a beam, and 2 for spherical harmonics.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::cryptoKeyID
  The number of the key.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::cryptoSystem
  The encryption system.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::frequency
  The center frequency, in Hertz. Larger values than 2147483647 can not be represented.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::inputSource
  Who or what uses the radio.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::lengthOfModulationParameters
  The number of bytes with parameters of the modulation. They are sent as 0, as there is no field for them.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::modulationTypeDetail
  Details which depend on \a modulationTypeMajor.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::modulationTypeMajor
  The kind of modulation.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::modulationTypeSpreadSpectrum
  The spread spectrum technique.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::modulationTypeSystem
  The radio system.
*/

/*!
  \var SoSFFloat SoX3DTransmitterPdu::power
  The average power, in dBm.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::radioEntityTypeCategory
  The category of the radio.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::radioEntityTypeCountry
  The country of the radio.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::radioEntityTypeDomain
  The domain of the radio.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::radioEntityTypeKind
  The kind of the entity, 7 for a radio.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::radioEntityTypeNomenclature
  The number of the device.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::radioEntityTypeNomenclatureVersion
  The version of the device, from 0 to 255 in messages.
*/

/*!
  \var SoSFVec3f SoX3DTransmitterPdu::relativeAntennaLocation
  The place of the antenna relative to the entity.
*/

/*!
  \var SoSFFloat SoX3DTransmitterPdu::transmitFrequencyBandwidth
  The bandwidth.
*/

/*!
  \var SoSFInt32 SoX3DTransmitterPdu::transmitState
  0 if it is off, 1 if it is on, and 2 if it transmits.
*/

#include <Inventor/X3Dnodes/SoX3DTransmitterPdu.h>

#include <Inventor/SbColor.h>
#include <Inventor/SbString.h>
#include <Inventor/X3Dnodes/SoX3DAppearance.h>
#include <Inventor/X3Dnodes/SoX3DCone.h>
#include <Inventor/X3Dnodes/SoX3DGroup.h>
#include <Inventor/X3Dnodes/SoX3DMaterial.h>
#include <Inventor/X3Dnodes/SoX3DShape.h>
#include <Inventor/X3Dnodes/SoX3DSphere.h>
#include <Inventor/X3Dnodes/SoX3DTransform.h>

#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DPduP.h"

SO_NODE_SOURCE(SoX3DTransmitterPdu);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTransmitterPdu::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTransmitterPdu);
}

/*!
  Constructor.
*/
SoX3DTransmitterPdu::SoX3DTransmitterPdu(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTransmitterPdu);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DSensorNode();
  SO_X3D_ADD_FIELDS_TransmitterPdu();
}

/*!
  Destructor.
*/
SoX3DTransmitterPdu::~SoX3DTransmitterPdu()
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
SoX3DTransmitterPdu::getPduType(void) const
{
  return SoX3DPdu::TRANSMITTER;
}

// Doc in parent
void
SoX3DTransmitterPdu::fillPdu(SoX3DPdu & pdu) const
{
  pdu.patternlength = this->antennaPatternLength.getValue();
  pdu.patterntype = this->antennaPatternType.getValue();
  pdu.cryptokey = this->cryptoKeyID.getValue();
  pdu.cryptosystem = this->cryptoSystem.getValue();
  pdu.frequency = this->frequency.getValue();
  pdu.input = this->inputSource.getValue();
  pdu.modulationlength = this->lengthOfModulationParameters.getValue();
  pdu.detail = this->modulationTypeDetail.getValue();
  pdu.major = this->modulationTypeMajor.getValue();
  pdu.spread = this->modulationTypeSpreadSpectrum.getValue();
  pdu.system = this->modulationTypeSystem.getValue();
  pdu.power = this->power.getValue();
  pdu.entitytype.category = this->radioEntityTypeCategory.getValue();
  pdu.entitytype.country = this->radioEntityTypeCountry.getValue();
  pdu.entitytype.domain = this->radioEntityTypeDomain.getValue();
  pdu.entitytype.kind = this->radioEntityTypeKind.getValue();
  pdu.entitytype.specific = this->radioEntityTypeNomenclature.getValue();
  pdu.entitytype.subcategory = this->radioEntityTypeNomenclatureVersion.getValue();
  pdu.bandwidth = this->transmitFrequencyBandwidth.getValue();
  pdu.state = this->transmitState.getValue();
  const SbVec3f place = this->antennaLocation.getValue(), relative = this->relativeAntennaLocation.getValue();
  for (int i = 0; i < 3; i++) pdu.location[i] = place[i];
  pdu.relativelocation[0] = relative[0];
  pdu.relativelocation[1] = -relative[2];
  pdu.relativelocation[2] = relative[1];
}

// Doc in parent
void
SoX3DTransmitterPdu::applyPdu(const SoX3DPdu & pdu)
{
  set_value(this->antennaPatternLength, int32_t(pdu.patternlength));
  set_value(this->antennaPatternType, int32_t(pdu.patterntype));
  set_value(this->cryptoKeyID, int32_t(pdu.cryptokey));
  set_value(this->cryptoSystem, int32_t(pdu.cryptosystem));
  set_value(this->frequency, int32_t(pdu.frequency));
  set_value(this->inputSource, int32_t(pdu.input));
  set_value(this->lengthOfModulationParameters, int32_t(pdu.modulationlength));
  set_value(this->modulationTypeDetail, int32_t(pdu.detail));
  set_value(this->modulationTypeMajor, int32_t(pdu.major));
  set_value(this->modulationTypeSpreadSpectrum, int32_t(pdu.spread));
  set_value(this->modulationTypeSystem, int32_t(pdu.system));
  set_value(this->power, float(pdu.power));
  set_value(this->radioEntityTypeCategory, int32_t(pdu.entitytype.category));
  set_value(this->radioEntityTypeCountry, int32_t(pdu.entitytype.country));
  set_value(this->radioEntityTypeDomain, int32_t(pdu.entitytype.domain));
  set_value(this->radioEntityTypeKind, int32_t(pdu.entitytype.kind));
  set_value(this->radioEntityTypeNomenclature, int32_t(pdu.entitytype.specific));
  set_value(this->radioEntityTypeNomenclatureVersion, int32_t(pdu.entitytype.subcategory));
  set_value(this->transmitFrequencyBandwidth, float(pdu.bandwidth));
  set_value(this->transmitState, int32_t(pdu.state));
  set_value(this->antennaLocation, SbVec3f(float(pdu.location[0]), float(pdu.location[1]), float(pdu.location[2])));
  set_value(this->relativeAntennaLocation, SbVec3f(float(pdu.relativelocation[0]), float(pdu.relativelocation[2]),
                                                   float(-pdu.relativelocation[1])));
}

// Doc in parent
SoNode *
SoX3DTransmitterPdu::createSymbol(void) const
{
  // A mast.
  SoX3DCone * cone = new SoX3DCone;
  cone->bottomRadius = 0.15f;
  cone->height = 0.8f;
  SoX3DTransform * mast = new SoX3DTransform;
  mast->translation.setValue(0.0f, -0.1f, 0.0f);
  mast->children = make_shape(cone, SbColor(0.7f, 0.7f, 0.7f));
  SoX3DSphere * sphere = new SoX3DSphere;
  sphere->radius = 0.15f;
  SoX3DTransform * top = new SoX3DTransform;
  top->translation.setValue(0.0f, 0.35f, 0.0f);
  top->children = make_shape(sphere, SbColor(0.9f, 0.3f, 0.2f));
  SoX3DGroup * group = new SoX3DGroup;
  group->children.set1Value(0, mast);
  group->children.set1Value(1, top);
  return group;
}

// Doc in parent
SbString
SoX3DTransmitterPdu::getStateText(void) const
{
  SbString text;
  text.sprintf("state %d, %d Hz, %g dBm", this->transmitState.getValue(), this->frequency.getValue(), this->power.getValue());
  return text;
}

#endif // HAVE_X3D
