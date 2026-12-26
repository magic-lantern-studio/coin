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
