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

#ifndef COIN_SOX3DRADIOPDUNODE_H
#define COIN_SOX3DRADIOPDUNODE_H

#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoSubNode.h>
#include <Inventor/fields/SoMFString.h>
#include <Inventor/fields/SoSFBool.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFInt32.h>
#include <Inventor/fields/SoSFNode.h>
#include <Inventor/fields/SoSFString.h>
#include <Inventor/fields/SoSFTime.h>
#include <Inventor/fields/SoSFVec3d.h>
#include <Inventor/fields/SoSFVec3f.h>

class SbString;
class SoX3DPdu;
class SoX3DRadioPduNodeP;

class COIN_DLL_API SoX3DRadioPduNode : public SoSeparator {
  typedef SoSeparator inherited;
  SO_NODE_ABSTRACT_HEADER(SoX3DRadioPduNode);

public:
  static void initClass(void);

  SoSFNode metadata;
  SoSFString address;
  SoSFInt32 applicationID;
  SoSFVec3f bboxCenter;
  SoSFVec3f bboxSize;
  SoSFBool enabled;
  SoSFInt32 entityID;
  SoSFVec3d geoCoords;
  SoMFString geoSystem;
  SoSFBool isActive;
  SoSFBool isNetworkReader;
  SoSFBool isNetworkWriter;
  SoSFBool isRtpHeaderHeard;
  SoSFBool isStandAlone;
  SoSFString multicastRelayHost;
  SoSFInt32 multicastRelayPort;
  SoSFString networkMode;
  SoSFInt32 port;
  SoSFInt32 radioID;
  SoSFFloat readInterval;
  SoSFBool rtpHeaderExpected;
  SoSFInt32 siteID;
  SoSFTime timestamp;
  SoSFInt32 whichGeometry;
  SoSFFloat writeInterval;

  SoChildList * getChildren(void) const override;

  void doAction(SoAction * action) override;
  void callback(SoCallbackAction * action) override;
  void getBoundingBox(SoGetBoundingBoxAction * action) override;
  void rayPick(SoRayPickAction * action) override;
  void getPrimitiveCount(SoGetPrimitiveCountAction * action) override;
  void GLRenderBelowPath(SoGLRenderAction * action) override;
  void GLRenderInPath(SoGLRenderAction * action) override;
  void getMatrix(SoGetMatrixAction * action) override;
  void write(SoWriteAction * action) override;
  void addWriteReference(SoOutput * out, SbBool isfromfield = FALSE) override;
  void notify(SoNotList * list) override;

protected:
  SoX3DRadioPduNode(void);
  virtual ~SoX3DRadioPduNode();

  // The type of the message, a name, and what is specific to the node.
  virtual int getPduType(void) const = 0;
  virtual void fillPdu(SoX3DPdu & pdu) const = 0;
  virtual void applyPdu(const SoX3DPdu & pdu) = 0;
  virtual SoNode * createSymbol(void) const = 0;
  virtual SbString getStateText(void) const = 0;

  SbBool readInstance(SoInput * in, unsigned short flags) override;
  void copyContents(const SoFieldContainer * from, SbBool copyconnections) override;

private:
  friend class SoX3DRadioPduNodeP;
  SoX3DRadioPduNodeP * pimpl;
};

#endif // !COIN_SOX3DRADIOPDUNODE_H
