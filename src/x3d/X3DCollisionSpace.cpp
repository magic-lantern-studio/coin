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
  \class SoX3DCollisionSpace SoX3DCollisionSpace.h Inventor/X3Dnodes/SoX3DCollisionSpace.h
  \brief The SoX3DCollisionSpace class is the X3D CollisionSpace node.

  \ingroup coin_X3Dnodes

  A group of collidable objects. See ISO/IEC 19775-1, 37.4.6.
*/

/*!
  \var SoMFNode SoX3DCollisionSpace::collidables
  The objects, which are SoX3DNBodyCollidableNode and SoX3DNBodyCollisionSpaceNode nodes.
*/

/*!
  \var SoSFBool SoX3DCollisionSpace::useGeometry
  Whether the exact geometry is used. If it is \c FALSE, geometry other than an SoX3DBox, SoX3DSphere or SoX3DCylinder is
  replaced by a box around it.
*/

#include <Inventor/X3Dnodes/SoX3DCollisionSpace.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DCollisionSpace);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DCollisionSpace::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DCollisionSpace);
}

/*!
  Constructor.
*/
SoX3DCollisionSpace::SoX3DCollisionSpace(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DCollisionSpace);
  SO_X3D_ADD_FIELDS_CollisionSpace();
}

/*!
  Destructor.
*/
SoX3DCollisionSpace::~SoX3DCollisionSpace()
{
}

#endif // HAVE_X3D
