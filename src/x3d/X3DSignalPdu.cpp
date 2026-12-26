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
  \class SoX3DSignalPdu SoX3DSignalPdu.h Inventor/X3Dnodes/SoX3DSignalPdu.h
  \brief The SoX3DSignalPdu class is the X3D SignalPdu node.

  \ingroup coin_X3Dnodes

  Voice or data which a radio of an entity transmits in a distributed simulation. See ISO/IEC 19775-1, 28.3.5 and SoX3DRadioPduNode.

  If more than one message arrives before the fields are updated, only the last one is used.
*/

/*!
  \var SoMFInt32 SoX3DSignalPdu::data
  The bytes, from 0 to 255.
*/

/*!
  \var SoSFInt32 SoX3DSignalPdu::dataLength
  The number of bits in \a data. If it is not possible for the number of bytes, all bits are sent.
*/

/*!
  \var SoSFInt32 SoX3DSignalPdu::encodingScheme
  The class of the encoding in the highest 2 bits, and its type in the others.
*/

/*!
  \var SoSFInt32 SoX3DSignalPdu::sampleRate
  The number of samples or bits in a second.
*/

/*!
  \var SoSFInt32 SoX3DSignalPdu::samples
  The number of samples.
*/

/*!
  \var SoSFInt32 SoX3DSignalPdu::tdlType
  The type of a tactical data link, or 0.
*/

#include <Inventor/X3Dnodes/SoX3DSignalPdu.h>

#include <cmath>
#include <vector>

#include <Inventor/SbString.h>
#include <Inventor/X3Dnodes/SoX3DAppearance.h>
#include <Inventor/X3Dnodes/SoX3DCoordinate.h>
#include <Inventor/X3Dnodes/SoX3DLineSet.h>
#include <Inventor/X3Dnodes/SoX3DMaterial.h>
#include <Inventor/X3Dnodes/SoX3DShape.h>

#include "x3d/SoX3DEventsP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DPduP.h"

SO_NODE_SOURCE(SoX3DSignalPdu);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DSignalPdu::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DSignalPdu);
}

/*!
  Constructor.
*/
SoX3DSignalPdu::SoX3DSignalPdu(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DSignalPdu);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DSensorNode();
  SO_X3D_ADD_FIELDS_SignalPdu();
}

/*!
  Destructor.
*/
SoX3DSignalPdu::~SoX3DSignalPdu()
{
}

// An event is only sent if it is another value.
template <class Field, class Value> static void
set_value(Field & field, const Value & value)
{
  if (field.getValue() != value && SoX3DEvents::canSend(&field)) field.setValue(value);
}

// Doc in parent
int
SoX3DSignalPdu::getPduType(void) const
{
  return SoX3DPdu::SIGNAL;
}

// Doc in parent
void
SoX3DSignalPdu::fillPdu(SoX3DPdu & pdu) const
{
  pdu.datalength = this->dataLength.getValue();
  pdu.encoding = this->encodingScheme.getValue();
  pdu.samplerate = this->sampleRate.getValue();
  pdu.samples = this->samples.getValue();
  pdu.tdl = this->tdlType.getValue();
  const int num = SbMin(this->data.getNum(), int(SoX3DPdu::MAXSIZE));
  for (int i = 0; i < num; i++) pdu.data.push_back(static_cast<unsigned char>(this->data[i] & 0xff));
}

// Doc in parent
void
SoX3DSignalPdu::applyPdu(const SoX3DPdu & pdu)
{
  set_value(this->dataLength, int32_t(pdu.datalength));
  set_value(this->encodingScheme, int32_t(pdu.encoding));
  set_value(this->sampleRate, int32_t(pdu.samplerate));
  set_value(this->samples, int32_t(pdu.samples));
  set_value(this->tdlType, int32_t(pdu.tdl));
  const std::vector<int32_t> bytes(pdu.data.begin(), pdu.data.end());
  SbBool same = this->data.getNum() == int(bytes.size());
  for (size_t i = 0; same && i < bytes.size(); i++) same = this->data[int(i)] == bytes[i];
  if (!same && SoX3DEvents::canSend(&this->data)) {
    const SbBool notifying = this->data.enableNotify(FALSE);
    this->data.setNum(int(bytes.size()));
    if (!bytes.empty()) this->data.setValues(0, int(bytes.size()), bytes.data());
    this->data.enableNotify(notifying);
    this->data.touch();
  }
}

// Doc in parent
SoNode *
SoX3DSignalPdu::createSymbol(void) const
{
  // Waves.
  const int NUM = 12;
  SoX3DCoordinate * coordinate = new SoX3DCoordinate;
  SoX3DLineSet * lines = new SoX3DLineSet;
  for (int i = 0; i < 3; i++) {
    const float radius = 0.4f * float(i + 1) / 3.0f;
    for (int j = 0; j <= NUM; j++) {
      const float angle = float(M_PI) * (float(j) / float(NUM) - 0.5f) * 0.6f;
      coordinate->point.set1Value(i * (NUM + 1) + j, radius * cosf(angle) - 0.2f, radius * sinf(angle), 0.0f);
    }
    lines->vertexCount.set1Value(i, NUM + 1);
  }
  lines->coord = coordinate;
  SoX3DMaterial * material = new SoX3DMaterial;
  material->emissiveColor.setValue(0.9f, 0.8f, 0.2f);
  SoX3DAppearance * appearance = new SoX3DAppearance;
  appearance->material = material;
  SoX3DShape * shape = new SoX3DShape;
  shape->appearance = appearance;
  shape->geometry = lines;
  return shape;
}

// Doc in parent
SbString
SoX3DSignalPdu::getStateText(void) const
{
  SbString text;
  text.sprintf("encoding %d, %d bytes", this->encodingScheme.getValue(), this->data.getNum());
  return text;
}

#endif // HAVE_X3D
