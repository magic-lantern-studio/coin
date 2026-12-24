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
  \class SoX3DTextureCoordinate SoX3DTextureCoordinate.h Inventor/X3Dnodes/SoX3DTextureCoordinate.h
  \brief The SoX3DTextureCoordinate class is the X3D TextureCoordinate node.

  \ingroup coin_X3Dnodes

  A set of 2D texture coordinates, for the \a texCoord field of geometry nodes.
  See ISO/IEC 19775-1, 18.4.7.
*/

/*!
  \var SoSFNode SoX3DTextureCoordinate::metadata
  Information about the node.
*/

/*!
  \var SoMFVec2f SoX3DTextureCoordinate::point
  The texture coordinates.
*/

#include <Inventor/X3Dnodes/SoX3DTextureCoordinate.h>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoPickAction.h>
#include <Inventor/elements/SoGLMultiTextureCoordinateElement.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DTextureUnitsP.h"

SO_NODE_SOURCE(SoX3DTextureCoordinate);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTextureCoordinate::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTextureCoordinate);
}

/*!
  Constructor.
*/
SoX3DTextureCoordinate::SoX3DTextureCoordinate(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTextureCoordinate);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_TextureCoordinate();
}

/*!
  Destructor.
*/
SoX3DTextureCoordinate::~SoX3DTextureCoordinate()
{
}

// Doc in parent
void
SoX3DTextureCoordinate::doAction(SoAction * action)
{
  SoMultiTextureCoordinateElement::set2(action->getState(), this,
                                        SoX3DTextureUnits::get(action->getState()),
                                        this->point.getNum(), this->point.getValues(0));
}

// Doc in parent
void
SoX3DTextureCoordinate::GLRender(SoGLRenderAction * action)
{
  // Turn off generation of texture coordinates.
  SoGLMultiTextureCoordinateElement::setTexGen(action->getState(), this,
                                               SoX3DTextureUnits::get(action->getState()), NULL);
  SoX3DTextureCoordinate::doAction(action);
}

// Doc in parent
void
SoX3DTextureCoordinate::callback(SoCallbackAction * action)
{
  SoX3DTextureCoordinate::doAction(action);
}

// Doc in parent
void
SoX3DTextureCoordinate::pick(SoPickAction * action)
{
  SoX3DTextureCoordinate::doAction(action);
}

// Doc in parent
void
SoX3DTextureCoordinate::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoX3DTextureCoordinate::doAction(action);
}

#endif // HAVE_X3D
