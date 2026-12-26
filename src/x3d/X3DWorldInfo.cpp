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
  \class SoX3DWorldInfo SoX3DWorldInfo.h Inventor/X3Dnodes/SoX3DWorldInfo.h
  \brief The SoX3DWorldInfo class is the X3D WorldInfo node.

  \ingroup coin_X3Dnodes

  Documentation of the scene. It does not affect rendering. See ISO/IEC
  19775-1, 7.4.
*/

/*!
  \var SoSFNode SoX3DWorldInfo::metadata
  Information about the node.
*/

/*!
  \var SoMFString SoX3DWorldInfo::info
  Any information, for instance about the author and copyright.
*/

/*!
  \var SoSFString SoX3DWorldInfo::title
  The title of the scene.
*/

#include <Inventor/X3Dnodes/SoX3DWorldInfo.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DWorldInfo);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DWorldInfo::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DWorldInfo);
}

/*!
  Constructor.
*/
SoX3DWorldInfo::SoX3DWorldInfo(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DWorldInfo);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_WorldInfo();
}

/*!
  Destructor.
*/
SoX3DWorldInfo::~SoX3DWorldInfo()
{
}

#endif // HAVE_X3D
