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
