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
  \class SoX3DComposableVolumeRenderStyleNode SoX3DComposableVolumeRenderStyleNode.h Inventor/X3Dnodes/SoX3DComposableVolumeRenderStyleNode.h
  \brief The SoX3DComposableVolumeRenderStyleNode class is the base class of the X3D styles for volumes which can be combined.

  \ingroup coin_X3Dnodes

  These styles can follow each other in an SoX3DComposedVolumeStyle. See ISO/IEC 19775-1, 41.3.1.
*/

#include <Inventor/X3Dnodes/SoX3DComposableVolumeRenderStyleNode.h>


#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DComposableVolumeRenderStyleNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DComposableVolumeRenderStyleNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DComposableVolumeRenderStyleNode);
}

/*!
  Constructor.
*/
SoX3DComposableVolumeRenderStyleNode::SoX3DComposableVolumeRenderStyleNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DComposableVolumeRenderStyleNode);
  SO_X3D_ADD_FIELDS_X3DComposableVolumeRenderStyleNode();
}

/*!
  Destructor.
*/
SoX3DComposableVolumeRenderStyleNode::~SoX3DComposableVolumeRenderStyleNode()
{
}

#endif // HAVE_X3D
