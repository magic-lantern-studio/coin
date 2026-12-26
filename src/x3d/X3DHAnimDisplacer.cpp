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
  \class SoX3DHAnimDisplacer SoX3DHAnimDisplacer.h Inventor/X3Dnodes/SoX3DHAnimDisplacer.h
  \brief The SoX3DHAnimDisplacer class is the X3D HAnimDisplacer node.

  \ingroup coin_X3Dnodes

  Moves points of the mesh of an SoX3DHAnimSegment, or of the skin of an SoX3DHAnimHumanoid.
  See ISO/IEC 19775-1, 26.3.1, and ISO/IEC 19774, 6.6.
*/

/*!
  \var SoSFNode SoX3DHAnimDisplacer::metadata
  Information about the node.
*/

/*!
  \var SoMFInt32 SoX3DHAnimDisplacer::coordIndex
  The points, as indices for the coordinates of the mesh.
*/

/*!
  \var SoMFVec3f SoX3DHAnimDisplacer::displacements
  How far each point is moved if \a weight is 1. This is in the coordinate system of the segment or joint.
*/

/*!
  \var SoSFString SoX3DHAnimDisplacer::name
  Names which identify features end with "_feature", those for movements with "_action", and those for
  a complete shape with "_config".
*/

/*!
  \var SoSFFloat SoX3DHAnimDisplacer::weight
  A factor for all displacements.
*/

#include <Inventor/X3Dnodes/SoX3DHAnimDisplacer.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DHAnimDisplacer);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DHAnimDisplacer::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DHAnimDisplacer);
}

/*!
  Constructor.
*/
SoX3DHAnimDisplacer::SoX3DHAnimDisplacer(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DHAnimDisplacer);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_HAnimDisplacer();
}

/*!
  Destructor.
*/
SoX3DHAnimDisplacer::~SoX3DHAnimDisplacer()
{
}

#endif // HAVE_X3D
