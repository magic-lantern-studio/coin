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
  \class SoX3DTextureCoordinate3D SoX3DTextureCoordinate3D.h Inventor/X3Dnodes/SoX3DTextureCoordinate3D.h
  \brief The SoX3DTextureCoordinate3D class is the X3D TextureCoordinate3D node.

  \ingroup coin_X3Dnodes

  Coordinates for 3D textures. See ISO/IEC 19775-1, 33.4.4.
*/

/*!
  \var SoSFNode SoX3DTextureCoordinate3D::metadata
  Information about the node.
*/

/*!
  \var SoMFVec3f SoX3DTextureCoordinate3D::point
  The coordinates.
*/

#include <Inventor/X3Dnodes/SoX3DTextureCoordinate3D.h>

#include <Inventor/actions/SoCallbackAction.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/actions/SoGetPrimitiveCountAction.h>
#include <Inventor/actions/SoPickAction.h>
#include <Inventor/elements/SoGLMultiTextureCoordinateElement.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DTextureUnitsP.h"

SO_NODE_SOURCE(SoX3DTextureCoordinate3D);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTextureCoordinate3D::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTextureCoordinate3D);
}

/*!
  Constructor.
*/
SoX3DTextureCoordinate3D::SoX3DTextureCoordinate3D(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTextureCoordinate3D);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_TextureCoordinate3D();
}

/*!
  Destructor.
*/
SoX3DTextureCoordinate3D::~SoX3DTextureCoordinate3D()
{
}

// Doc in parent
void
SoX3DTextureCoordinate3D::doAction(SoAction * action)
{
  SoMultiTextureCoordinateElement::set3(action->getState(), this,
                                        SoX3DTextureUnits::get(action->getState()),
                                        this->point.getNum(), this->point.getValues(0));
}

// Doc in parent
void
SoX3DTextureCoordinate3D::GLRender(SoGLRenderAction * action)
{
  // Turn off generation of texture coordinates.
  SoGLMultiTextureCoordinateElement::setTexGen(action->getState(), this,
                                               SoX3DTextureUnits::get(action->getState()), NULL);
  SoX3DTextureCoordinate3D::doAction(action);
}

// Doc in parent
void
SoX3DTextureCoordinate3D::callback(SoCallbackAction * action)
{
  SoX3DTextureCoordinate3D::doAction(action);
}

// Doc in parent
void
SoX3DTextureCoordinate3D::pick(SoPickAction * action)
{
  SoX3DTextureCoordinate3D::doAction(action);
}

// Doc in parent
void
SoX3DTextureCoordinate3D::getPrimitiveCount(SoGetPrimitiveCountAction * action)
{
  SoX3DTextureCoordinate3D::doAction(action);
}

#endif // HAVE_X3D
