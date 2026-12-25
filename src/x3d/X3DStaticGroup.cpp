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
