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
  \class SoX3DFogCoordinate SoX3DFogCoordinate.h Inventor/X3Dnodes/SoX3DFogCoordinate.h
  \brief The SoX3DFogCoordinate class is the X3D FogCoordinate node.

  \ingroup coin_X3Dnodes

  How much fog there is at each vertex of a shape, instead of the distance to the viewer.
  It only has an effect if there is a fog node. See ISO/IEC 19775-1, 24.4.3.
*/

/*!
  \var SoSFNode SoX3DFogCoordinate::metadata
  Information about the node.
*/

/*!
  \var SoMFFloat SoX3DFogCoordinate::depth
  From 0, where there is no fog, to 1, where nothing else than the fog is visible. If there
  are more vertices, the last value is used for the rest.
*/

#include <Inventor/X3Dnodes/SoX3DFogCoordinate.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DFogCoordinate);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DFogCoordinate::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DFogCoordinate);
}

/*!
  Constructor.
*/
SoX3DFogCoordinate::SoX3DFogCoordinate(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DFogCoordinate);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_FogCoordinate();
}

/*!
  Destructor.
*/
SoX3DFogCoordinate::~SoX3DFogCoordinate()
{
}



#endif // HAVE_X3D
