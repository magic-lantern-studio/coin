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
