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
  \class SoX3DCoordinateDouble SoX3DCoordinateDouble.h Inventor/X3Dnodes/SoX3DCoordinateDouble.h
  \brief The SoX3DCoordinateDouble class is the X3D CoordinateDouble node.

  \ingroup coin_X3Dnodes

  Coordinates with double precision, for shapes which use an SoX3DCoordinate node. They are
  kept in this precision, but the shapes are drawn with single precision, as all of Coin.
  See ISO/IEC 19775-1, 11.4.6.
*/

/*!
  \var SoSFNode SoX3DCoordinateDouble::metadata
  Information about the node.
*/

/*!
  \var SoMFVec3d SoX3DCoordinateDouble::point
  The coordinates.
*/

#include <Inventor/X3Dnodes/SoX3DCoordinateDouble.h>

#include <vector>

#include <Inventor/SbVec3f.h>
#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetBoundingBoxAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoPickAction.h>
#include <Inventor/elements/SoCoordinateElement.h>

#include "x3d/SoX3DMacrosP.h"

#ifdef COIN_THREADSAFE
#include <Inventor/threads/SbMutex.h>
#endif // COIN_THREADSAFE

class SoX3DCoordinateDoubleP {
public:
  SoX3DCoordinateDoubleP(void) : valid(FALSE) { }
  std::vector<SbVec3f> points;
  SbBool valid;
#ifdef COIN_THREADSAFE
  SbMutex mutex;
#endif // COIN_THREADSAFE
};

#define PRIVATE(obj) ((obj)->pimpl)

SO_NODE_SOURCE(SoX3DCoordinateDouble);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DCoordinateDouble::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DCoordinateDouble);
}

/*!
  Constructor.
*/
SoX3DCoordinateDouble::SoX3DCoordinateDouble(void)
{
  PRIVATE(this) = new SoX3DCoordinateDoubleP;
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DCoordinateDouble);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_CoordinateDouble();
}

/*!
  Destructor.
*/
SoX3DCoordinateDouble::~SoX3DCoordinateDouble()
{
  delete PRIVATE(this);
}

/*!
  Returns the points with single precision, which is what the shapes use.
*/
const SbVec3f *
SoX3DCoordinateDouble::getPoints(void)
{
#ifdef COIN_THREADSAFE
  PRIVATE(this)->mutex.lock();
#endif // COIN_THREADSAFE
  if (!PRIVATE(this)->valid) {
    PRIVATE(this)->valid = TRUE;
    PRIVATE(this)->points.resize(size_t(this->point.getNum()));
    const SbVec3d * values = this->point.getValues(0);
    for (size_t i = 0; i < PRIVATE(this)->points.size(); i++) PRIVATE(this)->points[i].setValue(values[i]);
  }
  const SbVec3f * points = PRIVATE(this)->points.empty() ? NULL : &PRIVATE(this)->points[0];
#ifdef COIN_THREADSAFE
  PRIVATE(this)->mutex.unlock();
#endif // COIN_THREADSAFE
  return points;
}

// Doc in parent
void
SoX3DCoordinateDouble::doAction(SoAction * action)
{
  SoCoordinateElement::set3(action->getState(), this,
                            this->point.getNum(), this->getPoints());
}

// Doc in parent
void
SoX3DCoordinateDouble::GLRender(SoGLRenderAction * action)
{
  SoX3DCoordinateDouble::doAction(action);
}

// Doc in parent
void
SoX3DCoordinateDouble::callback(SoCallbackAction * action)
{
  SoX3DCoordinateDouble::doAction(action);
}

// Doc in parent
void
SoX3DCoordinateDouble::getBoundingBox(SoGetBoundingBoxAction * action)
{
  SoX3DCoordinateDouble::doAction(action);
}

// Doc in parent
void
SoX3DCoordinateDouble::pick(SoPickAction * action)
{
  SoX3DCoordinateDouble::doAction(action);
}

// Doc in parent
void
SoX3DCoordinateDouble::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoX3DCoordinateDouble::doAction(action);
}

// Doc in parent
void
SoX3DCoordinateDouble::notify(SoNotList * list)
{
  PRIVATE(this)->valid = FALSE;
  inherited::notify(list);
}

#undef PRIVATE

#endif // HAVE_X3D
