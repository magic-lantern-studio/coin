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

#ifndef COIN_SOX3DTRANSMITTERPDU_H
#define COIN_SOX3DTRANSMITTERPDU_H

#include <Inventor/X3Dnodes/SoX3DRadioPduNode.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFInt32.h>
#include <Inventor/fields/SoSFVec3f.h>

class COIN_DLL_API SoX3DTransmitterPdu : public SoX3DRadioPduNode {
  typedef SoX3DRadioPduNode inherited;
  SO_NODE_HEADER(SoX3DTransmitterPdu);

public:
  static void initClass(void);
  SoX3DTransmitterPdu(void);

  SoSFVec3f antennaLocation;
  SoSFInt32 antennaPatternLength;
  SoSFInt32 antennaPatternType;
  SoSFInt32 cryptoKeyID;
  SoSFInt32 cryptoSystem;
  SoSFInt32 frequency;
  SoSFInt32 inputSource;
  SoSFInt32 lengthOfModulationParameters;
  SoSFInt32 modulationTypeDetail;
  SoSFInt32 modulationTypeMajor;
  SoSFInt32 modulationTypeSpreadSpectrum;
  SoSFInt32 modulationTypeSystem;
  SoSFFloat power;
  SoSFInt32 radioEntityTypeCategory;
  SoSFInt32 radioEntityTypeCountry;
  SoSFInt32 radioEntityTypeDomain;
  SoSFInt32 radioEntityTypeKind;
  SoSFInt32 radioEntityTypeNomenclature;
  SoSFInt32 radioEntityTypeNomenclatureVersion;
  SoSFVec3f relativeAntennaLocation;
  SoSFFloat transmitFrequencyBandwidth;
  SoSFInt32 transmitState;

protected:
  virtual ~SoX3DTransmitterPdu();

  int getPduType(void) const override;
  void fillPdu(SoX3DPdu & pdu) const override;
  void applyPdu(const SoX3DPdu & pdu) override;
  SoNode * createSymbol(void) const override;
  SbString getStateText(void) const override;
};

#endif // !COIN_SOX3DTRANSMITTERPDU_H
