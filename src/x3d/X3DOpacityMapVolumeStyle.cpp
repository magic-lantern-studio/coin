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
  \class SoX3DOpacityMapVolumeStyle SoX3DOpacityMapVolumeStyle.h Inventor/X3Dnodes/SoX3DOpacityMapVolumeStyle.h
  \brief The SoX3DOpacityMapVolumeStyle class is the X3D OpacityMapVolumeStyle node.

  \ingroup coin_X3Dnodes

  Gets the color and opacity of voxels from a texture. Without a \a transferFunction it
  uses the color and opacity which voxels have without a style. The style always uses the
  data, also if other styles are before it in an SoX3DComposedVolumeStyle.
  See ISO/IEC 19775-1, 41.4.7.
*/

/*!
  \var SoSFNode SoX3DOpacityMapVolumeStyle::transferFunction
  A texture with two or three dimensions which has the color and opacity for the values of the
  data. The components of a voxel are the texture coordinates. Components without a
  dimension are ignored, and dimensions without a component have the coordinate 0.
*/

#include <Inventor/X3Dnodes/SoX3DOpacityMapVolumeStyle.h>


#include "x3d/SoX3DMacrosP.h"
#include "x3d/SoX3DVolumeShaderP.h"

SO_NODE_SOURCE(SoX3DOpacityMapVolumeStyle);

/*!
  \copydetails SoNode::initClass(void)
*/
void
SoX3DOpacityMapVolumeStyle::initClass(void)
{
  SO_X3D_NODE_INIT_CLASS(SoX3DOpacityMapVolumeStyle);
}

/*!
  Constructor.
*/
SoX3DOpacityMapVolumeStyle::SoX3DOpacityMapVolumeStyle(void)
{
  SO_X3DNODE_INTERNAL_CONSTRUCTOR(SoX3DOpacityMapVolumeStyle);
  SO_X3D_ADD_FIELDS_OpacityMapVolumeStyle();
}

/*!
  Destructor.
*/
SoX3DOpacityMapVolumeStyle::~SoX3DOpacityMapVolumeStyle()
{
}

// Doc in parent
void
SoX3DOpacityMapVolumeStyle::addShaderCode(SoX3DVolumeShader & shader) const
{
  SoNode * node = this->transferFunction.getValue();
  int num;
  std::string size;
  const std::string name = shader.addTexture(node, num, size);
  if (name.empty()) {
    shader.add("  c = " + shader.getFirstColor() + "(v);\n");
    return;
  }
  shader.needAll();
  // 0 is the center of the first pixel, and 1 that of the last one.
  const SbBool is3d = SoX3DVolumeTextures::is3D(node);
  const std::string values = shader.getNumComponents() == 1 ? "vec3(v.data.r, 0.0, 0.0)" :
    shader.getNumComponents() == 2 ? "vec3(v.data.ra, 0.0)" : "v.data.rgb";
  shader.add("  vec3 t = (" + values + " * (" + size + " - 1.0) + 0.5) / " + size + ";\n" +
             (is3d ? "  c = texture3D(" + name + ", t);\n" : "  c = texture2D(" + name + ", t.xy);\n"));
}

#endif // HAVE_X3D
