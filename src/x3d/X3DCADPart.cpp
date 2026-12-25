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
  \class SoX3DCADPart SoX3DCADPart.h Inventor/X3Dnodes/SoX3DCADPart.h
  \brief The SoX3DCADPart class is the X3D CADPart node.

  \ingroup coin_X3Dnodes

  A part of a CAD model, with its own coordinate system. The children are
  SoX3DCADFace nodes. The transformation works as for SoX3DTransform. See ISO/IEC
  19775-1, 32.4.4.
*/

/*!
  \var SoSFVec3f SoX3DCADPart::center
  The center of rotation and scaling.
*/

/*!
  \var SoSFString SoX3DCADPart::name
  The name of the part.
*/

/*!
  \var SoSFRotation SoX3DCADPart::rotation
  The rotation, done after scaling.
*/

/*!
  \var SoSFVec3f SoX3DCADPart::scale
  The scale factors. They should be larger than 0.
*/

/*!
  \var SoSFRotation SoX3DCADPart::scaleOrientation
  A rotation of the coordinate system in which scaling is done.
*/

/*!
  \var SoSFVec3f SoX3DCADPart::translation
  The distance to move, done after rotation.
*/

#include <Inventor/X3Dnodes/SoX3DCADPart.h>

#include <Inventor/SbMatrix.h>

#include "coindefs.h"
#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DCADPart);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DCADPart::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DCADPart);
}

/*!
  Constructor.
*/
SoX3DCADPart::SoX3DCADPart(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DCADPart);
  // The fields of the grouping nodes are there already.
  SO_X3D_ADD_FIELDS_Transform();
  SO_X3D_ADD_FIELDS_X3DProductStructureChildNode();
}

/*!
  Destructor.
*/
SoX3DCADPart::~SoX3DCADPart()
{
}

// Doc in parent
SbMatrix
SoX3DCADPart::makeMatrix(SoState * COIN_UNUSED_ARG(state)) const
{
  SbMatrix matrix;
  matrix.setTransform(this->translation.getValue(), this->rotation.getValue(),
                      this->scale.getValue(), this->scaleOrientation.getValue(),
                      this->center.getValue());
  return matrix;
}

#endif // HAVE_X3D
