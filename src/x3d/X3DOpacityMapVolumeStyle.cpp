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
