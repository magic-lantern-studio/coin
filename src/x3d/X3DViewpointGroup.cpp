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
