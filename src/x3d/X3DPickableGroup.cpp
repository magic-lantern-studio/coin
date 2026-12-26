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
  \class SoX3DPickableGroup SoX3DPickableGroup.h Inventor/X3Dnodes/SoX3DPickableGroup.h
  \brief The SoX3DPickableGroup class is the X3D PickableGroup node.

  \ingroup coin_X3Dnodes

  A group which can limit which pick sensors find its children. If there are several of them
  above a shape, all must allow it. This has no effect on touch sensors. See SoX3DPickSensorNode,
  and ISO/IEC 19775-1, 38.4.2.
*/

/*!
  \var SoMFString SoX3DPickableGroup::objectType
  Names for the kind of objects in the group. They are found by the sensors with the same names
  in their \a objectType. With "ALL", they are found by all sensors, and with "NONE" by none.
*/

/*!
  \var SoSFBool SoX3DPickableGroup::pickable
  Whether the children can be found at all.
*/

#include <Inventor/X3Dnodes/SoX3DPickableGroup.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DPickableGroup);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DPickableGroup::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DPickableGroup);
}

/*!
  Constructor.
*/
SoX3DPickableGroup::SoX3DPickableGroup(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DPickableGroup);
  SO_X3D_ADD_FIELDS_PickableGroup();
}

/*!
  Destructor.
*/
SoX3DPickableGroup::~SoX3DPickableGroup()
{
}

#endif // HAVE_X3D
