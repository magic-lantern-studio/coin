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
  \class SoX3DNormal SoX3DNormal.h Inventor/X3Dnodes/SoX3DNormal.h
  \brief The SoX3DNormal class is the X3D Normal node.

  \ingroup coin_X3Dnodes

  A set of normal vectors, for the \a normal field of geometry nodes. See
  ISO/IEC 19775-1, 11.4.10.
*/

/*!
  \var SoSFNode SoX3DNormal::metadata
  Information about the node.
*/

/*!
  \var SoMFVec3f SoX3DNormal::vector
  The normal vectors. They should have unit length.
*/

#include <Inventor/X3Dnodes/SoX3DNormal.h>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoPickAction.h>
#include <Inventor/elements/SoNormalElement.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DNormal);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DNormal::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DNormal);
}

/*!
  Constructor.
*/
SoX3DNormal::SoX3DNormal(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DNormal);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_Normal();
}

/*!
  Destructor.
*/
SoX3DNormal::~SoX3DNormal()
{
}

// Doc in parent
void
SoX3DNormal::doAction(SoAction * action)
{
  SoNormalElement::set(action->getState(), this,
                       this->vector.getNum(), this->vector.getValues(0));
}

// Doc in parent
void
SoX3DNormal::GLRender(SoGLRenderAction * action)
{
  SoX3DNormal::doAction(action);
}

// Doc in parent
void
SoX3DNormal::callback(SoCallbackAction * action)
{
  SoX3DNormal::doAction(action);
}

// Doc in parent
void
SoX3DNormal::pick(SoPickAction * action)
{
  SoX3DNormal::doAction(action);
}

// Doc in parent
void
SoX3DNormal::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoX3DNormal::doAction(action);
}

#endif // HAVE_X3D
