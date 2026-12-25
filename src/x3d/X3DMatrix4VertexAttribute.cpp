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
  \class SoX3DMatrix4VertexAttribute SoX3DMatrix4VertexAttribute.h Inventor/X3Dnodes/SoX3DMatrix4VertexAttribute.h
  \brief The SoX3DMatrix4VertexAttribute class is the X3D Matrix4VertexAttribute node.

  \ingroup coin_X3Dnodes

  Vertex attributes which are 4x4 matrices. See ISO/IEC 19775-1, 31.4.4.
*/

/*!
  \var SoMFMatrix SoX3DMatrix4VertexAttribute::value
  The values for the vertices.
*/

#include <Inventor/X3Dnodes/SoX3DMatrix4VertexAttribute.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DMatrix4VertexAttribute);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DMatrix4VertexAttribute::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DMatrix4VertexAttribute);
}

/*!
  Constructor.
*/
SoX3DMatrix4VertexAttribute::SoX3DMatrix4VertexAttribute(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DMatrix4VertexAttribute);
  SO_X3D_ADD_FIELDS_Matrix4VertexAttribute();
}

/*!
  Destructor.
*/
SoX3DMatrix4VertexAttribute::~SoX3DMatrix4VertexAttribute()
{
}

#endif // HAVE_X3D
