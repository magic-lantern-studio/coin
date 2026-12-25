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
  \class SoX3DChaserNode SoX3DChaserNode.h Inventor/X3Dnodes/SoX3DChaserNode.h
  \brief The SoX3DChaserNode class is the base class for the X3D chaser nodes.

  \ingroup coin_X3Dnodes

  The transition to a new destination takes a fixed time. If there is another destination before
  its end, both transitions are added. See ISO/IEC 19775-1, 39.3.1.
*/

/*!
  \var SoSFTime SoX3DChaserNode::duration
  How long a transition takes. With 0, there is none, and the value is the destination.
*/

#include <Inventor/X3Dnodes/SoX3DChaserNode.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DChaserNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DChaserNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DChaserNode);
}

/*!
  Constructor.
*/
SoX3DChaserNode::SoX3DChaserNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DChaserNode);
  SO_X3D_ADD_FIELDS_X3DChaserNode();
}

/*!
  Destructor.
*/
SoX3DChaserNode::~SoX3DChaserNode()
{
}

#endif // HAVE_X3D
