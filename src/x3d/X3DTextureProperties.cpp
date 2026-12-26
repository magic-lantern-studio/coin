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
