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
  \class SoX3DRadioPduNode SoX3DRadioPduNode.h Inventor/X3Dnodes/SoX3DRadioPduNode.h
  \brief The SoX3DRadioPduNode class is the base class for messages about radios.

  \ingroup coin_X3Dnodes

  The nodes SoX3DTransmitterPdu, SoX3DSignalPdu and SoX3DReceiverPdu send or receive messages about a radio of an entity, as defined by
  IEEE 1278 (DIS). See ISO/IEC 19775-1, 28.2.3. The SoGroup methods which change the children, like addChild(), can not be used.

  Coin must be compiled with \c HAVE_X3D_DIS. Otherwise, only "standAlone" is possible as \a networkMode.
*/

/*!
  \var SoSFNode SoX3DRadioPduNode::metadata
  Information about the node.
*/

/*!
  \var SoSFString SoX3DRadioPduNode::address
  The host name or IP address: a multicast group, the computer to send to, or "localhost" for programs on this computer. For
  others, the application must allow it, see SoX3DDB::setNetworkCallback().
*/

/*!
  \var SoSFInt32 SoX3DRadioPduNode::applicationID
  The number of the program in its site.
*/

/*!
  \var SoSFVec3f SoX3DRadioPduNode::bboxCenter
  Center of the bounding box given by the author of the scene. If there is a \a bboxSize, the symbol is drawn in it.
*/

/*!
  \var SoSFVec3f SoX3DRadioPduNode::bboxSize
  Size of the bounding box given by the author of the scene. The default value, (-1, -1, -1), means it is not specified.
*/

/*!
  \var SoSFBool SoX3DRadioPduNode::enabled
  Whether messages are sent or received.
*/

/*!
  \var SoSFInt32 SoX3DRadioPduNode::entityID
  The number of the entity in its program.
*/

/*!
  \var SoSFVec3d SoX3DRadioPduNode::geoCoords
  The place of the node, in the coordinate system \a geoSystem. With (0, 0, 0), the default, it is not used. See
  SoX3DGeoCoordinate.
*/

/*!
  \var SoMFString SoX3DRadioPduNode::geoSystem
  The spatial reference frame of \a geoCoords. See SoX3DGeoCoordinate.
*/

/*!
  \var SoSFBool SoX3DRadioPduNode::isActive
  Whether messages were received recently. It becomes \c FALSE after 12 seconds without one.
*/

/*!
  \var SoSFBool SoX3DRadioPduNode::isNetworkReader
  Event for \a networkMode "networkReader".
*/

/*!
  \var SoSFBool SoX3DRadioPduNode::isNetworkWriter
  Event for \a networkMode "networkWriter".
*/

/*!
  \var SoSFBool SoX3DRadioPduNode::isRtpHeaderHeard
  Whether the last message had an RTP header.
*/

/*!
  \var SoSFBool SoX3DRadioPduNode::isStandAlone
  Event for \a networkMode "standAlone".
*/

/*!
  \var SoSFString SoX3DRadioPduNode::multicastRelayHost
  The computer which is used instead of \a address if multicast is not possible, or an empty string.
*/

/*!
  \var SoSFInt32 SoX3DRadioPduNode::multicastRelayPort
  The port for \a multicastRelayHost.
*/

/*!
  \var SoSFString SoX3DRadioPduNode::networkMode
  "standAlone" for no messages, "networkReader" to receive them, or "networkWriter" to send them.
*/

/*!
  \var SoSFInt32 SoX3DRadioPduNode::port
  The UDP port.
*/

/*!
  \var SoSFInt32 SoX3DRadioPduNode::radioID
  The number of the radio of the entity.
*/

/*!
  \var SoSFFloat SoX3DRadioPduNode::readInterval
  The time between updates of the fields, in seconds. With 0, nothing is received.
*/

/*!
  \var SoSFBool SoX3DRadioPduNode::rtpHeaderExpected
  Whether messages are sent with an RTP header. When they are received, both kinds are used.
*/

/*!
  \var SoSFInt32 SoX3DRadioPduNode::siteID
  The number of the site.
*/

/*!
  \var SoSFTime SoX3DRadioPduNode::timestamp
  The time when the last message arrived.
*/

/*!
  \var SoSFInt32 SoX3DRadioPduNode::whichGeometry
  What is drawn: nothing for -1, a text with the values for 0, and otherwise a symbol.
*/

