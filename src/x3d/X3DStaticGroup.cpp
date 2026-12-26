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
  \class SoX3DStaticGroup SoX3DStaticGroup.h Inventor/X3Dnodes/SoX3DStaticGroup.h
  \brief The SoX3DStaticGroup class is the X3D StaticGroup node.

  \ingroup coin_X3Dnodes

  A group with children which do not change. Coin does nothing special for it, as it makes
  render caches for all groups which stay the same. See ISO/IEC 19775-1, 10.4.3.
*/

/*!
  \var SoSFVec3f SoX3DStaticGroup::bboxCenter
  Center of the bounding box given by the author of the scene. This is only a
  hint, which Coin does not use: it computes the actual bounding box.
*/

/*!
  \var SoSFVec3f SoX3DStaticGroup::bboxSize
  Size of the bounding box given by the author of the scene, see \a bboxCenter.
  The default value, (-1, -1, -1), means it is not specified.
*/

#include <Inventor/X3Dnodes/SoX3DStaticGroup.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DStaticGroup);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DStaticGroup::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DStaticGroup);
}

/*!
  Constructor.
*/
SoX3DStaticGroup::SoX3DStaticGroup(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DStaticGroup);
  SO_X3D_ADD_FIELDS_StaticGroup();
}

/*!
  Destructor.
*/
SoX3DStaticGroup::~SoX3DStaticGroup()
{
}

#endif // HAVE_X3D
