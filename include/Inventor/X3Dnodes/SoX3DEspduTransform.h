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

#ifndef COIN_SOX3DESPDUTRANSFORM_H
#define COIN_SOX3DESPDUTRANSFORM_H

#include <Inventor/X3Dnodes/SoX3DTransformationNode.h>
#include <Inventor/fields/SoMFFloat.h>
#include <Inventor/fields/SoMFInt32.h>
#include <Inventor/fields/SoMFString.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFInt32.h>
#include <Inventor/fields/SoSFRotation.h>
#include <Inventor/fields/SoSFString.h>
#include <Inventor/fields/SoSFTime.h>
#include <Inventor/fields/SoSFVec3d.h>
#include <Inventor/fields/SoSFVec3f.h>

class SoX3DEspduTransformP;
class SoX3DPdu;

class COIN_DLL_API SoX3DEspduTransform : public SoX3DTransformationNode {
  typedef SoX3DTransformationNode inherited;
  SO_NODE_HEADER(SoX3DEspduTransform);

public:
  static void initClass(void);
  SoX3DEspduTransform(void);

  SoSFString address;
  SoSFInt32 applicationID;
  SoMFFloat articulationParameterArray;
  SoMFInt32 articulationParameterChangeIndicatorArray;
  SoSFInt32 articulationParameterCount;
  SoMFInt32 articulationParameterDesignatorArray;
  SoMFInt32 articulationParameterIdPartAttachedToArray;
  SoMFInt32 articulationParameterTypeArray;
  SoSFFloat articulationParameterValue0_changed;
  SoSFFloat articulationParameterValue1_changed;
  SoSFFloat articulationParameterValue2_changed;
  SoSFFloat articulationParameterValue3_changed;
  SoSFFloat articulationParameterValue4_changed;
  SoSFFloat articulationParameterValue5_changed;
  SoSFFloat articulationParameterValue6_changed;
  SoSFFloat articulationParameterValue7_changed;
  SoSFVec3f center;
  SoSFTime collideTime;
  SoSFInt32 collisionType;
  SoSFInt32 deadReckoning;
  SoSFTime detonateTime;
  SoSFVec3f detonationLocation;
  SoSFVec3f detonationRelativeLocation;
  SoSFInt32 detonationResult;
  SoSFBool enabled;
  SoSFInt32 entityCategory;
  SoSFInt32 entityCountry;
  SoSFInt32 entityDomain;
  SoSFInt32 entityExtra;
  SoSFInt32 entityID;
  SoSFInt32 entityKind;
  SoSFInt32 entitySpecific;
  SoSFInt32 entitySubCategory;
  SoSFInt32 eventApplicationID;
  SoSFInt32 eventEntityID;
  SoSFInt32 eventNumber;
  SoSFInt32 eventSiteID;
  SoSFInt32 fireMissionIndex;
  SoSFBool fired1;
  SoSFBool fired2;
  SoSFTime firedTime;
  SoSFFloat firingRange;
  SoSFInt32 firingRate;
  SoSFInt32 forceID;
  SoSFInt32 fuse;
  SoSFVec3d geoCoords;
  SoMFString geoSystem;
  SoSFBool isActive;
  SoSFBool isCollided;
  SoSFBool isDetonated;
  SoSFBool isNetworkReader;
  SoSFBool isNetworkWriter;
  SoSFBool isRtpHeaderHeard;
  SoSFBool isStandAlone;
  SoSFVec3f linearAcceleration;
  SoSFVec3f linearVelocity;
  SoSFString marking;
  SoSFString multicastRelayHost;
  SoSFInt32 multicastRelayPort;
  SoSFInt32 munitionApplicationID;
  SoSFVec3f munitionEndPoint;
  SoSFInt32 munitionEntityID;
  SoSFInt32 munitionQuantity;
  SoSFInt32 munitionSiteID;
  SoSFVec3f munitionStartPoint;
  SoSFString networkMode;
  SoSFInt32 port;
  SoSFTime readInterval;
  SoSFRotation rotation;
  SoSFBool rtpHeaderExpected;
  SoSFVec3f scale;
  SoSFRotation scaleOrientation;
  SoSFFloat set_articulationParameterValue0;
  SoSFFloat set_articulationParameterValue1;
  SoSFFloat set_articulationParameterValue2;
  SoSFFloat set_articulationParameterValue3;
  SoSFFloat set_articulationParameterValue4;
  SoSFFloat set_articulationParameterValue5;
  SoSFFloat set_articulationParameterValue6;
  SoSFFloat set_articulationParameterValue7;
  SoSFInt32 siteID;
  SoSFTime timestamp;
  SoSFVec3f translation;
  SoSFInt32 warhead;
  SoSFTime writeInterval;

  void getBoundingBox(SoGetBoundingBoxAction * action) override;
  void getMatrix(SoGetMatrixAction * action) override;

protected:
  virtual ~SoX3DEspduTransform();

  SbMatrix makeMatrix(SoState * state) const override;
  void applyMatrix(SoState * state) override;
  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  friend class SoX3DEspduTransformP;
  friend class SoX3DDISEntityManagerP;
  void manage(const SoX3DPdu & pdu, SbBool rtp);
  static SbBool isKnown(const SoX3DPdu & pdu);
  SbMatrix makeLocalMatrix(void) const;

  SoX3DEspduTransformP * pimpl;
};

#endif // !COIN_SOX3DESPDUTRANSFORM_H
