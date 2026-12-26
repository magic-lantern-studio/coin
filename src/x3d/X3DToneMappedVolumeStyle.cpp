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
  \class SoX3DToneMappedVolumeStyle SoX3DToneMappedVolumeStyle.h Inventor/X3Dnodes/SoX3DToneMappedVolumeStyle.h
  \brief The SoX3DToneMappedVolumeStyle class is the X3D ToneMappedVolumeStyle node.

  \ingroup coin_X3Dnodes

  Has a color between a warm and a cool one, which depends on the direction of the lights. The
  colors of all lights are added. If there is no light, one at the viewer is used. The opacity
  does not change. See ISO/IEC 19775-1, 41.4.12.
*/

/*!
  \var SoSFColorRGBA SoX3DToneMappedVolumeStyle::coolColor
  The color of surfaces which do not face a light. The fourth component is ignored.
*/

/*!
  \var SoSFNode SoX3DToneMappedVolumeStyle::surfaceNormals
  A texture with three dimensions which has the normals, with -1 to 1 as 0 to 255. If there
  is none, they are computed from the differences between voxels.
*/

/*!
  \var SoSFColorRGBA SoX3DToneMappedVolumeStyle::warmColor
  The color of surfaces which face a light. The fourth component is ignored.
*/

#include <Inventor/X3Dnodes/SoX3DToneMappedVolumeStyle.h>

#include <Inventor/SbColor4f.h>

#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DToneMappedVolumeStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DToneMappedVolumeStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DToneMappedVolumeStyle);
}

/*!
  Constructor.
*/
SoX3DToneMappedVolumeStyle::SoX3DToneMappedVolumeStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DToneMappedVolumeStyle);
  SO_X3D_ADD_FIELDS_ToneMappedVolumeStyle();
}

/*!
  Destructor.
*/
SoX3DToneMappedVolumeStyle::~SoX3DToneMappedVolumeStyle()
{
}

// Doc in parent
void
SoX3DToneMappedVolumeStyle::addShaderCode(SoX3DVolumeShader & shader) const
{
  shader.needLights();
  const std::string warm = shader.addColor(this->warmColor.getValue()), cool = shader.addColor(this->coolColor.getValue());
  shader.add("  vec3 p = eyePosition(v.position), normal = " + shader.getNormal(this->surfaceNormals.getValue()) + ", n = eyeNormal(normal);\n"
             "  c.rgb = numlights > 0 ? vec3(0.0) : mix(" + cool + ".rgb, " + warm + ".rgb, 0.5 + 0.5 * dot(normal, v.viewer));\n"
             "  for (int i = 0; i < 8; i++) {\n    if (i >= numlights) break;\n"
             "    c.rgb += mix(" + cool + ".rgb, " + warm + ".rgb, 0.5 + 0.5 * dot(toLight(i, p).xyz, n));\n  }\n");
}

#endif // HAVE_X3D
