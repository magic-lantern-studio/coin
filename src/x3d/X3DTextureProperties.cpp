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
  \class SoX3DTextureProperties SoX3DTextureProperties.h Inventor/X3Dnodes/SoX3DTextureProperties.h
  \brief The SoX3DTextureProperties class is the X3D TextureProperties node.

  \ingroup coin_X3Dnodes

  Settings for the \a textureProperties field of texture nodes. See ISO/IEC 19775-1,
  18.4.9.
*/

/*!
  \var SoSFNode SoX3DTextureProperties::metadata
  Information about the node.
*/

/*!
  \var SoSFFloat SoX3DTextureProperties::anisotropicDegree
  Degree of anisotropic filtering. Not used: Coin decides it.
*/

/*!
  \var SoSFColorRGBA SoX3DTextureProperties::borderColor
  Color of the border. Not used: it is always transparent black.
*/

/*!
  \var SoSFInt32 SoX3DTextureProperties::borderWidth
  Width of the border in pixels. Not used.
*/

/*!
  \var SoSFString SoX3DTextureProperties::boundaryModeR
  What to do outside the texture, for 3D textures.
*/

/*!
  \var SoSFString SoX3DTextureProperties::boundaryModeS
  What to do outside the texture in the horizontal direction: "CLAMP",
  "CLAMP_TO_EDGE", "CLAMP_TO_BOUNDARY" or "REPEAT". "MIRRORED_REPEAT" is not
  supported, and is the same as "REPEAT".
*/

/*!
  \var SoSFString SoX3DTextureProperties::boundaryModeT
  What to do outside the texture in the vertical direction, see
  \a boundaryModeS.
*/

/*!
  \var SoSFBool SoX3DTextureProperties::generateMipMaps
  Whether to make mipmaps, which the filters with MIPMAP in their name need.
*/

/*!
  \var SoSFString SoX3DTextureProperties::magnificationFilter
  How to filter the texture when it is enlarged: "AVG_PIXEL", "DEFAULT",
  "FASTEST", "NEAREST_PIXEL" or "NICEST".
*/

/*!
  \var SoSFString SoX3DTextureProperties::minificationFilter
  How to filter the texture when it is reduced: "AVG_PIXEL",
  "AVG_PIXEL_AVG_MIPMAP", "AVG_PIXEL_NEAREST_MIPMAP", "DEFAULT", "FASTEST",
  "NEAREST_PIXEL", "NEAREST_PIXEL_AVG_MIPMAP", "NEAREST_PIXEL_NEAREST_MIPMAP" or
  "NICEST".
*/

/*!
  \var SoSFString SoX3DTextureProperties::textureCompression
  Texture compression: "DEFAULT", "FASTEST", "HIGH", "LOW", "MEDIUM" or "NICEST".
  The texture is compressed for "HIGH", "LOW" and "MEDIUM".
*/

/*!
  \var SoSFFloat SoX3DTextureProperties::texturePriority
  Priority for texture memory. Not used.
*/

#include <Inventor/X3Dnodes/SoX3DTextureProperties.h>

#include "x3d/SoX3DMacrosP.h"

SO_NODE_SOURCE(SoX3DTextureProperties);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DTextureProperties::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DTextureProperties);
}

/*!
  Constructor.
*/
SoX3DTextureProperties::SoX3DTextureProperties(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DTextureProperties);
  SO_X3D_ADD_FIELDS_X3DNode();
  SO_X3D_ADD_FIELDS_TextureProperties();
}

/*!
  Destructor.
*/
SoX3DTextureProperties::~SoX3DTextureProperties()
{
}

#endif // HAVE_X3D
