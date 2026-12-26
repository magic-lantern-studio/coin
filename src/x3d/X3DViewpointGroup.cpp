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
  \class SoX3DViewpointGroup SoX3DViewpointGroup.h Inventor/X3Dnodes/SoX3DViewpointGroup.h
  \brief The SoX3DViewpointGroup class is the X3D ViewpointGroup node.

  \ingroup coin_X3Dnodes

  A group of viewpoints, or of other such groups, for the list an application has for them.
  SoX3DBrowser leaves out the viewpoints of groups which are not displayed, or can not be
  used from where the viewer is. Such a viewpoint can still be bound by its name or by an
  event. See ISO/IEC 19775-1, 23.4.6.
*/

/*!
  \var SoSFVec3f SoX3DViewpointGroup::center
  The center of the box in which the group can be used.
*/

/*!
  \var SoSFString SoX3DViewpointGroup::description
  A name for the user.
*/

/*!
  \var SoSFBool SoX3DViewpointGroup::displayed
  Whether the group is in the list.
*/

/*!
  \var SoSFBool SoX3DViewpointGroup::retainUserOffsets
  Whether the position of the viewer relative to a viewpoint should be kept. Not used,
  as for the field with this name of SoX3DViewpointNode.
*/

/*!
  \var SoSFVec3f SoX3DViewpointGroup::size
  The size of the box in which the group can be used. With 0 0 0 that is everywhere.
*/

#include <Inventor/X3Dnodes/SoX3DViewpointGroup.h>

#include <cmath>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DViewpointGroup);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DViewpointGroup::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DViewpointGroup);
}

/*!
  Constructor.
*/
SoX3DViewpointGroup::SoX3DViewpointGroup(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DViewpointGroup);
  SO_X3D_ADD_FIELDS_ViewpointGroup();
}

/*!
  Destructor.
*/
SoX3DViewpointGroup::~SoX3DViewpointGroup()
{
}

/*!
  Returns whether the group can be used by a viewer at the \a position, which is in
  the coordinate system of the group.
*/
SbBool
SoX3DViewpointGroup::isUsable(const SbVec3f & position) const
{
  const SbVec3f box = this->size.getValue();
  if (box == SbVec3f(0.0f, 0.0f, 0.0f)) return TRUE;
  const SbVec3f offset = position - this->center.getValue();
  for (int i = 0; i < 3; i++) if (std::fabs(offset[i]) * 2.0f > box[i]) return FALSE;
  return TRUE;
}

#endif // HAVE_X3D
