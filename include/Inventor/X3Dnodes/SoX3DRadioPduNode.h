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
