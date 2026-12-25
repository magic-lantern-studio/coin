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
  \class SoX3DViewpointNode SoX3DViewpointNode.h Inventor/X3Dnodes/SoX3DViewpointNode.h
  \brief The SoX3DViewpointNode class is the base class for X3D viewpoints.

  \ingroup coin_X3Dnodes

  See ISO/IEC 19775-1, 23.3.1.
*/

/*!
  \var SoSFString SoX3DViewpointNode::description
  Name for the user, for a menu of viewpoints.
*/

/*!
  \var SoSFBool SoX3DViewpointNode::jump
  Whether the camera moves to the viewpoint when it is bound.
*/

/*!
  \var SoSFRotation SoX3DViewpointNode::orientation
  The orientation, relative to looking along the negative z axis.
*/

/*!
  \var SoSFBool SoX3DViewpointNode::retainUserOffsets
  Whether the movements by the user are kept when the viewpoint is bound
  again. Not used yet.
*/

#include <Inventor/X3Dnodes/SoX3DViewpointNode.h>

#include <Inventor/SbMatrix.h>
#include <Inventor/SbVec3f.h>
#include <Inventor/nodes/SoCamera.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DViewpointNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DViewpointNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DViewpointNode);
}

/*!
  Constructor.
*/
SoX3DViewpointNode::SoX3DViewpointNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DViewpointNode);
  SO_X3D_ADD_FIELDS_X3DViewpointNode();
}

/*!
  Destructor.
*/
SoX3DViewpointNode::~SoX3DViewpointNode()
{
}

/*!
  \fn void SoX3DViewpointNode::setupCamera(SoCamera * camera, const SbMatrix & matrix) const
  Sets the fields of \a camera to those of the viewpoint, except for the
  distances to the near and far planes. The \a matrix is the one of the coordinate
  system of the viewpoint, such as from SoGetMatrixAction.
*/

/*!
  Sets the position and orientation of \a camera, for a \a position and \a centerofrotation
  in the coordinate system of the viewpoint.
*/
void
SoX3DViewpointNode::placeCamera(SoCamera * camera, const SbMatrix & matrix, const SbVec3f & position,
                                const SbVec3f & centerofrotation) const
{
  SbVec3f eye, center, translation, scale;
  SbRotation rotation, scaleorientation;
  matrix.multVecMatrix(position, eye);
  matrix.multVecMatrix(centerofrotation, center);
  matrix.getTransform(translation, rotation, scale, scaleorientation);

  camera->position = eye;
  camera->orientation = this->orientation.getValue() * rotation;
  const float distance = (center - eye).length();
  camera->focalDistance = distance > 0.0f ? distance : 1.0f;
}

#endif // HAVE_X3D