/*!
  \var SoSFFloat SoX3DRadioPduNode::writeInterval
  The time between messages, in seconds. With 0, the state is not sent.
*/

#include <Inventor/X3Dnodes/SoX3DRadioPduNode.h>

#include <vector>

#include <Inventor/SbName.h>
#include <Inventor/SbString.h>
#include <Inventor/X3Dnodes/SoX3DAppearance.h>
#include <Inventor/X3Dnodes/SoX3DFontStyle.h>
#include <Inventor/X3Dnodes/SoX3DGeoLocation.h>
#include <Inventor/X3Dnodes/SoX3DMaterial.h>
#include <Inventor/X3Dnodes/SoX3DShape.h>
#include <Inventor/X3Dnodes/SoX3DText.h>
#include <Inventor/X3Dnodes/SoX3DTransform.h>
#include <Inventor/misc/SoChildList.h>

#include "coindefs.h"
#include "x3d/SoX3DChildListP.h"
#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DPduClientP.h"

class SoX3DRadioPduNodeP : public SoX3DPduClient {
public:
  SoX3DRadioPduNodeP(SoX3DRadioPduNode * owner) : SoX3DPduClient(owner), master(owner) { }

  SbBool accepts(const SoX3DPdu & pdu) const override {
    return pdu.type == this->master->getPduType() && pdu.radio == (this->master->radioID.getValue() & 0xffff);
  }
  void apply(const SoX3DPdu & pdu, const double COIN_UNUSED_ARG(time)) override { this->master->applyPdu(pdu); }
  void send(void) override {
    SoX3DPdu pdu(SoX3DPdu::Type(this->master->getPduType()));
    pdu.radio = this->master->radioID.getValue();
    this->master->fillPdu(pdu);
    this->write(pdu);
  }
  SoNode * createContent(void) const;

  SoX3DRadioPduNode * master;
  SoX3DChildList children;
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_ABSTRACT_SOURCE(SoX3DRadioPduNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DRadioPduNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DRadioPduNode);
}

/*!
  Constructor.
*/
SoX3DRadioPduNode::SoX3DRadioPduNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DRadioPduNode);
  PRIVATE(this) = new SoX3DRadioPduNodeP(this);
}

/*!
  Destructor.
*/
SoX3DRadioPduNode::~SoX3DRadioPduNode()
{
  SoX3DRadioPduNodeP * pimplp = PRIVATE(this);
  PRIVATE(this) = NULL;
  pimplp->close();
  delete pimplp;
}

/*!
  \fn int SoX3DRadioPduNode::getPduType(void) const
  Implemented in subclasses to return the number of the message type.
*/

/*!
  \fn void SoX3DRadioPduNode::fillPdu(SoX3DPdu & pdu) const
  Implemented in subclasses to put the values of the fields into a message.
*/

/*!
  \fn void SoX3DRadioPduNode::applyPdu(const SoX3DPdu & pdu)
  Implemented in subclasses to set the fields to the values of a message.
*/

/*!
  \fn SoNode * SoX3DRadioPduNode::createSymbol(void) const
  Implemented in subclasses to return a new node for the symbol, which fits into a box from -0.5 to 0.5.
*/

/*!
  \fn SbString SoX3DRadioPduNode::getStateText(void) const
  Implemented in subclasses to return the last line of the text.
*/

SoNode *
SoX3DRadioPduNodeP::createContent(void) const
{
  const SoX3DRadioPduNode * node = this->master;
  const int which = node->whichGeometry.getValue();
  if (which == -1) return NULL;
  SoNode * content;
  if (which == 0) {
    SoX3DText * text = new SoX3DText;
    SbString line = node->getTypeId().getName().getString();
    line = line.getSubString(line.find("X3D") == 0 ? 3 : 0);
    text->string.set1Value(0, line);
    line.sprintf("%d %d %d, %d", node->siteID.getValue(), node->applicationID.getValue(), node->entityID.getValue(),
                 node->radioID.getValue());
    text->string.set1Value(1, line);
    text->string.set1Value(2, node->getStateText());
    SoX3DFontStyle * style = new SoX3DFontStyle;
    style->justify.setValue("MIDDLE");
    text->fontStyle = style;
    SoX3DShape * shape = new SoX3DShape;
    SoX3DAppearance * appearance = new SoX3DAppearance;
    appearance->material = new SoX3DMaterial;
    shape->appearance = appearance;
    shape->geometry = text;
    content = shape;
  }
  else {
    SoX3DTransform * transform = new SoX3DTransform;
    const SbVec3f size = node->bboxSize.getValue();
    if (size[0] >= 0.0f && size[1] >= 0.0f && size[2] >= 0.0f) {
      transform->translation = node->bboxCenter.getValue();
      // A scale of 0 is not possible.
      transform->scale.setValue(SbMax(size[0], 1e-6f), SbMax(size[1], 1e-6f), SbMax(size[2], 1e-6f));
    }
    transform->children = node->createSymbol();
    content = transform;
  }
  if (node->geoCoords.getValue() == SbVec3d(0.0, 0.0, 0.0)) return content;
  SoX3DGeoLocation * location = new SoX3DGeoLocation;
  location->geoCoords = node->geoCoords.getValue();
  location->geoSystem = node->geoSystem;
  location->children = content;
  return location;
}

