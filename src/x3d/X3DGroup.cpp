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
  \class SoX3DGroup SoX3DGroup.h Inventor/X3Dnodes/SoX3DGroup.h
  \brief The SoX3DGroup class is the X3D Group node.

  \ingroup coin_X3Dnodes

  It contains children nodes without introducing a new transformation. See
  ISO/IEC 19775-1, 10.4.1.
*/

#include <Inventor/X3Dnodes/SoX3DGroup.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DGroup);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DGroup::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DGroup);
}

/*!
  Constructor.
*/
SoX3DGroup::SoX3DGroup(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DGroup);
  SO_X3D_ADD_FIELDS_Group();
}

/*!
  Destructor.
*/
SoX3DGroup::~SoX3DGroup()
{
}

#endif // HAVE_X3D
