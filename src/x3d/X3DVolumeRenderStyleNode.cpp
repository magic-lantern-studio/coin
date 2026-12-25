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
  \class SoX3DVolumeRenderStyleNode SoX3DVolumeRenderStyleNode.h Inventor/X3Dnodes/SoX3DVolumeRenderStyleNode.h
  \brief The SoX3DVolumeRenderStyleNode class is the base class of all X3D styles for volumes.

  \ingroup coin_X3Dnodes

  See ISO/IEC 19775-1, 41.3.3. Volumes are drawn with a shader. Each style adds its part of
  the source code.
*/

/*!
  \var SoSFNode SoX3DVolumeRenderStyleNode::metadata
  Information about the node.
*/

/*!
  \var SoSFBool SoX3DVolumeRenderStyleNode::enabled
  Whether the style is used. If not, the volume it is for is not drawn, or a list of
  styles is used without it.
*/

#include <Inventor/X3Dnodes/SoX3DVolumeRenderStyleNode.h>


#include "x3d/SoX3DMacrosP.h"

SO_NODE_ABSTRACT_SOURCE(SoX3DVolumeRenderStyleNode);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DVolumeRenderStyleNode::initClass(void)
{
  SO_X3D_NODE_INIT_ABSTRACT_CLASS(SoX3DVolumeRenderStyleNode);
}

/*!
  Constructor.
*/
SoX3DVolumeRenderStyleNode::SoX3DVolumeRenderStyleNode(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DVolumeRenderStyleNode);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_X3DVolumeRenderStyleNode();
}

/*!
  Destructor.
*/
SoX3DVolumeRenderStyleNode::~SoX3DVolumeRenderStyleNode()
{
}

/*!
  \fn void SoX3DVolumeRenderStyleNode::addShaderCode(SoX3DVolumeShader & shader) const
  Adds what the style does to a voxel. \a shader is an internal class.
*/

#endif // HAVE_X3D