// Doc in parent
SoChildList *
SoX3DRadioPduNode::getChildren(void) const
{
  // The fields do not exist any more if the node is being destroyed.
  if (PRIVATE(this) && this->getTypeId() != SoX3DRadioPduNode::getClassTypeId() && !PRIVATE(this)->children.isValid()) {
    std::vector<SoNode *> nodes;
    SoNode * content = PRIVATE(this)->createContent();
    if (content) {
      content->ref();
      nodes.push_back(content);
    }
    PRIVATE(this)->children.update(*SoGroup::children, nodes);
    if (content) content->unref();
    so_x3d_structure_version++;
  }
  return SoGroup::children;
}

// Doc in parent
void
SoX3DRadioPduNode::doAction(SoAction * action)
{
  (void) this->getChildren();
  inherited::doAction(action);
}

// Doc in parent
void
SoX3DRadioPduNode::callback(SoCallbackAction * action)
{
  (void) this->getChildren();
  inherited::callback(action);
}

// Doc in parent
void
SoX3DRadioPduNode::getBoundingBox(SoGetBoundingBoxAction * action)
{
  (void) this->getChildren();
  inherited::getBoundingBox(action);
}

// Doc in parent
void
SoX3DRadioPduNode::rayPick(SoRayPickAction * action)
{
  (void) this->getChildren();
  inherited::rayPick(action);
}

// Doc in parent
void
SoX3DRadioPduNode::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  (void) this->getChildren();
  inherited::getPrimitiveCount(action);
}

// Doc in parent
void
SoX3DRadioPduNode::GLRenderBelowPath(SoGLRenderAction * action)
{
  (void) this->getChildren();
  inherited::GLRenderBelowPath(action);
}

// Doc in parent
void
SoX3DRadioPduNode::GLRenderInPath(SoGLRenderAction * action)
{
  (void) this->getChildren();
  inherited::GLRenderInPath(action);
}

// Doc in parent
void
SoX3DRadioPduNode::getMatrix(SoGetMatrixAction * action)
{
  (void) this->getChildren();
  inherited::getMatrix(action);
}

// The children are only for drawing, so they are not read, written or copied.

// Doc in parent
void
SoX3DRadioPduNode::write(SoWriteAction * action)
{
  SoNode::write(action);
}

// Doc in parent
void
SoX3DRadioPduNode::addWriteReference(SoOutput * out, SbBool isfromfield)
{
  SoNode::addWriteReference(out, isfromfield);
}

// Doc in parent
SbBool
SoX3DRadioPduNode::readInstance(SoInput * in, unsigned short flags)
{
  const SbBool ok = SoNode::readInstance(in, flags);
  PRIVATE(this)->children.invalidate();
  return ok;
}

// Doc in parent
void
SoX3DRadioPduNode::copyContents(const SoFieldContainer * from, SbBool copyconnections)
{
  SoNode::copyContents(from, copyconnections);
  PRIVATE(this)->children.invalidate();
}

// Doc in parent
void
SoX3DRadioPduNode::notify(SoNotList * list)
{
  if (PRIVATE(this)) {
    if (PRIVATE(this)->children.isUpdating()) return;
    // The text has the values of many fields. The symbol only depends on a few.
    const SoField * field = list->getLastField();
    if (list->getLastRec()->getType() != SoNotRec::PARENT &&
        (this->whichGeometry.getValue() == 0 || field == &this->whichGeometry || field == &this->geoCoords ||
         field == &this->geoSystem || field == &this->bboxCenter || field == &this->bboxSize)) {
      PRIVATE(this)->children.invalidate();
    }
  }
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
